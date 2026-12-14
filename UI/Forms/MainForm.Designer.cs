#nullable enable
using System.ComponentModel;
using System.Drawing;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Forms;

partial class MainForm
{
    private IContainer? components;
    private BufferedPanel pnlBanner = null!;
    private PictureBox picLogo = null!;
    private Label lblAcademy = null!;
    private Label lblSystemTitle = null!;
    private Panel pnlBannerRight = null!;
    private Label lblRightApp = null!;
    private Label lblRightUnit = null!;
    private Label lblRightDate = null!;
    private MenuStrip menuStrip = null!;
    private ToolStripMenuItem mnuHeThong = null!;
    private ToolStripMenuItem mnuSwitchAccount = null!;
    private ToolStripMenuItem mnuChangePassword = null!;
    private ToolStripMenuItem mnuLogout = null!;
    private ToolStripMenuItem mnuSqlConfig = null!;
    private ToolStripMenuItem mnuSyncSql = null!;
    private ToolStripMenuItem mnuResetData = null!;
    private ToolStripMenuItem mnuExit = null!;
    private ToolStripMenuItem mnuTroGiup = null!;
    private ToolStripMenuItem mnuGuide = null!;
    private ToolStripMenuItem mnuAbout = null!;
    private ToolStripMenuItem mnuQuickSchedule = null!;
    private ToolStripMenuItem mnuQuickLog = null!;
    private ToolStripMenuItem mnuQuickPass = null!;
    private ToolStripMenuItem mnuQuickSwitch = null!;
    private SplitContainer splitMain = null!;
    private SidebarNavControl treeNav = null!;
    private BufferedPanel pnlPageHost = null!;
    private StatusStrip statusStrip = null!;
    private ToolStripStatusLabel lblStatusLeft = null!;
    private ToolStripStatusLabel lblStatusSql = null!;
    private ToolStripStatusLabel lblStatusRight = null!;

    protected override void Dispose(bool disposing)
    {
        if (disposing && components != null) components.Dispose();
        base.Dispose(disposing);
    }

