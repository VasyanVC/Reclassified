using System.Runtime.InteropServices;
using System.Text;

// SDL discovery keeps the device identity and capabilities consistent with the game.
internal sealed class LauncherGamepads : IDisposable
{
    internal sealed record Device(string id, string name, string family, string connection, bool rumble, bool gyro);
    internal sealed record Snapshot(Device[] gamepads, string? activeGamepad, Device? customGamepad = null);
    internal sealed record Axes(float lx, float ly, float rx, float ry);
    internal sealed record GyroRates(float pitch, float yaw, float roll);
    internal sealed record Diagnostics(string kind, string? id, string? name, Axes? axes, GyroRates? gyro,
        float[]? rawAxes = null, bool[]? rawButtons = null, uint pressed = 0);

    private const uint GamepadSubsystem = 0x2000;
    private const int PollInterval = 30;
    private const int DiscoveryInterval = 400;
    private const int StandbyInterval = 1600;
    private const int StartRepeat = 400;
    private const int RepeatInterval = 115;
    private const int StickEnter = 16000;
    private const int StickExit = 10000;
    private const int ScrollDeadzone = 6553;
    private const int ScrollSteps = 1000;
    private const int Accelerometer = 1;
    private const int Gyroscope = 2;
    private const string RumbleProperty = "SDL.joystick.cap.rumble";
    private const string RgbLedProperty = "SDL.joystick.cap.rgb_led";
    private const string Library = "SDL3.dll";

    private enum Button { South = 0, East = 1, Up = 11, Down, Left, Right }
    private enum Direction { None, Up, Down, Left, Right }
    private readonly record struct Input(Direction Move, int Scroll, bool Confirm, bool Back);

    private sealed class Controller(IntPtr handle, Device device)
    {
        internal IntPtr Handle { get; } = handle;
        internal Device Device { get; set; } = device;
        internal Input Previous { get; set; }
        internal bool Armed { get; set; }
        internal long RepeatAt { get; set; }
    }

    private readonly System.Windows.Forms.Timer timer = new() { Interval = PollInterval };
    private readonly Dictionary<uint, Controller> controllers = [];
    private readonly Func<bool> acceptsNavigation;
    private readonly Action<Snapshot> devicesChanged;
    private readonly Action<string> navigate;
    private readonly Action<Diagnostics>? diagnosticsChanged;
    private readonly float[] sensorRates = new float[3];
    private Snapshot lastSnapshot = new([], null);
    private uint activeInstance;
    private string? preferredGuid;
    private long discoverAt;
    private long nextLightAttempt;
    private Controller? illuminated;
    private Controller? rumblingController;
    private Controller? sensorController;
    private IntPtr rawJoystick;
    private Device? rawDevice;
    private bool sensorEnabled;
    private string? diagnosticsKind;
    private bool running;
    private bool available = true;
    private bool keyboardOnly;
    private bool scrolling;

    internal LauncherGamepads(Func<bool> acceptsNavigation, Action<Snapshot> devicesChanged, Action<string> navigate,
        Action<Diagnostics>? diagnosticsChanged = null, bool keyboardOnly = false)
    {
        this.acceptsNavigation = acceptsNavigation;
        this.devicesChanged = devicesChanged;
        this.navigate = navigate;
        this.diagnosticsChanged = diagnosticsChanged;
        this.keyboardOnly = keyboardOnly;
        timer.Tick += (_, _) => Poll();
    }

    internal Snapshot Current => lastSnapshot;

    private bool minimized, background;

    // Wake on WM_DEVICECHANGE. Do not call SDL inside the native message pump.
    // The timer remains a fallback for virtual devices without a broadcast.
    internal void DevicesChanged()
    {
        if (!running || minimized) return;
        discoverAt = 0;
        if (timer.Interval != PollInterval) timer.Interval = PollInterval;
    }

    internal void SetForeground(bool active)
    {
        background = !active;
        if (!running || minimized) return;
        if (background)
        {
            PublishScroll(0);
            StopSensor();
            foreach (var controller in controllers.Values) controller.Armed = false;
        }
        discoverAt = 0;
        timer.Interval = background ? StandbyInterval : PollInterval;
    }

