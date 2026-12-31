using System.Diagnostics;
using System.Runtime.InteropServices;
using Microsoft.Web.WebView2.Core;

internal sealed partial class Shell
{
    private int mixerRevision;
    private readonly SemaphoreSlim mixerScan = new(1, 1);

    // Web Audio opens its stream in a WebView2 child. The session can appear a
    // little after the first playback event. Coalesce events, never poll at idle.
    private async void RefreshMixerIcon()
    {
        int revision = ++mixerRevision;
        var owner = environment;
        if (owner == null) return;
        try
        {
            foreach (int delay in new[] { 120, 650, 1800 })
            {
                await Task.Delay(delay);
                if (revision != mixerRevision || owner != environment || Disposing || IsDisposed) return;
                await mixerScan.WaitAsync();
                try
                {
                    if (revision != mixerRevision || owner != environment || Disposing || IsDisposed) return;
                    DateTime observed = DateTime.UtcNow;
                    var ids = owner.GetProcessInfos().Select(info => info.ProcessId).ToHashSet();
                    string icon = Application.ExecutablePath;
                    await Task.Run(() => OutputDevices.LabelSessions(ids, observed, icon));
                }
                finally { mixerScan.Release(); }
            }
        }
        catch (Exception ex) when (ex is COMException or InvalidOperationException or ArgumentException or
                                       InvalidCastException or System.ComponentModel.Win32Exception or NotSupportedException)
        {
            // Metadata is optional, including when a device or the browser is being removed.
        }
    }

    private void BrowserAudioChanged(object? sender, object args)
    {
        if (Disposing || IsDisposed || web.IsDisposed) return;
        try
        {
            if (sender is CoreWebView2 view && view == web.CoreWebView2 && view.IsDocumentPlayingAudio)
                RefreshMixerIcon();
        }
        catch (Exception ex) when (ex is COMException or InvalidOperationException) { }
    }
}

internal static partial class OutputDevices
{
    // Do not change routing, grouping, mute or volume. A successful GetProcessId
    // with AUDCLNT_S_NO_SINGLE_PROCESS is ambiguous and must also be rejected.
    internal static void LabelSessions(HashSet<int> webProcesses, DateTime observed, string icon)
    {
        var devices = (IDeviceEnumerator)new DeviceEnumerator();
        IDeviceCollection? outputs = null;
        try
        {
            devices.EnumAudioEndpoints(0, 1, out outputs);
            outputs.GetCount(out uint count);
            for (uint i = 0; i < count; ++i)
            {
                if (outputs.Item(i, out var output) < 0) continue;
                try { LabelEndpoint(output, webProcesses, observed, icon); }
                catch (COMException) { } // An endpoint can disappear mid-enumeration.
                finally { Marshal.ReleaseComObject(output); }
            }
        }
        finally
        {
            if (outputs != null) Marshal.ReleaseComObject(outputs);
            Marshal.ReleaseComObject(devices);
        }
    }

    private static void LabelEndpoint(IDevice output, HashSet<int> webProcesses, DateTime observed, string icon)
    {
        Guid iid = typeof(ISessionManager).GUID;
        output.Activate(ref iid, 23, IntPtr.Zero, out var manager); // CLSCTX_ALL
        ISessions? sessions = null;
        try
        {
            manager.GetSessionEnumerator(out sessions);
            sessions.GetCount(out int count);
            for (int i = 0; i < count; i++)
            {
                if (sessions.GetSession(i, out var control) < 0) continue;
                try
                {
                    if (control is not ISession session || session.GetState(out int state) != 0 || state != 1 ||
                        session.GetProcessId(out int pid) != 0 || pid <= 0 ||
                        (pid != Environment.ProcessId && !webProcesses.Contains(pid))) continue;
                    using var app = Process.GetProcessById(pid);
                    // Hold an OS handle and check the owner again before touching the session.
                    _ = app.SafeHandle;
                    if (app.HasExited || app.StartTime.ToUniversalTime() > observed || (pid != Environment.ProcessId &&
                        !app.ProcessName.Equals("msedgewebview2", StringComparison.OrdinalIgnoreCase))) continue;
                    if (session.GetProcessId(out int current) != 0 || current != pid) continue;
                    session.GetIconPath(out string? path);
                    if (!string.Equals(path, icon, StringComparison.OrdinalIgnoreCase))
                        session.SetIconPath(icon, IntPtr.Zero);
                    session.GetDisplayName(out string? name);
                    if (name != "Reclassified") session.SetDisplayName("Reclassified", IntPtr.Zero);
                }
                catch (Exception ex) when (ex is COMException or ArgumentException or InvalidOperationException or
                                               System.ComponentModel.Win32Exception) { }
                finally { Marshal.ReleaseComObject(control); }
            }
        }
        finally
        {
            if (sessions != null) Marshal.ReleaseComObject(sessions);
            Marshal.ReleaseComObject(manager);
        }
    }

    [ComImport, Guid("77aa99a0-1bd6-484f-8bc7-2c654c9a9b6f"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    private interface ISessionManager
    {
        void GetAudioSessionControl();
        void GetSimpleAudioVolume();
        void GetSessionEnumerator(out ISessions sessions);
    }

    [ComImport, Guid("e2f5bb11-0570-40ca-acdd-3aa01277dee8"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    private interface ISessions
    {
        void GetCount(out int count);
        [PreserveSig] int GetSession(int index, [MarshalAs(UnmanagedType.IUnknown)] out object control);
    }

    [ComImport, Guid("bfb7ff88-7239-4fc9-8fa2-07c950be9c6d"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    private interface ISession
    {
        [PreserveSig] int GetState(out int state);
        void GetDisplayName([MarshalAs(UnmanagedType.LPWStr)] out string? name);
        void SetDisplayName([MarshalAs(UnmanagedType.LPWStr)] string name, IntPtr context);
        void GetIconPath([MarshalAs(UnmanagedType.LPWStr)] out string? path);
        void SetIconPath([MarshalAs(UnmanagedType.LPWStr)] string path, IntPtr context);
        void GetGroupingParam();
        void SetGroupingParam();
        void RegisterAudioSessionNotification();
        void UnregisterAudioSessionNotification();
        void GetSessionIdentifier();
        void GetSessionInstanceIdentifier();
        [PreserveSig] int GetProcessId(out int pid);
    }
}
