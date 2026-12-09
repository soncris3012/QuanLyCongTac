using System.Collections.Concurrent;
using System.Drawing;
using System.Reflection;

namespace QuanLyCongTac.Resources;

public static class AppAssets
{
    private static readonly Assembly CurrentAssembly = typeof(AppAssets).Assembly;
    private static readonly ConcurrentDictionary<string, Image?> ImageCache = new();
    private static readonly ConcurrentDictionary<string, Bitmap?> SizedCache = new();

    public static Image? LoadLogo(int size = 48)
    {
        string key = $"logo:{size}";
        return SizedCache.GetOrAdd(key, _ =>
        {
            using var raw = LoadManifestImage("QuanLyCongTac.Resources.logo.png", "logo.png");
            if (raw == null) return CreateFallbackLogo(size);
            return ResizeHighQuality(raw, size, size);
        });
    }

    public static Image? LoadIcon(string name, int size = 16)
    {
        if (string.IsNullOrWhiteSpace(name)) return null;
        string key = $"icon:{name}:{size}";
        return SizedCache.GetOrAdd(key, _ =>
        {
            var raw = ImageCache.GetOrAdd(name, n =>
                LoadManifestImage($"QuanLyCongTac.Resources.icons.{n}.png", Path.Combine("icons", $"{n}.png")));
            if (raw == null) return null;
            return ResizeHighQuality(raw, size, size);
        });
    }

    public static ImageList CreateTreeImageList(int size = 16)
    {
        var list = new ImageList
        {
            ColorDepth = ColorDepth.Depth32Bit,
            ImageSize = new Size(size, size)
        };

        string[] iconNames =
        [
            "folder_plan", "page_plan", "task_doc", "template", "calendar",
            "dept_task", "person_task", "clock_busy", "dossier",
            "report_group", "report_person", "check_green", "star_eval",
            "org_tree", "users", "catalog", "shield_key", "log", "backup"
        ];

        foreach (var iconName in iconNames)
        {
            var img = LoadIcon(iconName, size);
            if (img != null)
                list.Images.Add(iconName, img);
        }

        return list;
    }

    private static Image? LoadManifestImage(string resourceName, string relativeDiskPath)
    {
        try
        {
            using Stream? stream = CurrentAssembly.GetManifestResourceStream(resourceName);
            if (stream != null)
            {
                using var loaded = Image.FromStream(stream);
                return new Bitmap(loaded);
            }
        }
        catch
        {
            // Fall through to disk lookup if needed.
        }

        try
        {
            var diskPath = Path.Combine(AppContext.BaseDirectory, "Resources", relativeDiskPath);
            if (File.Exists(diskPath))
            {
                using var loaded = Image.FromFile(diskPath);
                return new Bitmap(loaded);
            }
        }
        catch
        {
            // Ignore asset read errors.
        }

        return null;
    }

    private static Bitmap ResizeHighQuality(Image source, int width, int height)
    {
        var bmp = new Bitmap(width, height, System.Drawing.Imaging.PixelFormat.Format32bppArgb);
        using var g = Graphics.FromImage(bmp);
        g.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.HighQualityBicubic;
        g.SmoothingMode = System.Drawing.Drawing2D.SmoothingMode.AntiAlias;
        g.PixelOffsetMode = System.Drawing.Drawing2D.PixelOffsetMode.HighQuality;
        g.CompositingQuality = System.Drawing.Drawing2D.CompositingQuality.HighQuality;
        g.Clear(Color.Transparent);
        g.DrawImage(source, 0, 0, width, height);
        return bmp;
    }

    private static Bitmap CreateFallbackLogo(int size)
    {
        var bmp = new Bitmap(size, size, System.Drawing.Imaging.PixelFormat.Format32bppArgb);
        using var g = Graphics.FromImage(bmp);
        g.SmoothingMode = System.Drawing.Drawing2D.SmoothingMode.AntiAlias;
        g.Clear(Color.Transparent);
        using var bg = new SolidBrush(Color.FromArgb(22, 104, 38));
        using var ring = new Pen(Color.FromArgb(242, 198, 79), 2.5f);
        g.FillEllipse(bg, 2, 2, size - 4, size - 4);
        g.DrawEllipse(ring, 2, 2, size - 4, size - 4);
        using var star = new SolidBrush(Color.FromArgb(229, 32, 32));
        g.FillEllipse(star, size / 2f - 6, size / 2f - 6, 12, 12);
        return bmp;
    }
}