    internal void SetMinimized(bool value)
    {
        if (minimized == value) return;
        minimized = value;
        if (!running) return;
        if (value)
        {
            timer.Stop();
            PublishScroll(0);
            StopSensor();
            StopRumble();
            foreach (var controller in controllers.Values) controller.Armed = false;
        }
        else
        {
            discoverAt = 0;
            timer.Interval = PollInterval;
            timer.Start();
        }
    }

    internal void Start()
    {
        if (running || !available) return;
        try
        {
            // Advertise enhanced capabilities without changing the Bluetooth report until an effect is used.
            SDL_SetHint("SDL_JOYSTICK_ENHANCED_REPORTS", "auto");
            SDL_SetHint("SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS", "1");
            if (!SDL_InitSubSystem(GamepadSubsystem))
            {
                available = false;
                return;
            }
            running = true;
            SDL_SetGamepadEventsEnabled(false);
            SDL_SetJoystickEventsEnabled(false);
            discoverAt = 0;
            if (!minimized) { Poll(); timer.Start(); }
        }
        catch (Exception ex) when (ex is DllNotFoundException or EntryPointNotFoundException or BadImageFormatException)
        {
            available = false;
            Pause();
        }
    }

    internal void Pause(bool handoff = false)
    {
        if (!running) return;
        timer.Stop();
        PublishScroll(0);
        if (controllers.TryGetValue(activeInstance, out var active)) preferredGuid = active.Device.id;
        SetDiagnostics("off");
        StopRumble();
        if (!handoff) ClearLight();
        illuminated = null;
        nextLightAttempt = 0;
        foreach (var controller in controllers.Values) SDL_CloseGamepad(controller.Handle);
        controllers.Clear();
        CloseRawJoystick();
        activeInstance = 0;
        SDL_QuitSubSystem(GamepadSubsystem);
        running = false;
    }

    public void Dispose()
    {
        Pause();
        timer.Dispose();
    }

    internal bool TestRumble(string id, int strength = 85)
    {
        if (!running || keyboardOnly) return false;
        var controller = controllers.GetValueOrDefault(activeInstance);
        if (controller?.Device.id != id)
            controller = controllers.Values.FirstOrDefault(pad => pad.Device.id == id);
        if (controller is null || !controller.Device.rumble || !SDL_GamepadConnected(controller.Handle)) return false;
        var gain = (ushort)(ushort.MaxValue * Math.Clamp(strength, 0, 100) / 100);
        if (rumblingController != controller) StopRumble();
        if (!SDL_RumbleGamepad(controller.Handle, gain, gain, gain == 0 ? 0u : 320u)) return false;
        rumblingController = gain == 0 ? null : controller;
        return true;
    }

    internal bool SetInputMode(string mode)
    {
        if (mode is not ("kbm" or "auto" or "pad")) return false;
        bool nextKeyboardOnly = mode == "kbm";
        if (keyboardOnly == nextKeyboardOnly) return true;
        keyboardOnly = nextKeyboardOnly;
        if (keyboardOnly)
        {
            PublishScroll(0);
            SetDiagnostics("off");
            StopRumble();
            ClearLight();
            CloseRawJoystick();
        }
        discoverAt = 0;
        nextLightAttempt = 0;
        foreach (var controller in controllers.Values) controller.Armed = false;
        if (running)
        {
            timer.Interval = PollInterval;
            Publish();
        }
        return true;
    }

    private void StopRumble()
    {
        if (rumblingController is { } controller && SDL_GamepadConnected(controller.Handle))
            SDL_RumbleGamepad(controller.Handle, 0, 0, 0);
        rumblingController = null;
    }

    internal bool SetDiagnostics(string kind)
    {
        if (kind is not ("off" or "sticks" or "custom-sticks" or "gyro" or "preview" or "custom-preview")) return false;
        if ((!running || keyboardOnly) && kind != "off") return false;
        var next = kind == "off" ? null : kind;
        if (diagnosticsKind == next) return true;
        StopSensor();
        diagnosticsKind = next;
        if (next is "sticks" or "custom-sticks") PublishScroll(0);
        return true;
    }

    private void StopSensor()
    {
        if (sensorEnabled && sensorController is { } controller && SDL_GamepadConnected(controller.Handle))
            SDL_SetGamepadSensorEnabled(controller.Handle, Gyroscope, false);
        sensorController = null;
        sensorEnabled = false;
    }

