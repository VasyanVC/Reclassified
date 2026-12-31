using System.Diagnostics;
using System.Drawing;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;
using System.Text.Json;
using System.Text.Json.Nodes;
using System.Text.RegularExpressions;
using Microsoft.Web.WebView2.Core;
using Microsoft.Web.WebView2.WinForms;

internal static class Program
{
    [STAThread]
    private static int Main()
    {
        OutputDevices.UseSystemDrivers();
        // A double-click on the packaged shell uses the same environment as the desktop entry.
        if (string.IsNullOrEmpty(Environment.GetEnvironmentVariable("ATIV_ROOT")))
        {
            var wrapper = Path.GetFullPath(Path.Combine(AppContext.BaseDirectory, "../../Reclassified.exe"));
            if (!File.Exists(wrapper))
                wrapper = Path.GetFullPath(Path.Combine(AppContext.BaseDirectory, "../../../tools/codrun/launch-game.cmd"));
            if (File.Exists(wrapper))
            {
                using var start = Process.Start(new ProcessStartInfo(wrapper) { UseShellExecute=true, WindowStyle=ProcessWindowStyle.Hidden });
                return start == null ? 72 : 0;
            }
        }
        // Managed and standalone runs use distinct stores. A running desktop
        // preview must not swallow a Play request from the host.
        var fixture = (Environment.GetEnvironmentVariable("ATIV_WEB_QA") == "1" ||
            Environment.GetEnvironmentVariable("RECOMPLAUNCHER") == "1") ? Environment.GetEnvironmentVariable("ATIV_CODBOD_PROFILE_STORE") : null;
        var scope = fixture is null ? "Desktop" : Convert.ToHexString(SHA256.HashData(Encoding.UTF8.GetBytes(fixture)));
        using var instance = new Mutex(true, "Local\\Reclassified." + scope, out bool first);
        var prepare = Environment.GetEnvironmentVariable("RECOMPLAUNCHER") == "1"
            && Environment.GetEnvironmentVariable("ATIV_RL_PREPARE") == "1";
        if (!first)
        {
            if (prepare) { Console.WriteLine("Close Reclassified before running Easy Setup."); return 75; }
            using var self = Process.GetCurrentProcess();
            foreach (var other in Process.GetProcessesByName(self.ProcessName))
            {
                using (other)
                {
                    if (other.Id == self.Id || other.MainWindowHandle == IntPtr.Zero || other.MainWindowTitle != "Reclassified") continue;
                    if (!string.Equals(other.MainModule?.FileName, Application.ExecutablePath, StringComparison.OrdinalIgnoreCase)) continue;
                    ShowWindow(other.MainWindowHandle, 9);
                    SetForegroundWindow(other.MainWindowHandle);
                    break;
                }
            }
            return 0;
        }
        ApplicationConfiguration.Initialize();
        using var window = new Shell();
        if (prepare) return Task.Run(window.PrepareEasySetup).GetAwaiter().GetResult();
        Application.Run(window);
        return window.ExitCode;
    }

    [DllImport("user32.dll")] private static extern bool ShowWindow(IntPtr window, int command);
    [DllImport("user32.dll")] private static extern bool SetForegroundWindow(IntPtr window);
}

internal sealed partial class Shell : Form
{
    private const string Document = "https://reclassified.local/index.html";
    private WebView2 web = NewBrowser();
    private static WebView2 NewBrowser() => new() { Dock = DockStyle.Fill, DefaultBackgroundColor = Color.FromArgb(17, 18, 19) };
    private readonly string backend = Path.Combine(AppContext.BaseDirectory, "Launcher.exe");
    private CoreWebView2Environment? environment;
    private readonly LauncherGamepads gamepads;
    private string? pendingAction, pendingProfile;
    private string lastTaskLog = "";
    private long armedAt;
    private bool working, closingFromPage, documentReady;
    private int activeRequestId, activeRequestGeneration;
    // Keep mode 1 for warm resume and mode 0 for continuous debugger sessions.
    private static readonly bool ReleaseDuringPlay = Environment.GetEnvironmentVariable("ATIV_SHELL_HIBERNATE") == "release";
    private bool minimizedView;
    private FormWindowState beforeMinimize = FormWindowState.Normal;
    private int minimizeGeneration;
    private bool standbyRequested;
    private int browserGeneration;
    private string? launchError;
    private static readonly bool HibernateDuringPlay = Environment.GetEnvironmentVariable("ATIV_SHELL_HIBERNATE") == "1";
    private static readonly string? HibernationLog = Environment.GetEnvironmentVariable("ATIV_SHELL_HIBERNATE_LOG");
    internal int ExitCode { get; private set; }

    [StructLayout(LayoutKind.Sequential)]
    private struct MonitorRect
    {
        public int Left, Top, Right, Bottom;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct MonitorInfo
    {
        public int Size;
        public MonitorRect MonitorEdges, WorkEdges;
        public uint Flags;
    }

    [DllImport("user32.dll")] private static extern IntPtr MonitorFromWindow(IntPtr window, uint flags);
    [DllImport("user32.dll", EntryPoint = "GetMonitorInfoW")] private static extern bool ReadMonitorInfo(IntPtr monitor, ref MonitorInfo info);
    [DllImport("user32.dll", ExactSpelling = true, CharSet = CharSet.Unicode)]
    private static extern bool EnumDisplaySettingsW(string device, int modeNumber, ref DisplayMode mode);
    [DllImport("user32.dll")] private static extern IntPtr GetForegroundWindow();