    private void InitializeComponent()
    {
        components = new Container();
        pnlBanner = new BufferedPanel();
        picLogo = new PictureBox();
        lblAcademy = new Label();
        lblSystemTitle = new Label();
        pnlBannerRight = new Panel();
        lblRightApp = new Label();
        lblRightUnit = new Label();
        lblRightDate = new Label();
        menuStrip = new MenuStrip();
        mnuHeThong = new ToolStripMenuItem();
        mnuSwitchAccount = new ToolStripMenuItem();
        mnuChangePassword = new ToolStripMenuItem();
        mnuLogout = new ToolStripMenuItem();
        mnuSqlConfig = new ToolStripMenuItem();
        mnuSyncSql = new ToolStripMenuItem();
        mnuResetData = new ToolStripMenuItem();
        mnuExit = new ToolStripMenuItem();
        mnuTroGiup = new ToolStripMenuItem();
        mnuGuide = new ToolStripMenuItem();
        mnuAbout = new ToolStripMenuItem();
        mnuQuickSchedule = new ToolStripMenuItem();
        mnuQuickLog = new ToolStripMenuItem();
        mnuQuickPass = new ToolStripMenuItem();
        mnuQuickSwitch = new ToolStripMenuItem();
        splitMain = new SplitContainer();
        treeNav = new SidebarNavControl();
        pnlPageHost = new BufferedPanel();
        statusStrip = new StatusStrip();
        lblStatusLeft = new ToolStripStatusLabel();
        lblStatusSql = new ToolStripStatusLabel();
        lblStatusRight = new ToolStripStatusLabel();

        pnlBanner.SuspendLayout();
        ((ISupportInitialize)picLogo).BeginInit();
        pnlBannerRight.SuspendLayout();
        menuStrip.SuspendLayout();
        ((ISupportInitialize)splitMain).BeginInit();
        splitMain.Panel1.SuspendLayout();
        splitMain.Panel2.SuspendLayout();
        splitMain.SuspendLayout();
        statusStrip.SuspendLayout();
        SuspendLayout();

        pnlBanner.Dock = DockStyle.Top;
        pnlBanner.Height = 64;
        pnlBanner.Paint += OnBannerPaint;
        pnlBanner.Resize += (_, _) => PositionBannerRight();

        picLogo.Location = new Point(14, 8);
        picLogo.Size = new Size(48, 48);
        picLogo.SizeMode = PictureBoxSizeMode.Zoom;
        picLogo.BackColor = Color.Transparent;

        lblAcademy.Location = new Point(72, 10);
        lblAcademy.Size = new Size(440, 21);
        lblAcademy.BackColor = Color.Transparent;
        lblAcademy.Font = AppTheme.FontBannerSub;
        lblAcademy.ForeColor = AppTheme.HeaderGreen;
        lblAcademy.Text = "HỌC VIỆN KỸ THUẬT QUÂN SỰ";

        lblSystemTitle.Location = new Point(72, 31);
        lblSystemTitle.Size = new Size(520, 24);
        lblSystemTitle.BackColor = Color.Transparent;
        lblSystemTitle.Font = AppTheme.FontBannerMain;
        lblSystemTitle.ForeColor = AppTheme.HeaderRed;
        lblSystemTitle.Text = "QUẢN LÝ CÔNG TÁC - TIỂU ĐOÀN 1";

        pnlBannerRight.Size = new Size(340, 54);
        pnlBannerRight.Location = new Point(980, 5);
        pnlBannerRight.BackColor = Color.Transparent;

        lblRightApp.Dock = DockStyle.Top;
        lblRightApp.Height = 19;
        lblRightApp.Font = AppTheme.FontBold;
        lblRightApp.ForeColor = AppTheme.HeaderNavy;
        lblRightApp.Text = "HỆ THỐNG CHỈ HUY - QUẢN LÝ CÔNG TÁC";
        lblRightApp.TextAlign = ContentAlignment.MiddleCenter;

        lblRightUnit.Dock = DockStyle.Top;
        lblRightUnit.Height = 18;
        lblRightUnit.Font = AppTheme.CreateFont(9F, FontStyle.Bold | FontStyle.Italic);
        lblRightUnit.ForeColor = AppTheme.HeaderRed;
        lblRightUnit.Text = "Tiểu đoàn 1";
        lblRightUnit.TextAlign = ContentAlignment.MiddleCenter;

        lblRightDate.Dock = DockStyle.Top;
        lblRightDate.Height = 16;
        lblRightDate.Font = AppTheme.FontSmall;
        lblRightDate.ForeColor = AppTheme.HeaderGray;
        lblRightDate.Text = "Ngày 10/12/2026";
        lblRightDate.TextAlign = ContentAlignment.MiddleCenter;

        pnlBannerRight.Controls.Add(lblRightDate);
        pnlBannerRight.Controls.Add(lblRightUnit);
        pnlBannerRight.Controls.Add(lblRightApp);

        pnlBanner.Controls.Add(picLogo);
        pnlBanner.Controls.Add(lblAcademy);
        pnlBanner.Controls.Add(lblSystemTitle);
        pnlBanner.Controls.Add(pnlBannerRight);

        menuStrip.Dock = DockStyle.Top;
        menuStrip.AutoSize = false;
        menuStrip.Height = 30;
        menuStrip.GripStyle = ToolStripGripStyle.Hidden;
        menuStrip.Padding = new Padding(6, 0, 10, 0);
        menuStrip.Font = AppTheme.FontBold;

        mnuHeThong.Text = "Hệ thống";
        mnuSwitchAccount.Text = "Chuyển tài khoản..."; mnuSwitchAccount.Click += (_, _) => ShowLoginModal(exitIfCancelled: false);
        mnuChangePassword.Text = "Đổi mật khẩu"; mnuChangePassword.Click += (_, _) => OpenChangePassword();
        mnuLogout.Text = "Đăng xuất"; mnuLogout.Click += (_, _) => ShowLoginModal(exitIfCancelled: true);
        mnuSqlConfig.Text = "Cấu hình SQL Server..."; mnuSqlConfig.Click += (_, _) => OpenSqlConfig();
        mnuSyncSql.Text = "Đồng bộ dữ liệu SQL"; mnuSyncSql.ShortcutKeys = Keys.F5; mnuSyncSql.Click += OnSyncSqlClick;
        mnuResetData.Text = "Khôi phục dữ liệu ban đầu"; mnuResetData.Click += OnResetDataClick;
        mnuExit.Text = "Thoát"; mnuExit.Click += (_, _) => Close();
        mnuHeThong.DropDownItems.AddRange([
            mnuSwitchAccount,
            mnuChangePassword,
            new ToolStripSeparator(),
            mnuSqlConfig,
            mnuSyncSql,
            new ToolStripSeparator(),
            mnuLogout,
            new ToolStripSeparator(),
            mnuResetData,
            new ToolStripSeparator(),
            mnuExit
        ]);

        mnuTroGiup.Text = "Trợ giúp";
        mnuGuide.Text = "Hướng dẫn nghiệp vụ"; mnuGuide.Click += (_, _) => { using var d = new Dialogs.HuongDanDialog(); d.ShowDialog(this); };
        mnuAbout.Text = "Giới thiệu"; mnuAbout.Click += (_, _) => { using var d = new Dialogs.GioiThieuDialog(); d.ShowDialog(this); };
        mnuTroGiup.DropDownItems.AddRange([
            mnuGuide,
            new ToolStripSeparator(),
            mnuAbout
        ]);

        mnuQuickSwitch.Alignment = ToolStripItemAlignment.Right;
        mnuQuickSwitch.Text = "Chuyển tài khoản";
        mnuQuickSwitch.Click += (_, _) => ShowLoginModal(exitIfCancelled: false);

        mnuQuickPass.Alignment = ToolStripItemAlignment.Right;
        mnuQuickPass.Text = "Đổi mật khẩu";
        mnuQuickPass.Click += (_, _) => OpenChangePassword();

        mnuQuickLog.Alignment = ToolStripItemAlignment.Right;
        mnuQuickLog.Text = "Nhật ký thao tác";
        mnuQuickLog.Click += (_, _) => NavigateToPage("nhat_ky");

        mnuQuickSchedule.Alignment = ToolStripItemAlignment.Right;
        mnuQuickSchedule.Text = "Lịch định kỳ";
        mnuQuickSchedule.Click += (_, _) => NavigateToPage("lich_dinh_ky");

        var sepLeft1 = new ToolStripSeparator();
        var sepRight1 = new ToolStripSeparator { Alignment = ToolStripItemAlignment.Right };
        var sepRight2 = new ToolStripSeparator { Alignment = ToolStripItemAlignment.Right };
        var sepRight3 = new ToolStripSeparator { Alignment = ToolStripItemAlignment.Right };

        menuStrip.Items.AddRange([
            mnuHeThong,
            sepLeft1,
            mnuTroGiup,
            mnuQuickSwitch,
            sepRight1,
            mnuQuickPass,
            sepRight2,
            mnuQuickLog,
            sepRight3,
            mnuQuickSchedule
        ]);

        splitMain.Dock = DockStyle.Fill;
        splitMain.Orientation = Orientation.Vertical;
        splitMain.BackColor = AppTheme.SidebarBorder;
        splitMain.SplitterWidth = 1;
        splitMain.FixedPanel = FixedPanel.Panel1;
        splitMain.Panel1MinSize = 236;
        splitMain.SplitterDistance = 264;

        splitMain.Panel1.BackColor = AppTheme.SidebarBg;
        splitMain.Panel1.Padding = new Padding(0);
        treeNav.Dock = DockStyle.Fill;
        treeNav.PageSelected += ShowPage;
        splitMain.Panel1.Controls.Add(treeNav);

        splitMain.Panel2.BackColor = Color.White;
        pnlPageHost.Dock = DockStyle.Fill;
        pnlPageHost.BackColor = Color.White;
        splitMain.Panel2.Controls.Add(pnlPageHost);

        statusStrip.Dock = DockStyle.Bottom;
        statusStrip.SizingGrip = false;
        statusStrip.Height = 24;
        statusStrip.Padding = new Padding(8, 0, 12, 0);

        lblStatusLeft.ForeColor = Color.White;
        lblStatusLeft.Font = AppTheme.FontBold;
        lblStatusLeft.Text = "© Học viện Kỹ thuật quân sự  |  Tiểu đoàn 1";

        lblStatusSql.ForeColor = Color.FromArgb(224, 242, 254);
        lblStatusSql.Font = AppTheme.FontBold;
        lblStatusSql.Margin = new Padding(14, 0, 0, 0);
        lblStatusSql.Text = "|  Chế độ cục bộ";
        lblStatusSql.Click += (_, _) => OpenSqlConfig();

        lblStatusRight.Spring = true;
        lblStatusRight.ForeColor = Color.White;
        lblStatusRight.Font = AppTheme.FontBold;
        lblStatusRight.TextAlign = ContentAlignment.MiddleRight;
        lblStatusRight.Text = "Tài khoản: --";

        statusStrip.Items.AddRange([lblStatusLeft, lblStatusSql, lblStatusRight]);

        ClientSize = new Size(1380, 840);
        MinimumSize = new Size(1180, 680);
        Controls.Add(splitMain);
        Controls.Add(statusStrip);
        Controls.Add(menuStrip);
        Controls.Add(pnlBanner);
        MainMenuStrip = menuStrip;
        Name = "MainForm";
        StartPosition = FormStartPosition.CenterScreen;
        Text = "QUẢN LÝ CÔNG TÁC - TIỂU ĐOÀN 1, HỌC VIỆN KỸ THUẬT QUÂN SỰ";

        pnlBanner.ResumeLayout(false);
        ((ISupportInitialize)picLogo).EndInit();
        pnlBannerRight.ResumeLayout(false);
        menuStrip.ResumeLayout(false);
        menuStrip.PerformLayout();
        splitMain.Panel1.ResumeLayout(false);
        splitMain.Panel2.ResumeLayout(false);
        ((ISupportInitialize)splitMain).EndInit();
        splitMain.ResumeLayout(false);
        statusStrip.ResumeLayout(false);
        statusStrip.PerformLayout();
        ResumeLayout(false);
        PerformLayout();
    }
}
