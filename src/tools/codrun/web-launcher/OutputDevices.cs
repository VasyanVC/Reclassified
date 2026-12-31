using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Security.Cryptography.X509Certificates;
using System.Text.Json;

internal static partial class OutputDevices
{
    private sealed record Choice(string id, string name, int? formFactor = null);

    // Auto follows the SDL default endpoint, including during hot-plug.
    internal static object List(bool audioOnly = false, Shell.MonitorList? monitors = null)
    {
        var (audio, current) = AudioEndpoints();
        if (audioOnly) return new { audio, defaultAudio = current?.name ?? "", defaultFormFactor = current?.formFactor };
        var graphics = GraphicsAdapters();
        if (SoftwareDriver() is not null) graphics.Add(new("cpu", "SwiftShader"));
        return new { audio, defaultAudio = current?.name ?? "", defaultFormFactor = current?.formFactor, graphics,
            display = monitors?.display, defaultDisplay = monitors?.defaultDisplay, defaultDisplayId = monitors?.defaultDisplayId };
    }

    // AudioEndpoints already excludes namesakes, including case-only variations.
    internal static string? PlaybackId(string name) =>
        name.Length == 0 ? "" : AudioEndpoints().devices.FirstOrDefault(d => d.name == name)?.id;

    internal static void Apply(ProcessStartInfo start, string audio, string graphics)
    {
        // An inherited explicit name would pin a logical SDL stream even in Auto.
        start.Environment.Remove("RECOMP_AUDIO_OUTPUT");
        // Resolve IDs again after hotplug. Never accept device names or paths from the page.
        if (!string.IsNullOrEmpty(audio) &&
            AudioEndpoints().devices.FirstOrDefault(d => d.id == audio) is { } output)
            start.Environment["RECOMP_AUDIO_OUTPUT"] = output.name;

        if (graphics == "cpu" && SoftwareDriver() is { } manifest)
        {
            start.Environment["VK_DRIVER_FILES"] = manifest;
            start.Environment["VK_ICD_FILENAMES"] = manifest;
            start.Environment["RECOMP_CODBOD_SOFTWARE"] = "1";
        }
        else if (graphics is "integrated" or "discrete" && GraphicsAdapters().Any(g => g.id == graphics))
            start.Environment["RECOMP_GPU_LOW_POWER"] = graphics == "integrated" ? "1" : "0";
    }

    // SDL 3.4 on Windows uses eConsole and PKEY_Device_FriendlyName.
    private static (Choice[] devices, Choice? defaultDevice) AudioEndpoints()
    {
        var devices = new List<Choice>();
        Choice? defaultDevice = null;
        IDeviceEnumerator? enumerator = null;
        IDeviceCollection? collection = null;
        try
        {
            enumerator = (IDeviceEnumerator)new DeviceEnumerator();
            if (enumerator.GetDefaultAudioEndpoint(0, 0, out var current) >= 0)
                defaultDevice = ReadEndpoint(current);
            enumerator.EnumAudioEndpoints(0, 1, out collection); // eRender, DEVICE_STATE_ACTIVE
            collection.GetCount(out uint count);
            for (uint i = 0; i < count; ++i)
            {
                if (collection.Item(i, out var endpoint) >= 0 && ReadEndpoint(endpoint) is { } item)
                    devices.Add(item);
            }
        }
        catch (COMException) { return ([], defaultDevice); }
        finally
        {
            if (collection != null) Marshal.ReleaseComObject(collection);
            if (enumerator != null) Marshal.ReleaseComObject(enumerator);
        }
        // The game can only open by name. Do not silently route to a namesake.
        var unique = devices.GroupBy(d => d.name, StringComparer.OrdinalIgnoreCase)
            .Where(g => g.Count() == 1).Select(g => g.First()).ToArray();
        return (unique, defaultDevice);
    }

    private static Choice? ReadEndpoint(IDevice endpoint)
    {
        IPropertyStore? props = null;
        try
        {
            endpoint.GetId(out string id);
            endpoint.OpenPropertyStore(0, out props);
            var key = new AudioPropertyKey { fmtid = new("a45c254e-df1c-4efd-8020-67d146a850e0"), pid = 14 };
            props.GetValue(ref key, out var value);
            try
            {
                var name = value.type == 31 ? Marshal.PtrToStringUni(value.text) : null; // VT_LPWSTR
                return string.IsNullOrWhiteSpace(name) ? null : new(id, name, ReadFormFactor(props));
            }
            finally { PropVariantClear(ref value); }
        }
        catch (COMException) { return null; }
        finally
        {
            if (props != null) Marshal.ReleaseComObject(props);
            Marshal.ReleaseComObject(endpoint);
        }
    }