    private void PublishDiagnostics(Controller? controller)
    {
        if (diagnosticsKind is not { } request) return;
        bool custom = request is "custom-sticks" or "custom-preview";
        var kind = custom ? request["custom-".Length..] : request;
        if (custom && rawDevice is { } device && SDL_JoystickConnected(rawJoystick))
        {
            var (rawAxes, rawButtons) = ReadRawInputs(rawJoystick);
            var fallback = new Axes(rawAxes.ElementAtOrDefault(0), rawAxes.ElementAtOrDefault(1),
                rawAxes.ElementAtOrDefault(2), rawAxes.ElementAtOrDefault(3));
            diagnosticsChanged?.Invoke(new(kind, device.id, device.name, fallback, null, rawAxes, rawButtons));
            return;
        }
        if (controller is null || !SDL_GamepadConnected(controller.Handle))
        {
            StopSensor();
            diagnosticsChanged?.Invoke(new(kind, null, null, null, null));
            return;
        }
        var handle = controller.Handle;
        var axes = new Axes(NormalizeAxis(SDL_GetGamepadAxis(handle, 0)), NormalizeAxis(SDL_GetGamepadAxis(handle, 1)),
            NormalizeAxis(SDL_GetGamepadAxis(handle, 2)), NormalizeAxis(SDL_GetGamepadAxis(handle, 3)));
        GyroRates? gyro = null;
        if (kind != "gyro")
        {
            var joystick = custom ? SDL_GetGamepadJoystick(handle) : IntPtr.Zero;
            if (joystick != IntPtr.Zero)
            {
                var (rawAxes, rawButtons) = ReadRawInputs(joystick);
                diagnosticsChanged?.Invoke(new(kind, controller.Device.id, controller.Device.name, axes, null, rawAxes, rawButtons));
                return;
            }
        }
        else
        {
            if (sensorController != controller)
            {
                StopSensor();
                sensorController = controller;
                sensorEnabled = controller.Device.gyro && SDL_SetGamepadSensorEnabled(handle, Gyroscope, true);
            }
            if (sensorEnabled && SDL_GetGamepadSensorData(handle, Gyroscope, sensorRates, sensorRates.Length) &&
                Array.TrueForAll(sensorRates, float.IsFinite))
            {
                const float degrees = 180f / MathF.PI;
                gyro = new(sensorRates[0] * degrees, sensorRates[1] * degrees, sensorRates[2] * degrees);
            }
        }
        // The bit positions follow the existing vitaPadInputs order, including analog triggers.
        uint pressed = 0;
        ReadOnlySpan<int> buttons = [0, 1, 2, 3, 9, 10, -1, -1, 4, 6, 7, 8, 11, 12, 13, 14, 5, 20, -1, -1, 15];
        for (int i = 0; i < buttons.Length; i++)
            if (buttons[i] >= 0 && SDL_GetGamepadButton(handle, (Button)buttons[i])) pressed |= 1u << i;
        if (SDL_GetGamepadAxis(handle, 4) > 4096) pressed |= 1u << 6;
        if (SDL_GetGamepadAxis(handle, 5) > 4096) pressed |= 1u << 7;
        diagnosticsChanged?.Invoke(new(kind, controller.Device.id, controller.Device.name, axes, gyro, pressed: pressed));
    }

    private static float NormalizeAxis(short value) => value / (value < 0 ? 32768f : 32767f);

    private static (float[] axes, bool[] buttons) ReadRawInputs(IntPtr joystick)
    {
        var axes = new float[Math.Clamp(SDL_GetNumJoystickAxes(joystick), 0, 32)];
        var buttons = new bool[Math.Clamp(SDL_GetNumJoystickButtons(joystick), 0, 128)];
        for (int i = 0; i < axes.Length; i++) axes[i] = NormalizeAxis(SDL_GetJoystickAxis(joystick, i));
        for (int i = 0; i < buttons.Length; i++) buttons[i] = SDL_GetJoystickButton(joystick, i);
        return (axes, buttons);
    }

    private void ClearLight()
    {
        if (illuminated is { } controller && SDL_GamepadConnected(controller.Handle))
            SDL_SetGamepadLED(controller.Handle, 0, 0, 0);
        illuminated = null;
    }

