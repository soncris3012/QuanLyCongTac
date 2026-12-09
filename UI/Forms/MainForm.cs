using System.Drawing;
using System.Drawing.Drawing2D;
using QuanLyCongTac.Data;
using QuanLyCongTac.Resources;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using QuanLyCongTac.UI.Pages;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Forms;

public partial class MainForm : Form
{
    private readonly Dictionary<string, Control> _pageCache = new();
    private string _activePageKey = string.Empty;

    public MainForm()
    {
        InitializeComponent();

        picLogo.Image = AppAssets.LoadLogo(48);
        menuStrip.Renderer = new MilitaryMenuRenderer();
        statusStrip.Renderer = new MilitaryStatusRenderer();
        AssignMenuIcons();

        treeNav.ImageList = AppAssets.CreateTreeImageList(16);
        BuildSidebarTree();
        PositionBannerRight();

        MockRepository.Instance.DataChanged += OnRepositoryChanged;
        MockRepository.Instance.SessionChanged += UpdateSessionLabels;

        UpdateSessionLabels();
        NavigateToPage("ke_hoach");
    }

    protected override void OnFormClosed(FormClosedEventArgs e)
    {
        MockRepository.Instance.DataChanged -= OnRepositoryChanged;
        MockRepository.Instance.SessionChanged -= UpdateSessionLabels;
        base.OnFormClosed(e);
    }

    private void AssignMenuIcons()
    {
        mnuSwitchAccount.Image = AppAssets.LoadIcon("users", 15);
        mnuChangePassword.Image = AppAssets.LoadIcon("shield_key", 15);
        mnuLogout.Image = AppAssets.LoadIcon("go", 15);
        mnuResetData.Image = AppAssets.LoadIcon("backup", 15);
        mnuGuide.Image = AppAssets.LoadIcon("info", 15);
        mnuAbout.Image = AppAssets.LoadIcon("info", 15);
        mnuQuickSchedule.Image = AppAssets.LoadIcon("calendar", 15);
        mnuQuickLog.Image = AppAssets.LoadIcon("log", 15);
        mnuQuickPass.Image = AppAssets.LoadIcon("shield_key", 15);
        mnuQuickSwitch.Image = AppAssets.LoadIcon("users", 15);
    }

    private void PositionBannerRight()
    {
        int rightInset = Math.Max(18, (int)(pnlBanner.ClientSize.Width * 0.08));
        pnlBannerRight.Left = Math.Max(520, pnlBanner.ClientSize.Width - pnlBannerRight.Width - rightInset);
        pnlBannerRight.Top = (pnlBanner.Height - pnlBannerRight.Height) / 2;
    }

    private void OnBannerPaint(object? sender, PaintEventArgs e)
    {
        var rect = pnlBanner.ClientRectangle;
        if (rect.Width <= 0 || rect.Height <= 0) return;

        using (var brush = new LinearGradientBrush(rect, AppTheme.BannerTop, AppTheme.BannerBottom, LinearGradientMode.Vertical))
            e.Graphics.FillRectangle(brush, rect);
        using var borderPen = new Pen(AppTheme.BannerBorder);
        e.Graphics.DrawLine(borderPen, 0, rect.Bottom - 1, rect.Right, rect.Bottom - 1);
    }

    private void BuildSidebarTree()
    {
        treeNav.BeginUpdate();
        treeNav.Nodes.Clear();

        void AddGroup(string title, string iconKey, params (string Key, string Title, string Icon)[] children)
        {
            var group = new TreeNode(title)
            {
                ImageKey = iconKey,
                SelectedImageKey = iconKey
            };
            foreach (var (key, childTitle, childIcon) in children)
            {
                group.Nodes.Add(new TreeNode(childTitle)
                {
                    Tag = key,
                    ImageKey = childIcon,
                    SelectedImageKey = childIcon
                });
            }
            group.Expand();
            treeNav.Nodes.Add(group);
        }

        AddGroup("Kế hoạch", "folder_plan",
            ("ke_hoach", "Kế hoạch công tác", "page_plan"),
            ("cong_viec", "Công việc", "task_doc"),
            ("mau_cong_viec", "Mẫu công việc", "template"),
            ("lich_dinh_ky", "Lịch định kỳ", "calendar"));

        AddGroup("Phân công", "dept_task",
            ("phan_cong_dv", "Phân công đơn vị", "dept_task"),
            ("viec_nho", "Việc nhỏ & phân công cá nhân", "person_task"),
            ("lich_ban", "Lịch bận quân nhân", "clock_busy"));

        AddGroup("Hồ sơ duyệt", "dossier",
            ("ho_so_duyet", "Hồ sơ đề xuất & phê duyệt", "dossier"));

        AddGroup("Báo cáo", "report_group",
            ("bao_cao_tt", "Báo cáo tập thể", "report_group"),
            ("bao_cao_cn", "Báo cáo cá nhân", "report_person"));

        AddGroup("Đánh giá", "check_green",
            ("danh_gia_tt", "Đánh giá tập thể", "check_green"),
            ("danh_gia_cn", "Đánh giá cá nhân", "star_eval"));

        AddGroup("Tổ chức", "org_tree",
            ("don_vi", "Đơn vị", "org_tree"),
            ("quan_nhan", "Quân nhân & quá trình CT", "users"),
            ("danh_muc", "Danh mục hệ thống", "catalog"));

        AddGroup("Quản trị", "shield_key",
            ("tai_khoan", "Tài khoản & phân quyền", "shield_key"),
            ("nhat_ky", "Nhật ký thao tác", "log"),
            ("sao_luu", "Lịch sử sao lưu", "backup"));

        treeNav.EndUpdate();
    }

