using System.Drawing;
using System.Drawing.Text;

namespace QuanLyCongTac.UI.Theme;

public static class AppTheme
{
    public static readonly Color BannerTop = Color.FromArgb(255, 255, 255);
    public static readonly Color BannerBottom = Color.FromArgb(241, 243, 246);
    public static readonly Color BannerBorder = Color.FromArgb(208, 213, 221);

    public static readonly Color HeaderGreen = Color.FromArgb(22, 104, 38);
    public static readonly Color HeaderRed = Color.FromArgb(200, 16, 24);
    public static readonly Color HeaderNavy = Color.FromArgb(30, 78, 121);
    public static readonly Color HeaderGray = Color.FromArgb(75, 85, 99);

    public static readonly Color MenuTop = Color.FromArgb(59, 120, 206);
    public static readonly Color MenuBottom = Color.FromArgb(34, 88, 166);
    public static readonly Color MenuBorder = Color.FromArgb(22, 62, 120);
    public static readonly Color MenuHover = Color.FromArgb(76, 138, 224);

    public static readonly Color SidebarBg = Color.FromArgb(244, 246, 249);
    public static readonly Color SidebarBorder = Color.FromArgb(198, 208, 220);
    public static readonly Color SidebarActiveBg = Color.FromArgb(221, 234, 250);
    public static readonly Color SidebarActiveBorder = Color.FromArgb(184, 210, 242);
    public static readonly Color SidebarHoverBg = Color.FromArgb(234, 242, 252);
    public static readonly Color SidebarParentText = Color.FromArgb(20, 38, 64);

    public static readonly Color GridBorder = Color.FromArgb(197, 205, 214);
    public static readonly Color GridLine = Color.FromArgb(221, 227, 234);
    public static readonly Color GridHeaderTop = Color.FromArgb(158, 192, 62);
    public static readonly Color GridHeaderBottom = Color.FromArgb(126, 158, 34);
    public static readonly Color GridHeaderSep = Color.FromArgb(181, 212, 87);
    public static readonly Color GridHeaderBottomLine = Color.FromArgb(101, 130, 24);
    public static readonly Color GridAltRow = Color.FromArgb(243, 247, 234);
    public static readonly Color GridSelectedRow = Color.FromArgb(220, 235, 250);

    public static readonly Color StatusTop = Color.FromArgb(202, 28, 35);
    public static readonly Color StatusBottom = Color.FromArgb(158, 18, 23);

    public static readonly Color LoginTop = Color.FromArgb(50, 57, 32);
    public static readonly Color LoginBottom = Color.FromArgb(74, 85, 49);
    public static readonly Color LoginGoldBorder = Color.FromArgb(141, 168, 46);
    public static readonly Color LoginGoldTitle = Color.FromArgb(243, 198, 79);
    public static readonly Color LoginUserBg = Color.FromArgb(255, 255, 216);

    public static readonly Color TextPrimary = Color.FromArgb(31, 41, 55);
    public static readonly Color TextMuted = Color.FromArgb(75, 85, 99);
    public static readonly Color ButtonBg = Color.FromArgb(248, 250, 253);
    public static readonly Color ButtonHoverBg = Color.FromArgb(230, 240, 252);
    public static readonly Color ButtonBorder = Color.FromArgb(192, 204, 218);

    public static readonly string UiFontName = ResolveUiFontName();

    public static Font CreateFont(float size, FontStyle style = FontStyle.Regular) =>
        new(UiFontName, size, style, GraphicsUnit.Point);

    public static readonly Font FontDefault = CreateFont(9F, FontStyle.Regular);
    public static readonly Font FontBold = CreateFont(9F, FontStyle.Bold);
    public static readonly Font FontSmall = CreateFont(8.5F, FontStyle.Regular);
    public static readonly Font FontPageTitle = CreateFont(12F, FontStyle.Bold);
    public static readonly Font FontBannerSub = CreateFont(11F, FontStyle.Bold);
    public static readonly Font FontBannerMain = CreateFont(12.5F, FontStyle.Bold);

    private static string ResolveUiFontName()
    {
        try
        {
            using var installed = new InstalledFontCollection();
            var names = new HashSet<string>(
                installed.Families.Select(f => f.Name),
                StringComparer.OrdinalIgnoreCase);

            foreach (var candidate in new[] { "Segoe UI", "Tahoma", "Arial", "Verdana" })
            {
                if (names.Contains(candidate))
                    return candidate;
            }
        }
        catch
        {
            // Fallback cleanly if font enumeration fails.
        }
        return SystemFonts.DefaultFont.FontFamily.Name;
    }
}