    private void UpdateLight(Controller? controller, long now)
    {
        if (illuminated == controller) return;
        ClearLight();
        if (controller is null || controller.Device.family != "playstation" || now < nextLightAttempt) return;
        nextLightAttempt = now + DiscoveryInterval;
        var handle = controller.Handle;
        if (SDL_GamepadConnected(handle) &&
            SDL_GetBooleanProperty(SDL_GetGamepadProperties(handle), RgbLedProperty, false) &&
            SDL_SetGamepadLED(handle, 255, 123, 33))
            illuminated = controller;
    }

    private void Poll()
    {
        SDL_UpdateGamepads();
        long now = Environment.TickCount64;
        if (now >= discoverAt)
        {
            int discovery = background || keyboardOnly ? StandbyInterval : DiscoveryInterval;
            discoverAt = now + discovery;
            Discover();
            DiscoverRawJoystick();
            int interval = background || keyboardOnly || (controllers.Count == 0 && rawJoystick == IntPtr.Zero)
                ? discovery : PollInterval;
            if (timer.Interval != interval) timer.Interval = interval;
        }

        string? action = null;
        uint actedInstance = 0;
        uint scrollInstance = 0;
        bool navigationAllowed = !background && !keyboardOnly && acceptsNavigation();
        foreach (var (instance, controller) in controllers)
        {
            if (!SDL_GamepadConnected(controller.Handle)) continue;
            if (!navigationAllowed)
            {
                controller.Armed = false;
                continue;
            }
            var previous = controller.Previous;
            var input = ReadInput(controller.Handle, previous, diagnosticsKind is not ("sticks" or "custom-sticks"));
            controller.Previous = input;
            if (!controller.Armed)
            {
                controller.Armed = input == default;
                continue;
            }
            bool moveChanged = input.Move != previous.Move;
            if (input.Scroll != 0 && Math.Sign(input.Scroll) != Math.Sign(previous.Scroll) &&
                (scrollInstance == 0 || instance == activeInstance))
                scrollInstance = instance;
            var command = input.Confirm && !previous.Confirm ? "confirm"
                : input.Back && !previous.Back ? "back"
                : input.Move != Direction.None &&
                  (moveChanged || (instance == activeInstance && now >= controller.RepeatAt))
                    ? input.Move.ToString().ToLowerInvariant() : null;
            if (moveChanged || command is "up" or "down" or "left" or "right")
                controller.RepeatAt = now + (moveChanged ? StartRepeat : RepeatInterval);
            if (command is null || (action is not null && instance != activeInstance)) continue;
            if (instance != activeInstance && !moveChanged && command is not ("confirm" or "back")) continue;
            action = command;
            actedInstance = instance;
        }

        if (actedInstance != 0) activeInstance = actedInstance;
        else if (scrollInstance != 0) activeInstance = scrollInstance;
        var active = controllers.GetValueOrDefault(activeInstance);
        if (!keyboardOnly) UpdateLight(active, now);
        Publish();
        if (navigationAllowed) PublishDiagnostics(active);
        if (action is not null) navigate(action);
        PublishScroll(navigationAllowed && active is { Armed: true } && SDL_GamepadConnected(active.Handle)
            ? active.Previous.Scroll : 0);
    }

    private void PublishScroll(int value)
    {
        if (value != 0 || scrolling)
            navigate(FormattableString.Invariant($"scroll:{value}"));
        scrolling = value != 0;
    }

    private void Discover()
    {
        var list = SDL_GetGamepads(out int count);
        if (list == IntPtr.Zero) return;
        if (count == 0 && controllers.Count == 0)
        {
            SDL_free(list);
            return;
        }
        HashSet<uint> connected = [];
        try
        {
            for (int i = 0; i < count; i++)
            {
                uint instance = unchecked((uint)Marshal.ReadInt32(list, i * sizeof(uint)));
                connected.Add(instance);
                if (!controllers.TryGetValue(instance, out var controller))
                {
                    var handle = SDL_OpenGamepad(instance);
                    if (handle == IntPtr.Zero) continue;
                    controller = new(handle, Describe(instance, handle));
                    controllers.Add(instance, controller);
                }
                else
                {
                    controller.Device = Describe(instance, controller.Handle, controller.Device.id);
                }
            }
        }
        finally { SDL_free(list); }

        foreach (var key in controllers.Keys.Where(key => !connected.Contains(key)).ToArray())
        {
            var controller = controllers[key];
            if (sensorController == controller) StopSensor();
            if (illuminated == controller) ClearLight();
            if (rumblingController == controller) StopRumble();
            SDL_CloseGamepad(controller.Handle);
            controllers.Remove(key);
        }
        if (!controllers.ContainsKey(activeInstance))
        {
            activeInstance = controllers.FirstOrDefault(pair => pair.Value.Device.id == preferredGuid).Key;
            if (activeInstance == 0) activeInstance = controllers.Keys.FirstOrDefault();
        }
    }

