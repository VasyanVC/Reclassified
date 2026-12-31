using System.Runtime.InteropServices;

internal sealed partial class Shell
{
    private static readonly Color ChromeBackground = Color.FromArgb(25, 26, 29);
    private Button? maximizeButton;
    private (Size Size, int Radius)? appliedContour;
    private bool chromeMaximized;
    private bool interactiveResize;
    private const int ResizeBorder = 9;
    private const int ResizeCorner = 24;

    [DllImport("user32.dll")] private static extern bool ReleaseCapture();
    [DllImport("user32.dll")] private static extern IntPtr SendMessage(IntPtr handle, int message, IntPtr wParam, IntPtr lParam);

    private int Scaled(int pixels) => (pixels * DeviceDpi + 48) / 96;

    // Keep the custom title bar but let Explorer minimize the active window.
    protected override CreateParams CreateParams
    {
        get
        {
            const int WS_THICKFRAME = 0x00040000, WS_CAPTION = 0x00C00000, WS_SYSMENU = 0x00080000, WS_MINIMIZEBOX = 0x00020000;
            var parameters = base.CreateParams;
            parameters.Style |= WS_THICKFRAME | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
            return parameters;
        }
    }

    private void ConfigureChrome()
    {
        FormBorderStyle = FormBorderStyle.None;
        BackColor = ChromeBackground;
        var bar = new Panel { Dock = DockStyle.Top, Height = 32, BackColor = ChromeBackground };
        var version = typeof(Shell).Assembly.GetName().Version!.ToString(3);
        using var logoStream = typeof(Shell).Assembly.GetManifestResourceStream("Reclassified.TitlebarLogo")!;
        using var source = Image.FromStream(logoStream);
        var logo = new Bitmap(source);
        using var fontStream = typeof(Shell).Assembly.GetManifestResourceStream("Reclassified.Onest")!;
        var bytes = new byte[checked((int)fontStream.Length)];
        fontStream.ReadExactly(bytes);
        var pinned = GCHandle.Alloc(bytes, GCHandleType.Pinned);
        var fonts = new System.Drawing.Text.PrivateFontCollection();
        fonts.AddMemoryFont(pinned.AddrOfPinnedObject(), bytes.Length);
        var onest = fonts.Families.Single();
        bar.Disposed += (_, _) =>
        {
            logo.Dispose();
            onest.Dispose();
            fonts.Dispose();
            pinned.Free();
        };
        bar.Paint += (_, e) =>
        {
            int width = Scaled(146);
            int height = (int)Math.Round(width * logo.Height / (double)logo.Width);
            var logoBounds = new Rectangle(Scaled(10), (bar.Height - height) / 2, width, height);
            e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.HighQualityBicubic;
            e.Graphics.DrawImage(logo, logoBounds);
            var bounds = new Rectangle(logoBounds.Right + Scaled(12), 0, Scaled(115), bar.Height);
            using var font = new Font(onest, Scaled(12), FontStyle.Regular, GraphicsUnit.Pixel);
            using var brush = new SolidBrush(Color.FromArgb(193, 194, 198));
            using var format = new StringFormat { LineAlignment = StringAlignment.Center, FormatFlags = StringFormatFlags.NoWrap };
            e.Graphics.TextRenderingHint = System.Drawing.Text.TextRenderingHint.AntiAliasGridFit;
            e.Graphics.DrawString("Version " + version, font, brush, bounds, format);
        };
        bar.MouseDown += (_, e) =>
        {
            if (e.Button != MouseButtons.Left) return;
            if (e.Clicks == 2) { ToggleMaximize(); return; }
            ReleaseCapture();
            SendMessage(Handle, 0xA1, (IntPtr)2, IntPtr.Zero);
        };

        Button AddButton(string label, Color hover, Action action)
        {
            var button = new Button
            {
                Dock = DockStyle.Right, Width = 46, AccessibleName = label,
                FlatStyle = FlatStyle.Flat, ForeColor = Color.Gainsboro, BackColor = ChromeBackground
            };
            button.FlatAppearance.BorderSize = 0;
            button.FlatAppearance.MouseOverBackColor = hover;
            button.Paint += (_, e) =>
            {
                int x = button.ClientSize.Width / 2;
                int y = button.ClientSize.Height / 2;
                int radius = Scaled(5);
                bool closeHighlighted = label == "Close" &&
                    button.ClientRectangle.Contains(button.PointToClient(Cursor.Position));
                using var pen = new Pen(closeHighlighted ? Color.Black : button.ForeColor,
                    label == "Close" ? Scaled(2) : 1);
                if (label == "Minimize")
                    e.Graphics.DrawLine(pen, x - radius, y, x + radius, y);
                else if (label == "Close")
                {
                    e.Graphics.DrawLine(pen, x - radius, y - radius, x + radius, y + radius);
                    e.Graphics.DrawLine(pen, x + radius, y - radius, x - radius, y + radius);
                }
                else if (WindowState == FormWindowState.Maximized)
                {
                    int offset = Scaled(2);
                    e.Graphics.DrawRectangle(pen, x - radius, y - radius + offset, 2 * radius - offset, 2 * radius - offset);
                    e.Graphics.DrawLine(pen, x - radius + offset, y - radius, x + radius, y - radius);
                    e.Graphics.DrawLine(pen, x + radius, y - radius, x + radius, y + radius - offset);
                }
                else
                    e.Graphics.DrawRectangle(pen, x - radius, y - radius, 2 * radius, 2 * radius);
            };
            button.Click += (_, _) => action();
            bar.Controls.Add(button);
            return button;
        }

        AddButton("Minimize", Color.FromArgb(59, 57, 55), () => WindowState = FormWindowState.Minimized);
        maximizeButton = AddButton("Maximize", Color.FromArgb(59, 57, 55), ToggleMaximize);
        var closeButton = AddButton("Close", Color.FromArgb(255, 123, 33), Close);
        closeButton.FlatAppearance.MouseDownBackColor = Color.FromArgb(224, 94, 0);
        closeButton.MouseEnter += (_, _) => closeButton.Invalidate();
        closeButton.MouseLeave += (_, _) => closeButton.Invalidate();
        Controls.Add(bar);
        web.BringToFront();
        Resize += (_, _) => UpdateChrome();

        UpdateChrome();
    }

