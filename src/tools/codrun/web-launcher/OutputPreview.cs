using System.Runtime.InteropServices;
using System.Text.Json;

internal sealed partial class Shell
{
    // All entry points and the completion timer run on the shell UI thread.
    private OutputPreview? outputPreview;

    private void PlayOutputSample(string json)
    {
        StopOutputSample();
        using var request = JsonDocument.Parse(json);
        var root = request.RootElement;
        int token = root.GetProperty("token").GetInt32();
        var preview = new OutputPreview();
        var generation = browserGeneration;
        try
        {
            preview.Start(root, _ =>
            {
                if (outputPreview != preview) return;
                StopOutputSample();
                // A failed drain or device timeout ends the same UI playback token.
                if (generation == browserGeneration)
                    Respond(new { outputEnded = token });
            });
            outputPreview = preview;
            RefreshMixerIcon();
        }
        catch
        {
            preview.Dispose();
            throw;
        }
    }

    private void StopOutputSample()
    {
        var preview = outputPreview;
        outputPreview = null;
        preview?.Dispose();
    }

    private void SetOutputLevels(string json)
    {
        if (outputPreview is null) return;
        using var levels = JsonDocument.Parse(json);
        outputPreview.SetLevels(levels.RootElement);
    }

    private sealed class OutputPreview : IDisposable
    {
        private const uint Audio = 0x10;
        private const string Library = "SDL3.dll";
        private readonly System.Windows.Forms.Timer timer = new() { Interval = 60 };
        private bool initialized;
        private uint device;
        private IntPtr[] streams = [];

        private static InvalidOperationException Unavailable() =>
            new("Не удалось воспроизвести образец на выбранном устройстве вывода.");

        private static uint FindDevice(string name)
        {
            var list = SDL_GetAudioPlaybackDevices(out int count);
            if (list == IntPtr.Zero) throw Unavailable();
            try
            {
                uint match = 0;
                for (int i = 0; i < count; i++)
                {
                    uint id = unchecked((uint)Marshal.ReadInt32(list, i * sizeof(uint)));
                    if (Marshal.PtrToStringUTF8(SDL_GetAudioDeviceName(id)) != name) continue;
                    if (match != 0) throw new InvalidOperationException("Несколько устройств вывода с одинаковым именем.");
                    match = id;
                }
                return match != 0 ? match : throw Unavailable();
            }
            finally { SDL_free(list); }
        }

        private static float Level(JsonElement value)
        {
            float gain = value.GetSingle();
            if (!(gain >= 0 && gain <= 1)) throw new ArgumentOutOfRangeException(nameof(value));
            return gain;
        }

        public void Start(JsonElement request, Action<bool> ended)
        {
            string? name = request.GetProperty("name").GetString();
            if (string.IsNullOrWhiteSpace(name)) throw Unavailable();
            var tracks = request.GetProperty("tracks");
            if (tracks.GetArrayLength() is < 1 or > 3) throw new ArgumentException("Invalid track count.");
            var clips = new string[tracks.GetArrayLength()];
            var gains = new float[clips.Length];
            for (int i = 0; i < clips.Length; i++)
            {
                string? clip = tracks[i].GetProperty("clip").GetString();
                if (clip is not ("effectsVolume" or "musicVolume" or "voice-ru" or "voice-en"))
                    throw new ArgumentException("Invalid sample.");
                clips[i] = Path.Combine(AppContext.BaseDirectory, "LauncherWeb", "on-demand", clip + ".wav");
                gains[i] = Level(tracks[i].GetProperty("level"));
            }

            // Do not initialize, suspend or quit the launcher's gamepad subsystem.
            initialized = SDL_InitSubSystem(Audio);
            if (!initialized) throw Unavailable();
            device = SDL_OpenAudioDevice(FindDevice(name), IntPtr.Zero);
            if (device == 0 || !SDL_GetAudioDeviceFormat(device, out var output, out int frames)) throw Unavailable();

            // The four PCM samples have different rates and channel counts. Queue
            // them before binding so the master preview starts all tracks together.
            streams = new IntPtr[clips.Length];
            for (int i = 0; i < clips.Length; i++)
            {
                if (!SDL_LoadWAV(clips[i], out var input, out var pcm, out uint bytes)) throw Unavailable();
                try
                {
                    var stream = streams[i] = SDL_CreateAudioStream(in input, in output);
                    if (stream == IntPtr.Zero || !SDL_SetAudioStreamGain(stream, gains[i]) ||
                        !SDL_PutAudioStreamData(stream, pcm, checked((int)bytes)) ||
                        !SDL_FlushAudioStream(stream)) throw Unavailable();
                }
                finally { SDL_free(pcm); }
            }
            if (!SDL_BindAudioStreams(device, streams, streams.Length)) throw Unavailable();

            long deadline = Environment.TickCount64 + 6000; // Longest packaged clip is four seconds.
            long drained = 0;
            timer.Tick += (_, _) =>
            {
                if (!initialized) return;
                long now = Environment.TickCount64;
                if (now >= deadline) { ended(false); return; }
                if (drained == 0)
                {
                    foreach (var stream in streams)
                    {
                        int available = SDL_GetAudioStreamAvailable(stream);
                        if (available < 0) { ended(false); return; }
                        if (available > 0) return;
                    }
                    // SDL has handed the final frames to the device. Let it play that buffer.
                    drained = now + Math.Max(1, frames * 1000L / output.Frequency);
                }
                if (now >= drained) ended(true);
            };
            timer.Start();
        }

        public void SetLevels(JsonElement levels)
        {
            if (!initialized || levels.GetArrayLength() != streams.Length) return;
            var gains = levels.EnumerateArray().Select(Level).ToArray();
            for (int i = 0; i < streams.Length; i++)
                if (!SDL_SetAudioStreamGain(streams[i], gains[i])) throw Unavailable();
        }

        public void Dispose()
        {
            timer.Dispose();
            if (!initialized) return;
            initialized = false;
            foreach (var stream in streams)
                if (stream != IntPtr.Zero) SDL_DestroyAudioStream(stream);
            if (device != 0) SDL_CloseAudioDevice(device);
            SDL_QuitSubSystem(Audio);
        }

        [StructLayout(LayoutKind.Sequential)]
        private struct Spec { public int Format, Channels, Frequency; }

        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] private static extern void SDL_free(IntPtr pointer);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_InitSubSystem(uint flags);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] private static extern void SDL_QuitSubSystem(uint flags);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] private static extern IntPtr SDL_GetAudioPlaybackDevices(out int count);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] private static extern IntPtr SDL_GetAudioDeviceName(uint id);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] private static extern uint SDL_OpenAudioDevice(uint id, IntPtr spec);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] private static extern void SDL_CloseAudioDevice(uint id);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_GetAudioDeviceFormat(uint id, out Spec spec, out int frames);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_LoadWAV([MarshalAs(UnmanagedType.LPUTF8Str)] string path, out Spec spec, out IntPtr data, out uint size);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] private static extern IntPtr SDL_CreateAudioStream(in Spec source, in Spec destination);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_PutAudioStreamData(IntPtr stream, IntPtr data, int length);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_SetAudioStreamGain(IntPtr stream, float gain);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_FlushAudioStream(IntPtr stream);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] [return: MarshalAs(UnmanagedType.I1)] private static extern bool SDL_BindAudioStreams(uint id, [In] IntPtr[] streams, int count);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] private static extern int SDL_GetAudioStreamAvailable(IntPtr stream);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)] private static extern void SDL_DestroyAudioStream(IntPtr stream);
    }
}

