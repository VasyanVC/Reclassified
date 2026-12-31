using System.Diagnostics;
using System.Runtime.InteropServices;

internal sealed partial class Shell
{
    // A GDI source is a desktop rectangle. Its DISPLAYn number can change after
    // hotplug. Store the target interface path and only send current GDI names to SDL.
    internal sealed record MonitorChoice(string id, string name, int width, int height, uint? hz)
    {
        internal required string Gdi { get; init; }
        internal required Rectangle Bounds { get; init; }
    }

    internal sealed record MonitorList(MonitorChoice[] display, string defaultDisplay, string defaultDisplayId)
    {
        internal MonitorChoice? Find(string id) =>
            display.FirstOrDefault(m => string.Equals(m.id, id, StringComparison.OrdinalIgnoreCase));

        internal void Apply(ProcessStartInfo start, string selected)
        {
            var automatic = Find(defaultDisplayId);
            var chosen = Find(selected);
            if (automatic != null) start.Environment["RECOMP_DISPLAY_AUTO"] = automatic.Gdi;
            if (chosen != null) start.Environment["RECOMP_DISPLAY_OUTPUT"] = chosen.Gdi;
            if ((chosen ?? automatic) is not { } target) return;
            var b = target.Bounds;
            start.Environment["RECOMP_DISPLAY_POINT"] =
                FormattableString.Invariant($"{b.Left + b.Width / 2},{b.Top + b.Height / 2}");
        }
    }

    private static MonitorList DisplayInventory()
    {
        var targets = ActiveTargets();
        var choices = new List<MonitorChoice>();
        var screens = Screen.AllScreens;
        foreach (var screen in screens)
        {
            var gdi = screen.DeviceName;
            targets.TryGetValue(gdi, out var target);
            var (path, name) = target;
            if (string.IsNullOrWhiteSpace(path) || string.IsNullOrWhiteSpace(name))
            {
                var legacy = new MonitorDevice { Size = Marshal.SizeOf<MonitorDevice>() };
                if (EnumDisplayDevicesW(gdi, 0, ref legacy, 1)) // EDD_GET_DEVICE_INTERFACE_NAME
                {
                    if (string.IsNullOrWhiteSpace(path)) path = legacy.DeviceId;
                    if (string.IsNullOrWhiteSpace(name)) name = legacy.Description;
                }
            }
            // Some remote or virtual screens supply only a desktop source.
            if (string.IsNullOrWhiteSpace(path)) path = gdi;
            if (string.IsNullOrWhiteSpace(name)) name = gdi;
            var bounds = screen.Bounds;
            var mode = new DisplayMode { Size = (ushort)Marshal.SizeOf<DisplayMode>() };
            var known = EnumDisplaySettingsW(gdi, -1, ref mode) && mode.Frequency > 1;
            choices.Add(new(path, name, bounds.Width, bounds.Height, known ? mode.Frequency : null)
                { Gdi = gdi, Bounds = bounds });
        }
        var automatic = choices.Find(x => x.Gdi == screens.FirstOrDefault(s => s.Primary)?.DeviceName) ??
            choices.FirstOrDefault();
        return new(choices.ToArray(), automatic?.name ?? "", automatic?.id ?? "");
    }

    private static Dictionary<string, (string Path, string Name)> ActiveTargets()
    {
        const uint active = 2; // QDC_ONLY_ACTIVE_PATHS
        var targets = new Dictionary<string, (string Path, string Name)>(StringComparer.OrdinalIgnoreCase);
        for (int attempt = 0; attempt < 3; ++attempt)
        {
            if (GetDisplayConfigBufferSizes(active, out uint count, out uint modes) != 0 || count == 0) break;
            var paths = new ConfigPath[count];
            int status = QueryDisplayConfig(active, ref count, paths, ref modes, new ConfigMode[modes], IntPtr.Zero);
            if (status == 122) continue; // ERROR_INSUFFICIENT_BUFFER during a topology change
            if (status != 0) break;
            for (int i = 0; i < count; ++i)
            {
                var source = new SourceName { Header = new(1, Marshal.SizeOf<SourceName>(), paths[i].Source) };
                var target = new TargetName { Header = new(2, Marshal.SizeOf<TargetName>(), paths[i].Target) };
                if (DisplayConfigGetDeviceInfo(ref source) != 0 || DisplayConfigGetDeviceInfo(ref target) != 0) continue;
                // Mirrored targets share a single selectable desktop. Keep the
                // representative deterministic across driver enumeration order changes.
                if (!targets.TryGetValue(source.Gdi, out var prior) || string.IsNullOrEmpty(prior.Path) ||
                    (!string.IsNullOrEmpty(target.Path) && string.CompareOrdinal(target.Path, prior.Path) < 0))
                    targets[source.Gdi] = (target.Path, target.Name);
            }
            break;
        }
        return targets;
    }

    // Win32 DISPLAYCONFIG_PATH_INFO and MODE_INFO. Only the LUID/id prefixes
    // of source and target are read. LUID has DWORD alignment on x64.
    [StructLayout(LayoutKind.Sequential)]
    private struct ConfigAddress { public uint Low, High, Id; }
    [StructLayout(LayoutKind.Explicit, Size = 72)]
    private struct ConfigPath
    {
        [FieldOffset(0)] public ConfigAddress Source;
        [FieldOffset(20)] public ConfigAddress Target;
    }
    [StructLayout(LayoutKind.Explicit, Size = 64)]
    private struct ConfigMode { }
    [StructLayout(LayoutKind.Sequential)]
    private struct ConfigHeader(int type, int size, ConfigAddress address)
    {
        public int Type = type, Size = size;
        public ConfigAddress Address = address;
    }
    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
    private struct SourceName
    {
        public ConfigHeader Header;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 32)] public string Gdi;
    }
    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
    private struct TargetName
    {
        public ConfigHeader Header;
        public uint Flags, Technology, Edid, Connector;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 64)] public string Name;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 128)] public string Path;
    }
    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
    private struct MonitorDevice
    {
        public int Size;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 32)] public string Name;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 128)] public string Description;
        public uint Flags;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 128)] public string DeviceId;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 128)] public string Key;
    }
    [DllImport("user32.dll")] private static extern int GetDisplayConfigBufferSizes(uint flags, out uint paths, out uint modes);
    [DllImport("user32.dll")] private static extern int QueryDisplayConfig(uint flags, ref uint count,
        [Out] ConfigPath[] paths, ref uint modeCount, [Out] ConfigMode[] modes, IntPtr topology);
    [DllImport("user32.dll")] private static extern int DisplayConfigGetDeviceInfo(ref SourceName source);
    [DllImport("user32.dll")] private static extern int DisplayConfigGetDeviceInfo(ref TargetName target);
    [DllImport("user32.dll", ExactSpelling = true, CharSet = CharSet.Unicode)]
    private static extern bool EnumDisplayDevicesW(string name, uint index, ref MonitorDevice device, uint flags);
}