    private void Publish()
    {
        var activeGuid = keyboardOnly ? null : controllers.GetValueOrDefault(activeInstance)?.Device.id;
        // A poll normally observes exactly the previous list. Allocate only for changes.
        if (lastSnapshot.activeGamepad == activeGuid && lastSnapshot.customGamepad == rawDevice &&
            lastSnapshot.gamepads.Length == controllers.Count)
        {
            int matched = 0;
            foreach (var pad in controllers.Values)
            {
                if (lastSnapshot.gamepads[matched] != pad.Device) break;
                ++matched;
            }
            if (matched == controllers.Count) return;
        }
        var devices = controllers.Values.Select(pad => pad.Device).ToArray();
        lastSnapshot = new(devices, activeGuid, rawDevice);
        devicesChanged(lastSnapshot);
    }

    private static Device Describe(uint instance, IntPtr handle, string? id = null)
    {
        if (id is null)
        {
            byte[] guid = new byte[33];
            SDL_GUIDToString(SDL_GetGamepadGUIDForID(instance), guid, guid.Length);
            id = Encoding.ASCII.GetString(guid, 0, 32);
        }
        int type = SDL_GetRealGamepadType(handle);
        if (type < 2) type = SDL_GetGamepadType(handle);
        var family = ControllerFamily(type, type < 2 ? Marshal.PtrToStringUTF8(SDL_GetGamepadName(handle)) : null);
        var connection = ConnectionName(SDL_GetGamepadConnectionState(handle));
        bool rumble = SDL_GetBooleanProperty(SDL_GetGamepadProperties(handle), RumbleProperty, false);
        bool gyro = SDL_GamepadHasSensor(handle, Gyroscope) && SDL_GamepadHasSensor(handle, Accelerometer);
        return new(id, "Controller", family, connection, rumble, gyro);
    }

    // Some mapped adapters expose only the standard SDL type. Never infer sensors from a label.
    internal static string ControllerFamily(int type, string? name)
    {
        if (type < 2 && !string.IsNullOrWhiteSpace(name))
        {
            var model = string.Concat(name.Where(char.IsLetterOrDigit)).ToLowerInvariant();
            if (model.Contains("dualsense") || model.Contains("dualshock") || model.Contains("playstation3controller")) return "playstation";
            if (model.Contains("xbox") || model.Contains("xinputcontroller")) return "xbox";
            if (model.Contains("wiiupro") || model.Contains("wiiugamepad") || model.Contains("joycon") ||
                model.Contains("switchpro") || model.Contains("nintendoswitch")) return "nintendo";
        }
        return type switch
        {
            2 or 3 => "xbox",        // Xbox 360, Xbox One and newer Xbox mappings
            4 or 5 or 6 => "playstation",
            7 or 8 or 9 or 10 or 11 => "nintendo",
            _ => "other"
        };
    }

    private void DiscoverRawJoystick()
    {
        if (keyboardOnly) return;
        if (rawJoystick != IntPtr.Zero)
        {
            if (SDL_JoystickConnected(rawJoystick)) return;
            CloseRawJoystick();
        }

        var list = SDL_GetJoysticks(out int count);
        if (list == IntPtr.Zero) return;
        try
        {
            for (int i = 0; i < count; i++)
            {
                uint instance = unchecked((uint)Marshal.ReadInt32(list, i * sizeof(uint)));
                if (SDL_IsGamepad(instance)) continue;
                var joystick = SDL_OpenJoystick(instance);
                if (joystick == IntPtr.Zero) continue;
                rawJoystick = joystick;
                rawDevice = new($"joystick:{instance}", "Controller", "other",
                    ConnectionName(SDL_GetJoystickConnectionState(joystick)), false, false);
                return;
            }
        }
        finally { SDL_free(list); }
    }

    private void CloseRawJoystick()
    {
        if (rawJoystick != IntPtr.Zero) SDL_CloseJoystick(rawJoystick);
        rawJoystick = IntPtr.Zero;
        rawDevice = null;
    }