    private void ToggleMaximize()
    {
        WindowState = WindowState == FormWindowState.Maximized ? FormWindowState.Normal : FormWindowState.Maximized;
    }

    private void UpdateContentScale()
    {
        if (web.CoreWebView2 is null || interactiveResize || WindowState == FormWindowState.Minimized) return;
        var scale = ClientSize.Width >= Scaled(1150) && ClientSize.Height >= Scaled(650) ? 1.25 :
                    ClientSize.Width >= Scaled(760) && ClientSize.Height >= Scaled(580) ? 1.12 : 1.0;
        if (web.ZoomFactor != scale) web.ZoomFactor = scale;
    }

    private void UpdateChrome()
    {
        bool maximized = WindowState == FormWindowState.Maximized;
        var padding = new Padding(maximized ? 0 : Scaled(ResizeBorder));
        if (Padding != padding) Padding = padding;
        if (!interactiveResize && WindowState != FormWindowState.Minimized)
        {
            int radius = maximized ? 0 : Scaled(14);
            var contour = (Size, radius);
            if (appliedContour != contour)
            {
                appliedContour = contour;
                ApplyCorners(this, radius);
            }
        }
        if (chromeMaximized != maximized)
        {
            chromeMaximized = maximized;
            Respond(new { windowMaximized = maximized });
        }
        UpdateContentScale();
        if (maximizeButton is null) return;
        maximizeButton.Invalidate();
        maximizeButton.AccessibleName = maximized ? "Restore" : "Maximize";
    }

    private void SuspendContourForInteractiveResize()
    {
        if (interactiveResize) return;
        interactiveResize = true;
        ApplyCorners(this, 0);
        appliedContour = null;
    }

    private void FinishInteractiveResize()
    {
        if (!interactiveResize) return;
        interactiveResize = false;
        UpdateChrome();
    }

    private static void ApplyCorners(Control control, int radius)
    {
        var previous = control.Region;
        int diameter = radius * 2;
        if (diameter <= 0 || control.Width <= diameter || control.Height <= diameter)
        {
            control.Region = null;
        }
        else
        {
            int right = control.Width - diameter;
            int bottom = control.Height - diameter;
            using var outline = new System.Drawing.Drawing2D.GraphicsPath();
            outline.AddArc(0, 0, diameter, diameter, 180, 90);
            outline.AddArc(right, 0, diameter, diameter, 270, 90);
            outline.AddArc(right, bottom, diameter, diameter, 0, 90);
            outline.AddArc(0, bottom, diameter, diameter, 90, 90);
            outline.CloseFigure();
            control.Region = new Region(outline);
        }
        previous?.Dispose();
    }

    private int ResizeHit(IntPtr point)
    {
        if (WindowState != FormWindowState.Normal) return 1;
        var coordinates = point.ToInt64();
        var client = PointToClient(new Point(unchecked((short)coordinates), unchecked((short)(coordinates >> 16))));
        int edge = Scaled(ResizeBorder);
        int corner = Scaled(ResizeCorner);
        bool left = client.X < edge, right = client.X >= ClientSize.Width - edge;
        if (client.Y < edge) return client.X < corner ? 13 : client.X >= ClientSize.Width - corner ? 14 : 12;
        if (client.Y >= ClientSize.Height - edge)
            return client.X < corner ? 16 : client.X >= ClientSize.Width - corner ? 17 : 15;
        if (left || right)
        {
            if (client.Y < corner) return left ? 13 : 14;
            if (client.Y >= ClientSize.Height - corner) return left ? 16 : 17;
        }
        return left ? 10 : right ? 11 : 1;
    }
}