    // The working-set trim: PROCESS_SET_QUOTA | PROCESS_QUERY_LIMITED_INFORMATION is the
    // access EmptyWorkingSet requires. kernel32 exports the psapi routine under the K32 name.
    [DllImport("kernel32.dll")] private static extern IntPtr GetCurrentProcess();
    [DllImport("kernel32.dll", SetLastError = true)] private static extern IntPtr OpenProcess(uint access, bool inherit, int pid);
    [DllImport("kernel32.dll", SetLastError = true)] private static extern bool CloseHandle(IntPtr handle);
    [DllImport("kernel32.dll", EntryPoint = "K32EmptyWorkingSet", SetLastError = true)]
    private static extern bool EmptyWorkingSet(IntPtr process);
    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode)]
    private static extern bool QueryFullProcessImageName(IntPtr process, uint flags, StringBuilder name, ref int size);
    private const uint WorkingSetAccess = 0x0100 | 0x1000;

    // Used fields from the Windows SDK's public DEVMODEW layout.
    [StructLayout(LayoutKind.Explicit, Size = 220)]
    private struct DisplayMode
    {
        [FieldOffset(68)] public ushort Size;
        [FieldOffset(184)] public uint Frequency;
    }

    private sealed record DisplayDevice(int width, int height, uint? refreshHz);
    private DisplayDevice? lastDisplay;
    private string? lastMonitor;

    private MonitorRect? CurrentMonitor()
    {
        var monitor = MonitorFromWindow(Handle, 2); // MONITOR_DEFAULTTONEAREST
        var info = new MonitorInfo { Size = Marshal.SizeOf<MonitorInfo>() };
        if (monitor == IntPtr.Zero || !ReadMonitorInfo(monitor, ref info)) return null;
        // The shell runs PerMonitorV2. Monitor coordinates therefore describe physical desktop pixels.
        return info.MonitorEdges;
    }

    private DisplayDevice? CurrentDisplay()
    {
        if (CurrentMonitor() is not { } edges) return null;
        var mode = new DisplayMode { Size = (ushort)Marshal.SizeOf<DisplayMode>() };
        var known = EnumDisplaySettingsW(Screen.FromHandle(Handle).DeviceName, -1, ref mode) && mode.Frequency > 1;
        return new DisplayDevice(edges.Right - edges.Left, edges.Bottom - edges.Top, known ? mode.Frequency : null);
    }

    [DllImport("user32.dll")]
    private static extern bool IsZoomed(IntPtr window);

    [StructLayout(LayoutKind.Sequential)]
    private struct FrameRect
    {
        public int Left, Top, Right, Bottom;
    }

    protected override void WndProc(ref Message message)
    {
        // WM_NCACTIVATE: preserve activation, but never paint the stock
        // active/inactive frame over our dark client-side resize margin.
        if (message.Msg == 0x86) message.LParam = new IntPtr(-1);
        // Keep DWM taskbar motion but draw our own title bar. The proposed
        // client RECT is first in both forms of WM_NCCALCSIZE.
        if (message.Msg == 0x83)
        {
            if (message.LParam != IntPtr.Zero && IsZoomed(message.HWnd))
            {
                // Exclude the invisible resize margins Windows adds when maximized.
                var rect = Marshal.PtrToStructure<FrameRect>(message.LParam);
                var proposed = Rectangle.FromLTRB(rect.Left, rect.Top, rect.Right, rect.Bottom);
                var area = Screen.FromRectangle(proposed).WorkingArea;
                if (proposed.Contains(area))
                {
                    rect.Left = area.Left;
                    rect.Top = area.Top;
                    rect.Right = area.Right;
                    rect.Bottom = area.Bottom;
                    Marshal.StructureToPtr(rect, message.LParam, false);
                }
            }
            message.Result = IntPtr.Zero;
            return;
        }
        base.WndProc(ref message);
        // The size loop delivers repeated WM_SIZING messages while a border is dragged.
        if (message.Msg == 0x219 && !Disposing && !IsDisposed) gamepads?.DevicesChanged();
        if (message.Msg == 0x214) SuspendContourForInteractiveResize();
        if (message.Msg == 0x232) FinishInteractiveResize();

        if (message.Msg == 0x84 && message.Result == (IntPtr)1)
            message.Result = (IntPtr)ResizeHit(message.LParam);
        // WM_WINDOWPOSCHANGED, WM_DISPLAYCHANGE, WM_DPICHANGED.
        if (message.Msg is not (0x47 or 0x7e or 0x2e0) || !IsHandleCreated || !Visible || Disposing ||
            !PageAvailable()) return;
        var device = CurrentDisplay();
        var monitorName = Screen.FromHandle(Handle).DeviceName;
        if (device == lastDisplay && monitorName == lastMonitor && message.Msg != 0x7e) return;
        lastMonitor = monitorName;
        lastDisplay = device;
        Respond(new { displayDevice = device, displaysChanged = true });
    }

    private IDisposable? playbackWatch;
    private void PlaybackChanged()
    {
        // Never block Core Audio or wake a suspended WebView to update a hidden icon.
        try
        {
            BeginInvoke((Action)(() =>
            {
                RefreshMixerIcon();
                if (Visible && !minimizedView)
                    Respond(new { playbackChanged = true });
            }));
        }
        catch (InvalidOperationException) { } // Window is closing.
    }

    internal Shell()
    {
        Text = "Reclassified";
        ConfigureWindowMotion();
        gamepads = new(
            () => !working && IsHandleCreated && GetForegroundWindow() == Handle && PageAvailable(),
            snapshot => Respond(snapshot),
            action => Respond(new { gamepadNav = action }),
            sample => Respond(new { gamepadDiagnostics = sample }),
            keyboardOnly: true);
        FormClosed += (_, _) => { ++mixerRevision; playbackWatch?.Dispose(); StopOutputSample(); DiscardSources(); gamepads.Dispose(); };
        BackColor = web.DefaultBackgroundColor;
        Icon = Icon.ExtractAssociatedIcon(Application.ExecutablePath);
        Controls.Add(web);
        ConfigureChrome();
        Resize += (_, _) =>
        {
            bool minimized = WindowState == FormWindowState.Minimized;
            if (!minimized) beforeMinimize = WindowState;
            if (minimized == minimizedView) return;
            minimizedView = minimized;
            gamepads.SetMinimized(minimized);
            int epoch = ++minimizeGeneration;
            if (!minimized) WakeMinimizedBrowser();
            if (minimized && windowRevealed && !fadeClosing && windowTimer.Enabled)
                FinishWindowFade();
            // Hide first, then let outstanding requests drain before suspending.
            if (Visible && web.CoreWebView2 != null)
            {
                web.Visible = !minimized;
                if (!minimized) UpdateContentScale();
                else _ = SuspendIfIdle(epoch);
            }
        };
        var workArea = Screen.FromPoint(Cursor.Position).WorkingArea;
        MinimumSize = new Size(Math.Min(460, workArea.Width), Math.Min(512, workArea.Height));
        StartPosition = FormStartPosition.Manual;
        Size = new Size(
            Math.Clamp((int)Math.Round(workArea.Width * .86), MinimumSize.Width, workArea.Width),
            Math.Clamp((int)Math.Round(workArea.Height * .93), MinimumSize.Height, workArea.Height));
        if (Environment.GetEnvironmentVariable("ATIV_WEB_QA") == "1")
        {
            var size = Environment.GetEnvironmentVariable("ATIV_WEB_SIZE")?.Split('x');
            if (size?.Length == 2 && int.TryParse(size[0], out int w) && int.TryParse(size[1], out int h))
                Size = new Size(w, h);
        }
        Location = new Point(workArea.Left + (workArea.Width - Width) / 2,
                             workArea.Top + (workArea.Height - Height) / 2);
        Activated += (_, _) => { gamepads.SetForeground(true); SetBrowserBudget(true); };
        Deactivate += (_, _) => { gamepads.SetForeground(false); SetBrowserBudget(false); };
        Shown += async (_, _) => await Initialize();
        FormClosing += (_, e) =>
        {
            // A direct WM_CLOSE arrives as TaskManagerClosing. Keep it on
            // the same save/confirmation path as SC_CLOSE and Alt+F4.
            if (closingFromPage || e.CloseReason is not (CloseReason.UserClosing or CloseReason.TaskManagerClosing)) return;
            if (fadeClosing) { e.Cancel = true; return; }
            // A missing document or an exited renderer cannot answer closeRequested.
            if (!PageAvailable()) { e.Cancel = working; return; }
            ++minimizeGeneration;
            WakeMinimizedBrowser();
            // A confirmation or a pending write must never block a hidden window.
            if (minimizedView) { WindowState = beforeMinimize; Activate(); }
            e.Cancel = Respond(new { closeRequested = true }) || working;
        };
    }

    // Let pending work drain. Stop entirely when restored or suspended.
    private async Task SuspendIfIdle(int epoch)
    {
        bool Hidden() => epoch == minimizeGeneration && minimizedView &&
            !IsDisposed && !Disposing && Visible && !fadeClosing && windowRevealed;
        try
        {
            const string idle = "document.hidden && !document.querySelector('dialog[open]') && " +
                "!document.getElementById('supporters-board')?.shadowRoot?.querySelector('dialog[open]') && " +
                "!desktopBusy && !cascadeProfileBusy && !gameSetup.dataset.busy && [...document.querySelectorAll('audio,video')].every(m=>m.paused) " +
                "&& !desktopReplies.size && !queuedSettingWrites.size && !Object.keys(pendingSettings).length";
            // Bounded backoff for slow writes. Leave persistent dialogs alone.
            foreach (int delay in new[] { 3500, 2500, 5000, 10000, 20000, 40000 })
            {
                await Task.Delay(delay);
                if (!Hidden() || !documentReady || web.CoreWebView2 is not { } browser || !IsDocument(browser.Source)) return;
                if (working || await browser.ExecuteScriptAsync(idle) != "true") continue;
                if (!Hidden() || !documentReady || browser != web.CoreWebView2) return;
                if (working) continue;
                standbyRequested = true;
                bool suspended = await browser.TrySuspendAsync();
                if (IsDisposed || Disposing || browser != web.CoreWebView2) return;
                if (!Hidden())
                {
                    if (suspended && (!minimizedView || !standbyRequested)) browser.Resume();
                    return;
                }
                if (suspended)
                {
                    ReportHibernation("Minimized browser suspended");
                    return;
                }
                standbyRequested = false;
            }
        }
        catch (Exception ex) { ReportHibernation("Optional standby unavailable: " + ex.Message); }
    }

    private void WakeMinimizedBrowser()
    {
        if (!standbyRequested) return;
        standbyRequested = false;
        try { web.CoreWebView2?.Resume(); }
        catch (Exception ex) { ReportHibernation("Standby resume: " + ex.Message); }
    }

    private void SetBrowserBudget(bool active)
    {
        if (IsDisposed || Disposing || web.CoreWebView2 is not { } browser) return;
        try
        {
            browser.MemoryUsageTargetLevel = active ? CoreWebView2MemoryUsageTargetLevel.Normal
                                                    : CoreWebView2MemoryUsageTargetLevel.Low;
        }
        catch (Exception ex) when (ex is NotImplementedException or COMException or InvalidOperationException)
        {
            ReportHibernation("Optional memory hint unavailable: " + ex.Message);
        }
    }

    private void ReleaseBrowser()
    {
        ++minimizeGeneration;
        InvalidatePage();
        standbyRequested = false;
        windowTimer.Stop();
        StopOutputSample();
        var previous = web;
        var next = NewBrowser();
        Hide();
        web = next;
        try
        {
            if (previous.CoreWebView2 is { } prior)
            {
                prior.IsDocumentPlayingAudioChanged -= BrowserAudioChanged;
                prior.WebMessageReceived -= Receive;
            }
        }
        catch (Exception ex) when (ex is COMException or InvalidOperationException)
        {
            ReportHibernation("Previous document unavailable: " + ex.Message);
        }
        finally
        {
            Controls.Remove(previous);
            previous.Dispose();
        }
        ++mixerRevision;
        environment = null;
        EmptyWorkingSet(GetCurrentProcess());
        ReportHibernation("Browser released");
    }

    private async Task RestoreBrowser()
    {
        Controls.Add(web);
        web.BringToFront();
        windowRevealed = false;
        Opacity = 0;
        windowTimer.Interval = 1800;
        Show();
        Activate();
        windowTimer.Start();
        await Initialize();
    }

    private async Task Initialize()
    {
        try
        {
            EnsureDefaultProfile();
            var fixture = Environment.GetEnvironmentVariable("ATIV_CODBOD_PROFILE_STORE");
            var test = Environment.GetEnvironmentVariable("ATIV_WEB_QA") == "1";
            var configuredCache = Environment.GetEnvironmentVariable("WEBVIEW2_USER_DATA_FOLDER");
            var cache = !string.IsNullOrWhiteSpace(configuredCache) ? Path.GetFullPath(configuredCache) :
                test && !string.IsNullOrEmpty(fixture) ? Path.Combine(fixture, "webview") :
                Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "Reclassified", "WebView");
            // Only local launcher documents can navigate this WebView.
            var options = new CoreWebView2EnvironmentOptions("--autoplay-policy=no-user-gesture-required");
            environment = await CoreWebView2Environment.CreateAsync(userDataFolder: cache, options: options);
            await web.EnsureCoreWebView2Async(environment);
            if (minimizedView) web.Hide();
            SetBrowserBudget(ContainsFocus);
            UpdateContentScale();
            var ownerView = web;
            var view = ownerView.CoreWebView2;
            if (test || Environment.GetEnvironmentVariable("RECOMP_VOLUME") == "0" ||
                (ManagedByRL && Environment.GetEnvironmentVariable("ATIV_RL_QUIET_MENU") == "1"))
                view.IsMuted = true;
            view.Settings.AreDevToolsEnabled = test;
            view.Settings.AreDefaultContextMenusEnabled = false;
            view.Settings.AreBrowserAcceleratorKeysEnabled = false;
            view.Settings.IsZoomControlEnabled = false;
            view.Settings.IsStatusBarEnabled = false;
            view.SetVirtualHostNameToFolderMapping("reclassified.local", Path.Combine(AppContext.BaseDirectory, "LauncherWeb"), CoreWebView2HostResourceAccessKind.Deny);
            view.NavigationStarting += (_, args) =>
            {
                args.Cancel = !IsDocument(args.Uri);
                if (!args.Cancel && ownerView == web) InvalidatePage();
            };
            view.ProcessFailed += (_, args) =>
            {
                if (args.ProcessFailedKind is CoreWebView2ProcessFailedKind.BrowserProcessExited or
                    CoreWebView2ProcessFailedKind.RenderProcessExited)
                {
                    if (ownerView == web) InvalidatePage();
                }
            };
            view.NewWindowRequested += (_, args) =>
            {
                args.Handled = true;
                if (!args.IsUserInitiated || !Uri.TryCreate(args.Uri, UriKind.Absolute, out var address) ||
                    address.Scheme != Uri.UriSchemeHttps || !address.IsDefaultPort ||
                    address.UserInfo.Length != 0)
                    return;
                bool allowed = ProjectLinks.Contains(address.AbsoluteUri) || (address.Query.Length == 0 && address.Host switch
                {
                    "github.com" => address.Fragment.Length == 0 &&
                        (address.AbsolutePath == "/TheLostPantheon/nativ" || address.AbsolutePath == "/VasyanVC"),
                    "stratege.ru" => address.Fragment.Length == 0 &&
                        (address.AbsolutePath == "/vita/games/call_of_duty_black_ops_declassified/trophies" ||
                         Regex.IsMatch(address.AbsolutePath, @"\A/vita/trophies/call_of_duty_black_ops_declassified/spisok_1/[a-z0-9_-]+\z")),
                    "www.playstationtrophies.org" =>
                        address.AbsolutePath == "/game/call-of-duty-black-ops-declassified/guide/" &&
                        (address.Fragment.Length == 0 || address.Fragment.StartsWith("#:~:text=", StringComparison.Ordinal)),
                    _ => false
                });
                if (allowed)
                    using (Process.Start(new ProcessStartInfo(address.AbsoluteUri) { UseShellExecute = true })) { }
            };
            playbackWatch ??= OutputDevices.WatchAudio(PlaybackChanged);
            view.IsDocumentPlayingAudioChanged += BrowserAudioChanged;
            RefreshMixerIcon();
            view.WebMessageReceived += Receive;
            view.Navigate(Document + "#v2/play");
            gamepads.Start();
        }
        catch (Exception ex)
        {
            if (IsDisposed || Disposing) return;
            windowTimer.Stop();
            Opacity = 1;
            Console.Error.WriteLine(ex.Message);
            ExitCode = 72;
            closingFromPage = true;
            if (Environment.GetEnvironmentVariable("ATIV_WEB_QA") != "1")
                MessageBox.Show(this, DialogCopy(DialogLabel.Browser, null), "Reclassified", MessageBoxButtons.OK, MessageBoxIcon.Error);
            Close();
        }
    }

    private static readonly HashSet<string> ProjectLinks = LoadProjectLinks();

    private static HashSet<string> LoadProjectLinks()
    {
        using var stream = typeof(Shell).Assembly.GetManifestResourceStream("Reclassified.ProjectLinks")!;
        return JsonSerializer.Deserialize<Dictionary<string, string[]>>(stream)!.Keys
            .Select(url => new Uri(url).AbsoluteUri).ToHashSet(StringComparer.Ordinal);
    }

    private static bool IsDocument(string uri) => uri == Document || uri.StartsWith(Document + "#", StringComparison.Ordinal);

    private void InvalidatePage()
    {
        ++browserGeneration;
        documentReady = false;
        pendingAction = pendingProfile = null;
    }

    private bool PageAvailable()
    {
        if (!documentReady || IsDisposed || Disposing) return false;
        try { return web.CoreWebView2 is { } browser && IsDocument(browser.Source); }
        catch (Exception ex) when (ex is COMException or InvalidOperationException)
        {
            InvalidatePage();
            return false;
        }
    }

    private async void Receive(object? sender, CoreWebView2WebMessageReceivedEventArgs args)
    {
        if (!IsDocument(args.Source)) return;
        var generation = browserGeneration;
        int id = 0;
        try
        {
            using var request = JsonDocument.Parse(args.WebMessageAsJson);
            var root = request.RootElement;
            id = root.GetProperty("id").GetInt32();
            string action = root.GetProperty("action").GetString() ?? "";
            if (action is "state" or "window-ready") documentReady = true;
            var value = root.TryGetProperty("value", out var supplied) && supplied.ValueKind == JsonValueKind.String ? supplied.GetString() ?? "" : "";
            // The first painted frame and motion changes are independent of the task queue.
            if (action == "window-ready")
            {
                WindowReady(value == "reduce");
                Respond(new { windowMaximized = WindowState == FormWindowState.Maximized });
                return;
            }
            if (fadeClosing) return;
            // A WebView timeout must not replay a slow mutation or read
            // the next snapshot while the original operation is still busy.
            if (action == "request-status")
            {
                Respond(new { requestStatus = id, inProgress = working &&
                    activeRequestId == id && activeRequestGeneration == generation });
                return;
            }
            int strength = root.TryGetProperty("strength", out var vibration) &&
                vibration.ValueKind == JsonValueKind.Number && vibration.TryGetInt32(out int percent) ? percent : 85;
            if (working) throw new InvalidOperationException("Дождитесь завершения текущего действия.");
            working = true;
            activeRequestId = id;
            activeRequestGeneration = generation;
            object? result;
            try
            {
                string? owner = root.TryGetProperty("profileId", out var origin) ? origin.GetString() : null;
                if ((action is "settings-write" or "setup-commit" or "preset-save" or "preset-apply" or
                     "arm" or "reset" or "delete" or "discard-setup" or "apply-local-cheat" or
                     "create" or "profile-step" or "rename" or "avatar" or "import" or "export" or "prepare" or "play") && string.IsNullOrEmpty(owner))
                    throw new InvalidOperationException("Активный профиль изменился.");
                string? uiLocale = root.TryGetProperty("uiLocale", out var locale) && locale.ValueKind == JsonValueKind.String
                    ? locale.GetString() : null;
                result = await Execute(action, value, strength, owner ?? "", uiLocale);
            }
            finally
            {
                working = false;
                // Native dialogs, installation and game sessions have no fixed duration.
                // The page can time out a missing reply only once the work has ended.
                if (generation == browserGeneration && (action is "import" or "export" or
                    "setup-pick" or "setup-download-firmware" or "setup-commit" or
                    "prepare" or "play" or "apply-local-cheat" or "move-library" or
                    "portable-library" or "build-game" or "import-game"))
                    Respond(new { requestFinished = id });
            }
            if (generation != browserGeneration) return;
            if (action == "close") StartMotion(Motion.Close);
            else Respond(new { id, ok = true, result });
        }
        catch (Exception ex)
        {
            if (generation == browserGeneration) Respond(new { id, ok = false, error = ex.Message });
        }
    }

    private bool Respond<T>(T message)
    {
        if (!PageAvailable()) return false;
        var json = JsonSerializer.Serialize(message);
        try
        {
            web.CoreWebView2.PostWebMessageAsJson(json);
            return true;
        }
        catch (Exception ex) when (ex is COMException or InvalidOperationException)
        {
            // Process exit can race an awaited native operation. Don't send
            // another error reply into the failed controller.
            InvalidatePage();
            ReportHibernation("WebView reply failed: " + ex.Message);
            return false;
        }
    }

    private static bool IsLocalCheat(string action) => (action.StartsWith("undo:", StringComparison.Ordinal) ? action[5..] : action) is
        "local:trophies" or "local:account" or "local:unlock" or
        "local:mission-stars" or "local:special-stars" or "local:mission-score" or
        "local:special-score" or "local:mission-time" or "local:special-time" or
        "local:wave-stars" or "local:wave-score" or "local:wave-progress";

    // Compare small launcher-owned files before creating a replacement or touching timestamps.
    private static bool SameText(string path, string value)
    {
        try
        {
            var file = new FileInfo(path);
            return file.Exists && file.Length == Encoding.UTF8.GetByteCount(value) &&
                   File.ReadAllText(path, Encoding.UTF8) == value;
        }
        catch (Exception ex) when (ex is IOException or UnauthorizedAccessException) { return false; }
    }

    private async Task<object?> Execute(string action, string value, int strength, string expectedProfile, string? uiLocale)
    {
        switch (action)
        {
            case "state": return await ProfileState();
            case "profile-step":
            {
                var parts = value.Split(':');
                if (parts.Length != 2 || !int.TryParse(parts[1], out int step) || step is < 0 or > 13)
                    throw new InvalidOperationException("Недоступный шаг настройки.");
                using var snapshot = JsonDocument.Parse(await Native("profile-state"));
                var active = snapshot.RootElement;
                if (parts[0] != expectedProfile || active.GetProperty("active").GetString() != expectedProfile)
                    throw new InvalidOperationException("Выбран другой профиль.");
                var file = SetupProgressFile(active.GetProperty("savePath").GetString()!);
                // Only first run and the profile creator can start onboarding.
                // A stale reply must never turn a completed player into a draft.
                if (ReadSetupStep(file) is null)
                    throw new InvalidOperationException("Недоступный шаг настройки.");
                if (step == 13)
                {
                    File.Delete(file);
                    // This local fallback has no effect after completing setup.
                    try { File.Delete(Path.Combine(Path.GetDirectoryName(file)!, "setup-return.txt")); }
                    catch (Exception ex) when (ex is IOException or UnauthorizedAccessException) { }
                }
                else
                {
                    var temp = file + "." + Guid.NewGuid().ToString("N");
                    try
                    {
                        var progress = step.ToString(System.Globalization.CultureInfo.InvariantCulture);
                        if (SameText(file, progress)) return null;
                        File.WriteAllText(temp, progress);
                        File.Move(temp, file, true);
                    }
                    finally { File.Delete(temp); }
                }
                return null;
            }
            case "output-list":
            {
                if (value == "audio") return await Task.Run(() => OutputDevices.List(true));
                return await Task.Run(() =>
                {
                    var monitors = DisplayInventory();
                    return value == "display" ? monitors : OutputDevices.List(false, monitors);
                });
            }
            case "output-preview": PlayOutputSample(value); return null;
            case "output-levels": SetOutputLevels(value); return null;
            case "output-stop": StopOutputSample(); return null;
            case "display-device": return CurrentDisplay();
            case "gamepads": return gamepads.Current;
            case "gamepad-mode": return gamepads.SetInputMode(value);
            case "gamepad-diagnostics": return gamepads.SetDiagnostics(value);
            case "gamepad-test":
                if (GetForegroundWindow() != Handle || !gamepads.TestRumble(value, strength))
                    throw new InvalidOperationException("Не удалось проверить вибрацию этого геймпада.");
                return true;
            case "apply-local-cheat":
                if (!IsLocalCheat(value) || pendingAction != value || pendingProfile != expectedProfile ||
                    Stopwatch.GetElapsedTime(armedAt).TotalSeconds < 1 ||
                    pendingProfile != (await ProfileState()).GetProperty("active").GetString())
                    throw new InvalidOperationException("Подтвердите действие после окончания отсчёта.");
                pendingAction = pendingProfile = null;
                await Native(value.StartsWith("undo:", StringComparison.Ordinal) ? "profile-local-reset:" + value[11..] : "profile-local-record:" + value[6..],
                    expectedProfile: expectedProfile);
                return await ProfileState();
            case "release-status": case "release-open": return await ReleaseAction(action);
            case "move-library": case "portable-library": return await StorageAction(action, uiLocale);
            case "setup-pick": return await ChooseSource(value, uiLocale);
            case "setup-discard": DiscardSources(); return null;
            case "setup-download-firmware": return await DownloadFirmware();
            case "setup-commit": return await ReportBuildProgress(()=>InstallSources(value, expectedProfile));
            case "close": return null;
            case "hud-presets-save":
                await SaveProfileHudPresets(value);
                return null;
            case "settings-write":
                if (value.Length is < 1 or > 16000) throw new InvalidOperationException("Некорректные параметры.");
                await WriteSettingsWithOutputs(value, expectedProfile);
                return null;
            case "preset-save": case "preset-apply":
                await Native(action + ":" + value, expectedProfile: expectedProfile);
                return await ProfileState();
            case "prepare": return await PrepareShaders(expectedProfile);
            case "build-game":
                lastTaskLog = await Native("build:PCSB00232");
                return await ProfileState();
            case "log": return lastTaskLog.Length > 32000 ? lastTaskLog[..16000] + "\n…\n" + lastTaskLog[^16000..] : lastTaskLog;
            case "import-game":
                using (var folder = new FolderBrowserDialog { Description = DialogCopy(DialogLabel.Legacy, uiLocale), UseDescriptionForTitle = true })
                {
                    if (folder.ShowDialog(this) != DialogResult.OK) return null;
                    lastTaskLog = await Native("import-game:" + folder.SelectedPath);
                }
                return await ProfileState();
            case "storage-directory": return await StorageDirectory(value);
            case "open-storage": return await OpenStorageLocation(value);
            case "play":
                var preferences = await ProfileState();
                if (preferences.GetProperty("active").GetString() != expectedProfile)
                    throw new InvalidOperationException("Активный профиль изменился.");
                if (!preferences.GetProperty("installation").GetProperty("prepared").GetBoolean())
                    throw new InvalidOperationException("Сначала завершите подготовку игры и шейдеров.");
                var launchController = gamepads.Current.activeGamepad;
                gamepads.Pause(handoff: true);
                if (ReleaseDuringPlay)
                {
                    // Finish the WebMessageReceived callback before disposing its controller.
                    await Task.Yield();
                    if (IsDisposed) return null;
                    try
                    {
                        ReleaseBrowser();
                        lastTaskLog = await PlayWithOutputs(preferences, launchController);
                    }
                    catch (Exception ex) { launchError = ex.Message; }
                    finally { if (!IsDisposed) await RestoreBrowser(); }
                    // The new document requests a fresh snapshot itself.
                    return null;
                }
                try
                {
                    if (HibernateDuringPlay) await HibernateShell();
                    lastTaskLog = await PlayWithOutputs(preferences, launchController);
                }
                finally
                {
                    if (!IsDisposed)
                    {
                        if (HibernateDuringPlay) ResumeShell();
                        gamepads.Start();
                    }
                }
                return await ProfileState();
            case "create": case "rename":
                if (!Regex.IsMatch(value, @"\A(?=.*[A-Z])(?=.*[0-9])(?=.*[!?._-])[A-Za-z0-9!?._-]{10,24}\z"))
                    throw new InvalidOperationException("Для имени нужны 10–24 символа, заглавная английская буква, цифра и один из знаков ! ? . _ -");
                pendingAction = pendingProfile = null;
                await Native("profile-" + action + ":" + value, expectedProfile: expectedProfile);
                return await ProfileState();
            case "activate":
                pendingAction = pendingProfile = null;
                if (value != "default" && (value.Length != 32 || value.Any(c => !Uri.IsHexDigit(c))))
                    throw new InvalidOperationException("Профиль не найден.");
                await Native("profile-activate:" + value);
                return await ProfileState();
            case "avatar":
                if (!Regex.IsMatch(value, @"\A(?:[0-9]|1[0-9]|2[0-8])[0-3]\z")) throw new InvalidOperationException("Выберите аватар.");
                await Native("profile-avatar:" + value, expectedProfile: expectedProfile);
                return await ProfileState();
            case "arm":
                if (value is not ("reset" or "delete" or "discard-setup") && !IsLocalCheat(value)) throw new InvalidOperationException("Неизвестное действие.");
                pendingAction = pendingProfile = null;
                var profileState = await ProfileState();
                if (profileState.GetProperty("active").GetString() != expectedProfile)
                    throw new InvalidOperationException("Активный профиль изменился.");
                if (value == "delete" && profileState.GetProperty("profiles").GetArrayLength() <= 1)
                    throw new InvalidOperationException("Сначала создайте другой профиль.");
                pendingAction = value;
                pendingProfile = profileState.GetProperty("active").GetString();
                armedAt = Stopwatch.GetTimestamp();
                return null;
            case "cancel": pendingAction = pendingProfile = null; return null;
            case "discard-setup":
            {
                if (pendingAction != action || pendingProfile != value || pendingProfile != expectedProfile ||
                    Stopwatch.GetElapsedTime(armedAt).TotalSeconds < 2)
                    throw new InvalidOperationException("Подтвердите отмену после окончания отсчёта.");
                pendingAction = pendingProfile = null;
                var draft = await ProfileState();
                if (value == "default" || draft.GetProperty("active").GetString() != value ||
                    draft.GetProperty("profiles").GetArrayLength() < 2 || !draft.TryGetProperty("setupStep", out _))
                    throw new InvalidOperationException("Отменить можно только создание дополнительного профиля.");
                await Native("profile-delete:confirmed", expectedProfile: expectedProfile);
                return await ProfileState();
            }
            case "reset": case "delete":
                if (pendingAction != action || pendingProfile != expectedProfile || Stopwatch.GetElapsedTime(armedAt).TotalSeconds < 5 ||
                    pendingProfile != (await ProfileState()).GetProperty("active").GetString())
                    throw new InvalidOperationException("Подтвердите действие после окончания отсчёта.");
                pendingAction = pendingProfile = null;
                await Native("profile-" + action + ":confirmed", expectedProfile: expectedProfile);
                return await ProfileState();
            case "import": case "export":
                using (FileDialog picker = action == "import" ? new OpenFileDialog() : new SaveFileDialog {
                    FileName = $"Reclassified-profile-{DateTime.Now:yyyyMMdd-HHmmss}.zip",
                    // The archive writer creates new files exclusively.
                    OverwritePrompt = false
                })
                {
                    picker.Title = DialogCopy(action == "import" ? DialogLabel.Import : DialogLabel.Export, uiLocale);
                    picker.Filter = "Reclassified (*.zip)|*.zip";
                    picker.DefaultExt = "zip";
                    picker.AddExtension = true;
                    if (picker.ShowDialog(this) != DialogResult.OK) return null;
                    if (action == "import") pendingAction = pendingProfile = null;
                    else if (File.Exists(picker.FileName))
                        throw new InvalidOperationException("Такой файл уже существует. Выберите другое имя для архива.");
                    await Native("profile-" + action + ":" + picker.FileName, expectedProfile: expectedProfile);
                }
                return await ProfileState();
            default: throw new InvalidOperationException("Неизвестное действие.");
        }
    }

    // Hide the WebView2 control before its parent. Hiding only the form leaves the browser
    // controller visible, so TrySuspendAsync fails with ERROR_INVALID_STATE.
    private async Task HibernateShell()
    {
        try
        {
            var browser = web.CoreWebView2;
            web.Hide();
            Hide();
            if (browser is not null)
            {
                bool suspended = await browser.TrySuspendAsync();
                if (!suspended) { ReportHibernation("shell hibernate: suspension refused"); return; }
                TrimWorkingSets();
            }
        }
        catch (Exception ex) { ReportHibernation($"shell hibernate: {ex.Message} (0x{(ex.InnerException ?? ex).HResult:X8})"); }
    }

    // Undoes HibernateShell in the play finally. Resume is valid while the WebView is still
    // invisible and lifts the suspension immediately (the visible transition would auto-resume
    // anyway); every step is guarded on its own, because a Resume() failure must never leave
    // the shell hidden after the game exit. Activate returns the focused shell the owner
    // expects (the R-4 focus checks were validated gate-off; a gate-on pass is the
    // pre-promotion requirement). The wall-time line measures the restore cost after the trim.
    private void ResumeShell()
    {
        long started = Stopwatch.GetTimestamp();
        try
        {
            if (web.CoreWebView2 is { } browser) browser.Resume();
        }
        catch (Exception ex) { ReportHibernation("shell resume: " + ex.Message); }
        try { web.Show(); }
        catch (Exception ex) { ReportHibernation("shell resume: " + ex.Message); }
        try { Show(); }
        catch (Exception ex) { ReportHibernation("shell resume: " + ex.Message); }
        try { Activate(); }
        catch (Exception ex) { ReportHibernation("shell resume: " + ex.Message); }
        ReportHibernation(FormattableString.Invariant($"shell resume: restored in {Stopwatch.GetElapsedTime(started).TotalMilliseconds:F1} ms"));
    }

    // The trim behind the same gate: the suspended tree's pages stay committed but leave the
    // working set so the OS can reuse the RAM (~553 MB of msedgewebview2 + the shell itself at
    // the x/instr138/shellres steady). The pids come from the WebView2 process model itself —
    // Environment.GetProcessInfos = every process using THIS user data folder (crashpad
    // excluded; the single-instance mutex makes the folder ours) — and each pid is re-verified
    // by image name before the call, closing the pid-reuse race. Pages soft-fault back on
    // demand at resume; nothing extra runs on the restore path.
    private void TrimWorkingSets()
    {
        // The shell itself counts as one enumerated target, so a partial trim (an ACCESS_DENIED
        // class, a stale pid) is always visible in the ratio, never silent.
        int enumerated = 1, trimmed = 0;
        try
        {
            if (EmptyWorkingSet(GetCurrentProcess())) trimmed++;
            if (environment is { } webEnvironment)
                foreach (var info in webEnvironment.GetProcessInfos())
                {
                    enumerated++;
                    var handle = OpenProcess(WorkingSetAccess, false, info.ProcessId);
                    if (handle == IntPtr.Zero) continue;
                    try
                    {
                        var name = new StringBuilder(512);
                        int size = name.Capacity;
                        if (QueryFullProcessImageName(handle, 0, name, ref size) &&
                            string.Equals(Path.GetFileName(name.ToString()), "msedgewebview2.exe", StringComparison.OrdinalIgnoreCase) &&
                            EmptyWorkingSet(handle))
                            trimmed++;
                    }
                    finally { CloseHandle(handle); }
                }
        }
        catch (Exception ex) { ReportHibernation("shell hibernate: trim incomplete, " + ex.Message); }
        ReportHibernation(FormattableString.Invariant($"shell hibernate: trimmed {trimmed}/{enumerated} working sets"));
    }

    private static void ReportHibernation(string message)
    {
        Console.Error.WriteLine(message);
        if (string.IsNullOrWhiteSpace(HibernationLog)) return;
        try
        {
            File.AppendAllText(HibernationLog, $"{DateTimeOffset.UtcNow:O} {message}{Environment.NewLine}");
        }
        catch (Exception ex) when (ex is IOException or UnauthorizedAccessException or ArgumentException or NotSupportedException)
        {
            Console.Error.WriteLine("shell hibernate: could not write diagnostics: " + ex.Message);
        }
    }

    private static int? ReadSetupStep(string path)
    {
        var marker = new FileInfo(path);
        if (!marker.Exists || marker.Attributes.HasFlag(FileAttributes.ReparsePoint) || marker.Length > 16)
            return null;
        return int.TryParse(File.ReadAllText(path), out int step) && step is >= 0 and < 13 ? step : null;
    }

    // A single installed edition may temporarily replace an unavailable preference.
    // Cache only the catalog hint. Every snapshot still checks the current library.
    private string? inferredCatalog;
    private async Task<(JsonObject Data, Installation Setup, string Region)> ReadEditionState()
    {
        string? hint = inferredCatalog, owner = null;
        for (int attempt = 0; attempt < 2; ++attempt)
        {
            string task = hint == null ? "profile-state" : "profile-state:" + hint;
            var data = JsonNode.Parse(await Native(task, expectedProfile: owner))!.AsObject();
            // The receipt includes this profile's renderer and monitor. Merge before
            // either inspection, including retries for an inferred edition.
            foreach (var item in ReadOutputs(OutputsPath(data)))
            {
                data["settings"]![item.Key] = item.Value!.GetValue<string>();
                data["settingDefaults"]![item.Key] = "";
            }
            var snapshot = JsonSerializer.SerializeToElement(data);
            var setup = InspectInstallation(snapshot);
            bool inferred = setup.edition.Length == 0 && setup.editions.Length == 1;
            string region = inferred ? setup.editions[0] : Edition(snapshot);
            if (data["trophyEdition"]?.GetValue<string>() != region)
            {
                // Discard the whole snapshot. Never combine different players' records.
                owner = data["active"]!.GetValue<string>();
                hint = region;
                inferredCatalog = null;
                continue;
            }
            if (inferred)
            {
                data["inferredEdition"] = true;
                data["settings"]!["codbod_edition"] = region;
                data["settings"]!["game_language"] = EditionLanguages(region)[0];
                setup = InspectInstallation(JsonSerializer.SerializeToElement(data));
                if (setup.edition != region) break;
            }
            inferredCatalog = inferred ? region : null;
            return (data, setup, region);
        }
        throw new InvalidOperationException("Проверьте файлы выбранного региона, версию игры и наличие базовой среды Reclassified.");
    }

    private async Task<JsonElement> ProfileState()
    {
        await RecoverStorage();
        var (data, setup, region) = await ReadEditionState();
        RestoreTrackedRanks(data);
        data["displayDevice"] = JsonSerializer.SerializeToNode(lastDisplay = CurrentDisplay());
        var progress = SetupProgressFile(data["savePath"]!.GetValue<string>());
        if (ReadSetupStep(progress) is int step)
        {
            data["setupStep"] = step;
            // A restart before the first reply can leave no WebView return key.
            var previous = new FileInfo(Path.Combine(Path.GetDirectoryName(progress)!, "setup-return.txt"));
            try
            {
                if (previous.Exists && previous.Length <= 32 && !previous.Attributes.HasFlag(FileAttributes.ReparsePoint))
                {
                    var target = File.ReadAllText(previous.FullName);
                    if (target == "default" || Regex.IsMatch(target, @"\A[a-f0-9]{32}\z"))
                        data["setupReturn"] = target;
                }
            }
            catch (Exception ex) when (ex is IOException or UnauthorizedAccessException) { }
            // Older WebViews stored the return ID only in browser storage.
            // Offer a completed alternative if that storage was cleared.
            var active = data["active"]!.GetValue<string>();
            if (active != "default" && data["profiles"] is JsonArray profiles)
                foreach (var candidate in profiles)
                {
                    if (candidate?["id"]?.GetValue<string>() is not string id || id == active ||
                        candidate["directory"]?.GetValue<string>() is not string path) continue;
                    var folder = new DirectoryInfo(path);
                    if (!folder.Exists || folder.Attributes.HasFlag(FileAttributes.ReparsePoint) ||
                        File.Exists(Path.Combine(folder.FullName, "setup-step.txt"))) continue;
                    data["setupFallback"] = id;
                    break;
                }
        }
        if (launchError != null)
        {
            data["launchError"] = launchError;
            launchError = null;
        }
        data["firmwareDownloadVersion"] = SonyFirmwareVersion;
        data["hudPresets"] = ReadProfileHudPresets(data["savePath"]!.GetValue<string>(), data["hud"]!.AsArray().Count);
        if (region != TitleId) data["settings"]!["game_languages"] = string.Join(",", EditionLanguages(region));
        data["fileStorage"] = JsonSerializer.SerializeToNode(StorageLocations(
            data["libraryPath"]!.GetValue<string>(), data["savePath"]!.GetValue<string>(), region));
        data["installation"] = JsonSerializer.SerializeToNode(setup);
        return JsonSerializer.SerializeToElement(data);
    }

    // The log viewer exposes only the head and tail. Keep draining both pipes
    // during long sessions without retaining every line in the sleeping shell.
    private static async Task<string> ReadTaskLogAsync(StreamReader stream)
    {
        const int half = 16000;
        var chunk = new char[4096];
        var log = new StringBuilder();
        bool clipped = false;
        int n;
        while ((n = await stream.ReadAsync(chunk.AsMemory()).ConfigureAwait(false)) > 0)
        {
            log.Append(chunk, 0, n);
            if (log.Length <= 2 * half) continue;
            log.Remove(half, log.Length - 2 * half);
            clipped = true;
        }
        if (clipped) log.Insert(half, "\n…\n");
        return log.ToString();
    }

    private async Task<string> Native(string? task, string[]? arguments = null, string? gamepadGuid = null,
        JsonElement? outputs = null, string? outputReply = null, string? displayReply = null, MonitorList? monitors = null, bool noHud = false, string? expectedProfile = null)
    {
        var start = new ProcessStartInfo(backend)
        {
            UseShellExecute = false, CreateNoWindow = true,
            RedirectStandardOutput = true, RedirectStandardError = true,
            StandardOutputEncoding = Encoding.UTF8, StandardErrorEncoding = Encoding.UTF8,
            WorkingDirectory = AppContext.BaseDirectory,
        };
        start.Environment.Remove("ATIV_EXPECTED_PROFILE");
        if (expectedProfile != null) start.Environment["ATIV_EXPECTED_PROFILE"] = expectedProfile;
        // A newly selected WebView profile has to resume its wizard even if
        // reading the first snapshot fails or the shell closes immediately.
        start.Environment.Remove("ATIV_CODBOD_DRAFT");
        if (task?.StartsWith("profile-create:", StringComparison.Ordinal) == true)
            start.Environment["ATIV_CODBOD_DRAFT"] = "1";
        // Python normally prefers TMPDIR while the desktop host uses TMP.
        // Keep archive extraction and guarded cleanup under the same root.
        if (task?.StartsWith("source-archive:", StringComparison.Ordinal) == true)
            start.Environment["TMPDIR"] = ArchiveTempRoot();
        start.Environment.Remove("RECOMP_CODBOD_NO_HUD");
        start.Environment.Remove("RECOMP_CODBOD_OUTPUT_REPLY");
        start.Environment.Remove("RECOMP_CODBOD_DISPLAY_REPLY");
        start.Environment.Remove("RECOMP_DISPLAY_OUTPUT");
        start.Environment.Remove("RECOMP_DISPLAY_AUTO");
        bool playTask = task?.StartsWith("play:", StringComparison.Ordinal) == true;
        bool prepareTask = task?.StartsWith("prepare:", StringComparison.Ordinal) == true;
        if (outputs is { } choices && (playTask || prepareTask))
        {
            if (playTask)
            {
                if (noHud) start.Environment["RECOMP_CODBOD_NO_HUD"] = "1";
                if (outputReply != null) start.Environment["RECOMP_CODBOD_OUTPUT_REPLY"] = outputReply;
                if (displayReply != null) start.Environment["RECOMP_CODBOD_DISPLAY_REPLY"] = displayReply;
            }
            await Task.Run(() => OutputDevices.Apply(start, choices.GetProperty(AudioOutputKey).GetString()!,
                choices.GetProperty(RendererKey).GetString()!));
        }
        if (task is not null) start.Environment["ATIV_TASK"] = task;
        if ((task is "play:PCSB00232" or "play:PCSE00097" or "play:PCSB00213" or "play:PCSG00135") && gamepadGuid is not null)
            start.Environment["RECOMP_GAMEPAD_GUID"] = gamepadGuid;
        if (monitors != null && outputs is { } settings)
            monitors.Apply(start, settings.GetProperty(DisplayOutputKey).GetString()!);
        else if ((task is "play:PCSB00232" or "play:PCSE00097" or "play:PCSB00213" or "play:PCSG00135") && CurrentMonitor() is { } monitor)
        {
            int x = monitor.Left + (monitor.Right - monitor.Left) / 2;
            int y = monitor.Top + (monitor.Bottom - monitor.Top) / 2;
            start.Environment["RECOMP_DISPLAY_POINT"] = FormattableString.Invariant($"{x},{y}");
        }
        if (task == "build:PCSB00232" && start.Environment.TryGetValue("ATIV_CODBOD_BIN", out var selected))
            start.Environment["RECOMP_BIN"] = selected;
        foreach (var argument in arguments ?? []) start.ArgumentList.Add(argument);
        using var process = Process.Start(start) ?? throw new InvalidOperationException("Не удалось запустить Reclassified.");
        // Other tasks return structured payloads which must never be clipped.
        bool logOnly = task == "build:PCSB00232" || task?.StartsWith("play:", StringComparison.Ordinal) == true;
        var output = logOnly ? ReadTaskLogAsync(process.StandardOutput) : process.StandardOutput.ReadToEndAsync();
        var errors = logOnly ? ReadTaskLogAsync(process.StandardError) : process.StandardError.ReadToEndAsync();
        await process.WaitForExitAsync();
        var result = await output;
        var error = await errors;
        if (process.ExitCode != 0)
        {
            lastTaskLog = result + "\n" + error;
            Console.Error.WriteLine(error.Length > 0 ? error : result);
            if (task?.StartsWith("source-check:", StringComparison.Ordinal) == true)
                throw new InvalidOperationException("Выберите пакет или папку Black Ops Declassified. Источник не распознан.");
            if (task?.StartsWith("source-archive:", StringComparison.Ordinal) == true)
                throw new InvalidOperationException("Не удалось открыть архив. Выберите архив одного издания без пароля. Подробности в журнале.");
            if (task?.StartsWith("source-install:", StringComparison.Ordinal) == true || task?.StartsWith("source-stage:", StringComparison.Ordinal) == true)
                throw new InvalidOperationException("Проверьте базовую игру, выбранную версию и наличие лицензии для пакета. Подробности в журнале.");
            if (task?.StartsWith("preset-", StringComparison.Ordinal) == true)
                throw new InvalidOperationException("Этот пресет пока не сохранён или недоступен.");
            if (task?.StartsWith("settings-write:", StringComparison.Ordinal) == true)
                throw new InvalidOperationException("Не удалось записать эти параметры профиля.");
            throw new InvalidOperationException("Действие не выполнено. Проверьте выбранный профиль или файл.");
        }
        return result;
    }
}