    private static string ConnectionName(int state) => state switch
    {
        1 => "wired",
        2 => "wireless",
        _ => "unknown"
    };

    private static Input ReadInput(IntPtr pad, Input previous, bool useSticks)
    {
        var move = SDL_GetGamepadButton(pad, Button.Up) ? Direction.Up
            : SDL_GetGamepadButton(pad, Button.Down) ? Direction.Down
            : SDL_GetGamepadButton(pad, Button.Left) ? Direction.Left
            : SDL_GetGamepadButton(pad, Button.Right) ? Direction.Right : Direction.None;
        if (move == Direction.None && useSticks)
        {
            int x = SDL_GetGamepadAxis(pad, 0), y = SDL_GetGamepadAxis(pad, 1);
            int threshold = previous.Move == Direction.None ? StickEnter : StickExit;
            if (Math.Abs(x) >= Math.Abs(y) && Math.Abs(x) >= threshold)
                move = x < 0 ? Direction.Left : Direction.Right;
            else if (Math.Abs(y) >= threshold)
                move = y < 0 ? Direction.Up : Direction.Down;
        }
        const int rightY = 3;
        int scroll = useSticks ? ScrollAmount(SDL_GetGamepadAxis(pad, rightY)) : 0;
        return new(move, scroll, SDL_GetGamepadButton(pad, Button.South), SDL_GetGamepadButton(pad, Button.East));
    }

    private static int ScrollAmount(short value)
    {
        int range = (value < 0 ? 32768 : 32767) - ScrollDeadzone;
        return Math.Sign(value) * Math.Max(0, Math.Abs((int)value) - ScrollDeadzone) * ScrollSteps / range;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct SdlGuid { public ulong First, Second; }

    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_SetHint(string name, string value);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_InitSubSystem(uint flags);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern void SDL_QuitSubSystem(uint flags);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern void SDL_SetGamepadEventsEnabled([MarshalAs(UnmanagedType.I1)] bool enabled);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern void SDL_SetJoystickEventsEnabled([MarshalAs(UnmanagedType.I1)] bool enabled);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern void SDL_UpdateGamepads();
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr SDL_GetGamepads(out int count);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr SDL_GetJoysticks(out int count);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_IsGamepad(uint instance);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr SDL_OpenJoystick(uint instance);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern void SDL_CloseJoystick(IntPtr joystick);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_JoystickConnected(IntPtr joystick);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern int SDL_GetJoystickConnectionState(IntPtr joystick);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern int SDL_GetNumJoystickAxes(IntPtr joystick);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern int SDL_GetNumJoystickButtons(IntPtr joystick);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern short SDL_GetJoystickAxis(IntPtr joystick, int axis);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_GetJoystickButton(IntPtr joystick, int button);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern void SDL_free(IntPtr pointer);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr SDL_OpenGamepad(uint instance);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr SDL_GetGamepadJoystick(IntPtr pad);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern void SDL_CloseGamepad(IntPtr pad);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_GamepadConnected(IntPtr pad);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern SdlGuid SDL_GetGamepadGUIDForID(uint instance);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern void SDL_GUIDToString(SdlGuid guid, [Out] byte[] text, int length);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr SDL_GetGamepadName(IntPtr pad);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern int SDL_GetRealGamepadType(IntPtr pad);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern int SDL_GetGamepadType(IntPtr pad);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern int SDL_GetGamepadConnectionState(IntPtr pad);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern uint SDL_GetGamepadProperties(IntPtr pad);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_GetBooleanProperty(
        uint properties, string name, [MarshalAs(UnmanagedType.I1)] bool defaultValue);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_GamepadHasSensor(IntPtr pad, int sensor);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_SetGamepadSensorEnabled(
        IntPtr pad, int sensor, [MarshalAs(UnmanagedType.I1)] bool enabled);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_GetGamepadSensorData(
        IntPtr pad, int sensor, [Out] float[] data, int count);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_SetGamepadLED(IntPtr pad, byte red, byte green, byte blue);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_GetGamepadButton(IntPtr pad, Button button);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    private static extern short SDL_GetGamepadAxis(IntPtr pad, int axis);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_RumbleGamepad(
        IntPtr pad, ushort lowFrequency, ushort highFrequency, uint duration);
}