    // PKEY_AudioEndpoint_FormFactor is optional. A missing hint must never hide an output.
    private static int? ReadFormFactor(IPropertyStore props)
    {
        var key = new AudioPropertyKey { fmtid = new("1da5d803-d492-4edd-8c23-e0c0ffee7f0e"), pid = 0 };
        try
        {
            props.GetValue(ref key, out var value);
            try { return value.type == 19 ? value.number : null; } // VT_UI4
            finally { PropVariantClear(ref value); }
        }
        catch (COMException) { return null; }
    }

    internal static IDisposable? WatchAudio(Action changed)
    {
        try { return new Subscription(changed); }
        catch (COMException) { return null; } // Browser devicechange remains available.
    }

    private sealed class Subscription : IDisposable
    {
        private readonly IDeviceEnumerator devices = (IDeviceEnumerator)new DeviceEnumerator();
        private readonly PlaybackNotifications sink;
        public Subscription(Action changed)
        {
            sink = new PlaybackNotifications(changed);
            try { devices.RegisterEndpointNotificationCallback(sink); }
            catch { Marshal.ReleaseComObject(devices); throw; }
        }
        public void Dispose()
        {
            try { devices.UnregisterEndpointNotificationCallback(sink); }
            catch (COMException) { }
            finally { Marshal.ReleaseComObject(devices); }
        }
    }

    [ComImport, Guid("bcde0395-e52f-467c-8e3d-c4579291692e")]
    private class DeviceEnumerator { }

