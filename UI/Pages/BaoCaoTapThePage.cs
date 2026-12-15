using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class BaoCaoTapThePage : UserControl, IAppPage
{
    private Button? _btnQuickAttend;

    public BaoCaoTapThePage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã BC", 80, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Công việc", 200),
            new GridCol("Đơn vị", 150),
            new GridCol("Lần", 55, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Thời điểm thực tế", 120, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Kết quả", 125, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Nội dung", 240, true));

        DataGridViewHelper.StyleReadOnlySubGrid(gridHistory,
            new GridCol("Lần", 55, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Thời điểm thực tế", 120, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Kết quả", 120, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Lý do", 160),
            new GridCol("Nội dung", 220, true),
            new GridCol("Người nhập", 140),
            new GridCol("Nhập lúc", 118, false, DataGridViewContentAlignment.MiddleCenter));

        DataGridViewHelper.StyleReadOnlySubGrid(gridAttendance,
            new GridCol("Số hiệu", 95),
            new GridCol("Cấp bậc", 100),
            new GridCol("Họ và tên", 190, true),
            new GridCol("Trạng thái", 110, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Lý do (nếu vắng/miễn)", 220));

        DataGridViewHelper.StyleReadOnlySubGrid(gridRemarks,
            new GridCol("Số hiệu", 95),
            new GridCol("Họ và tên", 160),
            new GridCol("Loại nhận xét", 140, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Nội dung", 240, true),
            new GridCol("Người nhận xét", 140),
            new GridCol("Thời điểm", 115, false, DataGridViewContentAlignment.MiddleCenter));

        cmbCongViec.SelectedIndexChanged += OnFilterChanged;
        cmbDonVi.SelectedIndexChanged += OnFilterChanged;

        RefreshData();
    }

    private void ConfigureToolbarButtons()
    {
        void Setup(Button b, string icon)
        {
            b.Height = 26;
            b.AutoSize = true;
            b.AutoSizeMode = AutoSizeMode.GrowAndShrink;
            b.MinimumSize = Size.Empty;
            b.Padding = new Padding(6, 0, 8, 0);
            b.Margin = new Padding(4, 0, 0, 0);
            ActionButtonFactory.StyleToolbarButton(b, icon);
        }
        Setup(btnReport, "report_group");
        Setup(btnAttendance, "users");
        if (btnAttendance.Parent is FlowLayoutPanel flp)
        {
            _btnQuickAttend = new Button { Text = "Điểm danh nhanh" };
            Setup(_btnQuickAttend, "check_green");
            _btnQuickAttend.Click += OnQuickAttendClick;
            flp.Controls.Add(_btnQuickAttend);
            flp.Controls.SetChildIndex(_btnQuickAttend, flp.Controls.GetChildIndex(btnAttendance) + 1);
        }
        Setup(btnRemark, "edit");
        btnSearch.Height = 25;
        btnSearch.AutoSize = true;
        btnSearch.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        btnSearch.MinimumSize = Size.Empty;
        btnSearch.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnSearch, "search");
    }

    public void RefreshData()
    {
        int prevCv = ComboBoxHelper.GetValue(cmbCongViec, 0);
        int prevDv = ComboBoxHelper.GetValue(cmbDonVi, 0);
        RepoComboHelper.FillCongViec(cmbCongViec, includeAll: true, allLabel: "-- Tất cả công việc --", selectedId: prevCv);
        RepoComboHelper.FillDonVi(cmbDonVi, includeAll: true, allLabel: "-- Tất cả đơn vị --", selectedId: prevDv);
        RefreshGrid();
    }

    private void OnFilterChanged(object? sender, EventArgs e)
    {
        pagination.ResetToFirstPage();
        RefreshGrid();
    }

    private void RefreshGrid()
    {
        var repo = MockRepository.Instance;
        int cvFilter = ComboBoxHelper.GetValue(cmbCongViec, 0);
        int dvFilter = ComboBoxHelper.GetValue(cmbDonVi, 0);

        var latestByPair = new List<BaoCaoTapThe>();
        var grouped = repo.BaoCaoTapThes
            .Where(b =>
            {
                var cv = repo.FindCongViec(b.MaCongViec);
                if (!repo.IsDonViVisible(b.MaDonVi) && !(cv != null && repo.IsDonViVisible(cv.MaDonViQuanLy))) return false;
                return (cvFilter == 0 || b.MaCongViec == cvFilter) && (dvFilter == 0 || b.MaDonVi == dvFilter);
            })
            .GroupBy(b => (b.MaCongViec, b.MaDonVi));
        foreach (var grp in grouped)
        {
            var latest = grp.OrderByDescending(x => x.LanBaoCao).FirstOrDefault();
            if (latest != null) latestByPair.Add(latest);
        }

        var pageRows = pagination.Slice(latestByPair);
        grid.Rows.Clear();
        foreach (var bc in pageRows)
        {
            var cv = repo.FindCongViec(bc.MaCongViec);
            var dv = repo.FindDonVi(bc.MaDonVi);
            int rIdx = DataGridViewHelper.AddRowWithTag(grid, bc.MaBaoCao,
                false,
                $"BC-{bc.MaBaoCao:D4}",
                cv != null ? $"{cv.SoCongViec} — {cv.TenCongViec}" : string.Empty,
                dv?.TenDonVi ?? string.Empty,
                $"Lần {bc.LanBaoCao}",
                bc.ThucTeLuc.ToString("dd/MM/yyyy HH:mm"),
                DomainFormatters.FormatKetQuaBaoCao(bc.KetQua),
                bc.NoiDung);

            grid.Rows[rIdx].Cells[6].Style.ForeColor = bc.KetQua switch
            {
                "HOAN_THANH" => Color.FromArgb(21, 128, 61),
                "KHONG_HOAN_THANH" => Color.FromArgb(185, 28, 28),
                _ => Color.FromArgb(29, 78, 216)
            };
        }
        OnRowSelected();
    }

    private void OnRowSelected()
    {
        long bcId = DataGridViewHelper.GetSelectedTag<long>(grid);
        var repo = MockRepository.Instance;
        var selected = repo.FindBaoCaoTapThe(bcId);

        gridHistory.Rows.Clear();
        gridAttendance.Rows.Clear();
        gridRemarks.Rows.Clear();

        if (selected != null)
        {
            foreach (var h in repo.BaoCaoCuaCongViec(selected.MaCongViec, selected.MaDonVi).OrderByDescending(x => x.LanBaoCao))
            {
                string nguoiNhap = repo.TenNguoiDungTaiKhoan(h.MaNguoiNhap);
                DataGridViewHelper.AddRowWithTag(gridHistory, h.MaBaoCao,
                    h.LanBaoCao.ToString(),
                    h.ThucTeLuc.ToString("dd/MM/yyyy HH:mm"),
                    DomainFormatters.FormatKetQuaBaoCao(h.KetQua),
                    h.LyDo,
                    h.NoiDung,
                    nguoiNhap,
                    h.NhapLuc.ToString("dd/MM/yyyy HH:mm"));
            }

            foreach (var tg in repo.ThamGiaThucTes.Where(t => t.MaBaoCao == selected.MaBaoCao))
            {
                var qn = repo.FindQuanNhan(tg.MaQuanNhan);
                var cb = qn != null ? repo.FindCapBac(qn.MaCapBac) : null;
                int rIdx = DataGridViewHelper.AddRowWithTag(gridAttendance, tg.MaQuanNhan,
                    qn?.SoHieu ?? string.Empty,
                    cb?.TenCapBac ?? string.Empty,
                    qn?.HoTen ?? string.Empty,
                    DomainFormatters.FormatTrangThaiThamGia(tg.TrangThai),
                    tg.LyDo);
                gridAttendance.Rows[rIdx].Cells[3].Style.ForeColor = tg.TrangThai switch
                {
                    "COMAT" => Color.FromArgb(21, 128, 61),
                    "VANG" => Color.FromArgb(185, 28, 28),
                    _ => Color.FromArgb(180, 83, 9)
                };
            }

            foreach (var nx in repo.NhanXetCaNhans.Where(n => n.MaBaoCao == selected.MaBaoCao))
            {
                var qn = repo.FindQuanNhan(nx.MaQuanNhan);
                string author = repo.TenNguoiDungTaiKhoan(nx.MaNguoiNhanXet);
                DataGridViewHelper.AddRowWithTag(gridRemarks, nx.MaNhanXet,
                    qn?.SoHieu ?? string.Empty,
                    qn?.HoTen ?? string.Empty,
                    DomainFormatters.FormatLoaiNhanXet(nx.Loai),
                    nx.NoiDung,
                    author,
                    nx.NhanXetLuc.ToString("dd/MM/yyyy HH:mm"));
            }
        }

        btnAttendance.Enabled = selected != null;
        if (_btnQuickAttend != null) _btnQuickAttend.Enabled = selected != null;
        btnRemark.Enabled = selected != null;
    }

    private void OnQuickAttendClick(object? sender, EventArgs e)
    {
        long bcId = DataGridViewHelper.GetSelectedTag<long>(grid);
        if (bcId <= 0) return;
        var res = MockRepository.Instance.DiemDanhNhanhTheoDonVi(bcId);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        bottomTabs.SelectedIndex = 1;
        RefreshGrid();
        MessageBox.Show(this, res.Message, "Điểm danh nhanh", MessageBoxButtons.OK, MessageBoxIcon.Information);
    }

    private void OnReportClick(object? sender, EventArgs e)
    {
        long bcId = DataGridViewHelper.GetSelectedTag<long>(grid);
        var bc = MockRepository.Instance.FindBaoCaoTapThe(bcId);
        int cvFilter = ComboBoxHelper.GetValue(cmbCongViec, 0);
        int dvFilter = ComboBoxHelper.GetValue(cmbDonVi, 0);
        using var dlg = new BaoCaoTapTheDialog(bc?.MaCongViec ?? (cvFilter > 0 ? cvFilter : null),
            bc?.MaDonVi ?? (dvFilter > 0 ? dvFilter : null));
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnAttendanceClick(object? sender, EventArgs e)
    {
        long bcId = DataGridViewHelper.GetSelectedTag<long>(grid);
        if (bcId <= 0) return;
        using var dlg = new ThamGiaThucTeDialog(bcId);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnRemarkClick(object? sender, EventArgs e)
    {
        long bcId = DataGridViewHelper.GetSelectedTag<long>(grid);
        if (bcId <= 0) return;
        using var dlg = new NhanXetCaNhanDialog(bcId);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }
}