    private void OnTreeAfterSelect(object? sender, TreeViewEventArgs e)
    {
        if (e.Node?.Tag is string key && !string.IsNullOrEmpty(key))
            ShowPage(key);
    }

    public void NavigateToPage(string key)
    {
        foreach (TreeNode group in treeNav.Nodes)
        {
            foreach (TreeNode leaf in group.Nodes)
            {
                if (leaf.Tag as string == key)
                {
                    if (treeNav.SelectedNode != leaf)
                        treeNav.SelectedNode = leaf;
                    else
                        ShowPage(key);
                    return;
                }
            }
        }
    }

    private void ShowPage(string key)
    {
        if (_activePageKey == key && _pageCache.TryGetValue(key, out var existing))
        {
            if (existing is IAppPage appPage) appPage.RefreshData();
            return;
        }

        if (!_pageCache.TryGetValue(key, out var control))
        {
            control = CreatePage(key);
            control.Dock = DockStyle.Fill;
            _pageCache[key] = control;
            pnlPageHost.Controls.Add(control);
        }

        _activePageKey = key;
        pnlPageHost.SuspendLayout();
        foreach (var kv in _pageCache)
            kv.Value.Visible = kv.Key == key;
        control.BringToFront();
        if (control is IAppPage page)
            page.RefreshData();
        pnlPageHost.ResumeLayout();
    }

    private static Control CreatePage(string key) => key switch
    {
        "ke_hoach" => new KeHoachPage(),
        "cong_viec" => new CongViecPage(),
        "mau_cong_viec" => new MauCongViecPage(),
        "lich_dinh_ky" => new LichDinhKyPage(),
        "phan_cong_dv" => new PhanCongDonViPage(),
        "viec_nho" => new ViecNhoCaNhanPage(),
        "lich_ban" => new LichBanPage(),
        "ho_so_duyet" => new HoSoDuyetPage(),
        "bao_cao_tt" => new BaoCaoTapThePage(),
        "bao_cao_cn" => new BaoCaoCaNhanPage(),
        "danh_gia_tt" => new DanhGiaTapThePage(),
        "danh_gia_cn" => new DanhGiaCaNhanPage(),
        "don_vi" => new DonViPage(),
        "quan_nhan" => new QuanNhanPage(),
        "danh_muc" => new DanhMucPage(),
        "tai_khoan" => new TaiKhoanPage(),
        "nhat_ky" => new NhatKyPage(),
        "sao_luu" => new SaoLuuPage(),
        _ => new KeHoachPage()
    };

    private void OnRepositoryChanged()
    {
        if (!string.IsNullOrEmpty(_activePageKey) && _pageCache.TryGetValue(_activePageKey, out var ctrl) && ctrl is IAppPage p)
            p.RefreshData();
    }

    private void UpdateSessionLabels()
    {
        var repo = MockRepository.Instance;
        var dv = repo.FindDonVi(repo.CurrentDonViId);
        string unitName = dv?.TenDonVi ?? "Tiểu đoàn 1";
        lblRightUnit.Text = unitName;
        lblRightDate.Text = $"Ngày {repo.SystemDate:dd/MM/yyyy}";
        lblStatusRight.Text = $"Tài khoản: {repo.CurrentDisplayName()}";
    }

    private void ShowLoginModal(bool exitIfCancelled)
    {
        using var dlg = new LoginDialog();
        if (dlg.ShowDialog(this) == DialogResult.OK)
        {
            UpdateSessionLabels();
            OnRepositoryChanged();
        }
        else if (exitIfCancelled)
        {
            Close();
        }
    }

    private void OpenChangePassword()
    {
        using var dlg = new DoiMatKhauDialog();
        dlg.ShowDialog(this);
    }

    private void OnResetDataClick(object? sender, EventArgs e)
    {
        if (MessageBox.Show(this,
                "Khôi phục toàn bộ dữ liệu mẫu ban đầu của hệ thống?",
                "Xác nhận khôi phục",
                MessageBoxButtons.YesNo,
                MessageBoxIcon.Question) != DialogResult.Yes)
            return;

        MockRepository.Instance.ResetData();
        DialogUiHelper.Info(this, "Đã khôi phục toàn bộ dữ liệu ban đầu.");
    }
}