    [ComImport, Guid("a95664d2-9614-4f35-a746-de8db63617e6"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    private interface IDeviceEnumerator
    {
        void EnumAudioEndpoints(int flow, uint mask, out IDeviceCollection collection);
        [PreserveSig] int GetDefaultAudioEndpoint(int flow, int role, out IDevice device);
        void GetDevice(IntPtr id, out IDevice endpoint);
        void RegisterEndpointNotificationCallback(IPlaybackNotifications sink);
        void UnregisterEndpointNotificationCallback(IPlaybackNotifications sink);
    }

    [ComImport, Guid("0bd7a1be-7a1a-44db-8397-cc5392387b5e"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    private interface IDeviceCollection
    {
        void GetCount(out uint count);
        [PreserveSig] int Item(uint index, out IDevice device);
    }

    [ComImport, Guid("d666063f-1587-4e43-81f1-b948e807363f"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    private interface IDevice
    {
        void Activate(ref Guid iid, uint context, IntPtr activationParams,
            [MarshalAs(UnmanagedType.Interface)] out ISessionManager manager);
        void OpenPropertyStore(uint mode, out IPropertyStore props);
        void GetId([MarshalAs(UnmanagedType.LPWStr)] out string id);
    }

    [ComImport, Guid("886d8eeb-8cf2-4446-8d02-cdba1dbdcf99"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    private interface IPropertyStore
    {
        void GetCount();
        void GetAt();
        void GetValue(ref AudioPropertyKey key, out PropVariant value);
    }

    [StructLayout(LayoutKind.Explicit, Size = 24)]
    private struct PropVariant
    {
        [FieldOffset(0)] public ushort type;
        [FieldOffset(8)] public IntPtr text;
        [FieldOffset(8)] public int number;
    }
    [DllImport("ole32.dll")] private static extern int PropVariantClear(ref PropVariant value);

    // Match SDL_GPU's Vulkan device categories. It ranks within each category itself.
    private static List<Choice> GraphicsAdapters(List<string>? ids = null)
    {
        List<Choice> adapters = [];
        var create = new VkInstanceCreateInfo { sType = 1 };
        try
        {
            if (vkCreateInstance(ref create, 0, out var instance) != 0) return adapters;
            try
            {
                uint count = 0;
                if (vkEnumeratePhysicalDevices(instance, ref count, null) != 0 || count == 0) return adapters;
                var devices = new IntPtr[count];
                if (vkEnumeratePhysicalDevices(instance, ref count, devices) != 0) return adapters;
                var properties = Marshal.AllocHGlobal(4096);
                try
                {
                    for (int i = 0; i < count; ++i)
                    {
                        vkGetPhysicalDeviceProperties(devices[i], properties);
                        if (ids != null)
                        {
                            var identity = new byte[20];
                            Marshal.Copy(properties, identity, 0, identity.Length);
                            ids.Add(Convert.ToHexString(identity));
                        }
                        // VkPhysicalDeviceProperties starts with four uint32s, type, then UTF-8 deviceName.
                        string? id = Marshal.ReadInt32(properties, 16) switch
                        {
                            1 => "integrated",
                            2 => "discrete",
                            _ => null
                        };
                        if (id != null && Marshal.PtrToStringUTF8(properties + 20) is { Length: > 0 } name)
                            adapters.Add(new(id, name));
                    }
                }
                finally { Marshal.FreeHGlobal(properties); }
            }
            finally { vkDestroyInstance(instance, 0); }
        }
        catch (Exception e) when (e is DllNotFoundException or EntryPointNotFoundException or BadImageFormatException) { }
        return adapters.GroupBy(a => a.id)
            .Select(g => new Choice(g.Key, string.Join(" / ", g.Select(a => a.name).Distinct())))
            .ToList();
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct VkInstanceCreateInfo
    {
        public uint sType;
        public IntPtr next;
        public uint flags;
        public IntPtr application;
        public uint layerCount;
        public IntPtr layers;
        public uint extensionCount;
        public IntPtr extensions;
    }

    [DefaultDllImportSearchPaths(DllImportSearchPath.System32), DllImport("vulkan-1.dll")]
    private static extern int vkCreateInstance(ref VkInstanceCreateInfo info, IntPtr allocator, out IntPtr instance);
    [DefaultDllImportSearchPaths(DllImportSearchPath.System32), DllImport("vulkan-1.dll")]
    private static extern int vkEnumeratePhysicalDevices(IntPtr instance, ref uint count, [Out] IntPtr[]? devices);
    [DefaultDllImportSearchPaths(DllImportSearchPath.System32), DllImport("vulkan-1.dll")]
    private static extern void vkGetPhysicalDeviceProperties(IntPtr device, IntPtr properties);
    [DefaultDllImportSearchPaths(DllImportSearchPath.System32), DllImport("vulkan-1.dll")]
    private static extern void vkDestroyInstance(IntPtr instance, IntPtr allocator);

    // Same allowed installations and publishers as tools/codrun/launch-cpu.ps1.
    // The portable runtime ships a signed driver with its pinned WebView2 distribution.
    // Only an explicit software-rendering choice uses this path.
    private static readonly Lazy<string?> PackagedDriver = new(() =>
    {
        try
        {
            var folder = Path.GetFullPath(Path.Combine(AppContext.BaseDirectory, "..", "WebView2"));
            var manifest = Path.Combine(folder, "vk_swiftshader_icd.json");
            var library = Path.Combine(folder, "vk_swiftshader.dll");
            if (!File.Exists(manifest) || !File.Exists(library)) return null;
            foreach (var name in new[] { folder, manifest, library })
                if ((File.GetAttributes(name) & FileAttributes.ReparsePoint) != 0) return null;
            static string Digest(string path)
            {
                using var stream = File.OpenRead(path);
                return Convert.ToHexString(SHA256.HashData(stream)).ToLowerInvariant();
            }
            if (Digest(manifest) != "32d83ff113fef532a9f97e0d2831f8656628ab1c99e9060f0332b1532839afd9" ||
                Digest(library) != "a346f0649a194fa6dbcb37ea6b586411d7a2b72552e53a057797997d24dda67d")
                return null;
            return IsTrusted(library, "Microsoft Corporation") ? manifest : null;
        }
        catch (Exception ex) when (ex is IOException or UnauthorizedAccessException or CryptographicException)
        {
            return null;
        }
    });

    // A prepared marker copied to a PC with different hardware should not unlock Play.
    // Capture once per launch, outside the UI polling loop. Exclude device serial numbers.
    private static readonly Lazy<string> DriverSet = new(() =>
    {
        List<string> ids = [];
        GraphicsAdapters(ids);
        ids.Sort(StringComparer.Ordinal);
        return Convert.ToHexString(SHA256.HashData(System.Text.Encoding.UTF8.GetBytes(string.Join("|",ids))));
    });
    internal static string DriverStamp() => DriverSet.Value;

    internal static void UseSystemDrivers()
    {
        foreach (var key in new[] { "VK_ICD_FILENAMES", "VK_DRIVER_FILES", "VK_ADD_DRIVER_FILES",
            "VK_LOADER_DRIVERS_SELECT", "VK_LOADER_DRIVERS_DISABLE" })
            Environment.SetEnvironmentVariable(key, null, EnvironmentVariableTarget.Process);
    }

    private static string? SoftwareDriver()
    {
        if (PackagedDriver.Value is { } local) return local;
        foreach (var (folder, subdirectory, publisher) in new[]
        {
            (Environment.SpecialFolder.ProgramFiles, @"Google\Chrome\Application", "Google LLC"),
            (Environment.SpecialFolder.ProgramFilesX86, @"Microsoft\EdgeWebView\Application", "Microsoft Corporation")
        })
        {
            var root = Environment.GetFolderPath(folder);
            if (string.IsNullOrEmpty(root)) continue;
            try
            {
                var app = new DirectoryInfo(Path.Combine(root, subdirectory));
                if (!app.Exists) continue;
                foreach (var dir in app.EnumerateDirectories()
                    .Where(d => Version.TryParse(d.Name, out var v) && v.Revision >= 0)
                    .OrderByDescending(d => Version.Parse(d.Name)))
                {
                    if ((dir.Attributes & FileAttributes.ReparsePoint) != 0) continue;
                    var manifest = Path.Combine(dir.FullName, "vk_swiftshader_icd.json");
                    var library = Path.Combine(dir.FullName, "vk_swiftshader.dll");
                    if (!File.Exists(manifest) || !File.Exists(library)) continue;
                    try
                    {
                        using var json = JsonDocument.Parse(File.ReadAllBytes(manifest));
                        if (json.RootElement.GetProperty("ICD").GetProperty("library_path").GetString() != @".\vk_swiftshader.dll")
                            continue;
                        if (IsTrusted(library, publisher)) return manifest;
                    }
                    catch (Exception ex) when (ex is IOException or UnauthorizedAccessException or JsonException or
                        KeyNotFoundException or InvalidOperationException or CryptographicException) { }
                }
            }
            catch (Exception ex) when (ex is IOException or UnauthorizedAccessException) { }
        }
        return null;
    }

    private static bool IsTrusted(string path, string publisher)
    {
        var policy = new Guid("00aac56b-cd44-11d0-8cc2-00c04fc295ee"); // WINTRUST_ACTION_GENERIC_VERIFY_V2
        var file = new TrustFile { size = Marshal.SizeOf<TrustFile>(), path = Marshal.StringToCoTaskMemUni(path) };
        try
        {
            var trust = new TrustData
            {
                size = Marshal.SizeOf<TrustData>(), ui = 2, choice = 1, flags = 0x1000, // file, no UI, cache only
                file = Marshal.AllocHGlobal(file.size)
            };
            try
            {
                Marshal.StructureToPtr(file, trust.file, false);
                if (WinVerifyTrust(-1, ref policy, ref trust) != 0) return false;
                using var cert = X509Certificate.CreateFromSignedFile(path);
                using var signer = new X509Certificate2(cert);
                return signer.GetNameInfo(X509NameType.SimpleName, false) == publisher;
            }
            finally { Marshal.FreeHGlobal(trust.file); }
        }
        finally { Marshal.FreeCoTaskMem(file.path); }
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct TrustFile
    {
        public int size;
        public IntPtr path, handle, knownSubject;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct TrustData
    {
        public int size;
        public IntPtr policy, client;
        public uint ui, revocation, choice;
        public IntPtr file;
        public uint action;
        public IntPtr state, url;
        public uint flags, context;
        public IntPtr signatureSettings;
    }

    [DllImport("wintrust.dll", ExactSpelling = true)]
    private static extern int WinVerifyTrust(IntPtr hwnd, ref Guid action, ref TrustData data);
}


// IMMNotificationClient vtable. Device pointers are borrowed only during callbacks.
[ComVisible(true), Guid("7991EEC9-7E89-4D85-8390-6C703CEC60C0"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
public interface IPlaybackNotifications
{
    void OnDeviceStateChanged(IntPtr id, uint state);
    void OnDeviceAdded(IntPtr id);
    void OnDeviceRemoved(IntPtr id);
    void OnDefaultDeviceChanged(int flow, int role, IntPtr id);
    void OnPropertyValueChanged(IntPtr id, AudioPropertyKey key);
}

[StructLayout(LayoutKind.Sequential)]
public struct AudioPropertyKey { public Guid fmtid; public uint pid; }

[ComVisible(true), ClassInterface(ClassInterfaceType.None)]
public sealed class PlaybackNotifications(Action changed) : IPlaybackNotifications
{
    public void OnDeviceStateChanged(IntPtr id, uint state) => changed();
    public void OnDeviceAdded(IntPtr id) => changed();
    public void OnDeviceRemoved(IntPtr id) => changed();
    public void OnDefaultDeviceChanged(int flow, int role, IntPtr id)
    {
        if (flow == 0 && role == 0) changed(); // eRender, eConsole, including null on disconnect
    }
    public void OnPropertyValueChanged(IntPtr id, AudioPropertyKey key)
    {
        if (key.pid == 14 || key.pid == 0) changed(); // Friendly name or form factor
    }
}
