using System.Diagnostics;

internal sealed partial class Shell
{
    private enum Motion { Open, Close }
    private readonly System.Windows.Forms.Timer windowTimer = new();
    private Motion motion;
    private bool windowRevealed, reduceWindowMotion;
    private bool fadeClosing => motion == Motion.Close;
    private long fadeStart;
    private double fadeFrom;
    private int durationMs;

    private void ConfigureWindowMotion()
    {
        Opacity = 0;
        // First-paint watchdog and all transitions share this one-shot timer.
        windowTimer.Interval = 1800;
        windowTimer.Tick += (_, _) =>
        {
            if (!windowRevealed) { StartMotion(Motion.Open); return; }
            var t = Math.Min(1, Stopwatch.GetElapsedTime(fadeStart).TotalMilliseconds / durationMs);
            if (t >= 1) { FinishWindowFade(); return; }
            bool leaving = fadeClosing;
            var progress = leaving ? t * t : 1 - (1 - t) * (1 - t) * (1 - t);
            Opacity = fadeFrom + ((leaving ? 0 : 1) - fadeFrom) * progress;
        };
        Shown += (_, _) => windowTimer.Start();
        Disposed += (_, _) => windowTimer.Dispose();
    }

    private void WindowReady(bool reduced)
    {
        reduceWindowMotion = reduced;
        if (!windowRevealed) StartMotion(Motion.Open);
        else if (reduced && windowTimer.Enabled) FinishWindowFade();
    }

    private void StartMotion(Motion next)
    {
        windowTimer.Stop();
        windowRevealed = true;
        motion = next;
        fadeFrom = Opacity;
        if (reduceWindowMotion || WindowState == FormWindowState.Minimized || !Visible ||
            (fadeClosing && fadeFrom <= 0))
        {
            FinishWindowFade();
            return;
        }
        durationMs = fadeClosing ? 170 : 245;
        fadeStart = Stopwatch.GetTimestamp();
        windowTimer.Interval = 15;
        windowTimer.Start();
        Respond(new { windowMotion = next.ToString(), durationMs });
    }

    private void FinishWindowFade()
    {
        windowTimer.Stop();
        if (!fadeClosing) { Opacity = 1; return; }
        Opacity = 0;
        closingFromPage = true;
        Close();
    }
}
