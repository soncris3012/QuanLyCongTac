using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class HoSoDuyetPage : UserControl, IAppPage
{
    public HoSoDuyetPage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã HS", 88, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Loại hồ sơ", 105),
            new GridCol("Tên kế hoạch / công việc", 220, true),
            new GridCol("Người trình", 150),
            new GridCol("Đơn vị đang xử lý", 175),
            new GridCol("Ngày trình", 122, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Trạng thái", 136, false, DataGridViewContentAlignment.MiddleCenter));

        DataGridViewHelper.StyleReadOnlySubGrid(gridHistory,
            new GridCol("Bước", 56, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Thời điểm", 118, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Đơn vị xử lý", 140),
            new GridCol("Người xử lý", 140),
            new GridCol("Hành động", 110, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Đơn vị nhận", 140),
            new GridCol("Ý kiến", 200, true));

        cmbTrangThai.SelectedIndexChanged += OnFilterChanged;
        grid.CellDoubleClick += (_, e) => { if (e.RowIndex >= 0 && grid.Rows[e.RowIndex].Tag is long id) ChiTietNoiDungDialog.ShowHoSo(this, id); };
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
        Setup(btnReceive, "check_green");
        Setup(btnForward, "send");
        Setup(btnApprove, "check_green");
        Setup(btnReject, "delete");

        if (btnReceive.Parent is FlowLayoutPanel flp)
        {
            var btnView = new Button { Text = "Xem nội dung" };
            Setup(btnView, "page_plan");
            btnView.Click += (_, _) =>
            {
                long id = DataGridViewHelper.GetSelectedTag<long>(grid);
                if (id <= 0) { DialogUiHelper.Warn(this, "Vui lòng chọn một hồ sơ để xem nội dung."); return; }
                ChiTietNoiDungDialog.ShowHoSo(this, id);
            };
            flp.Controls.Add(btnView);
            flp.Controls.SetChildIndex(btnView, 0);
        }
        btnSearch.Height = 25;
        btnSearch.AutoSize = true;
        btnSearch.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        btnSearch.MinimumSize = Size.Empty;
        btnSearch.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnSearch, "search");
    }

    public void RefreshData()
    {
        string prev = ComboBoxHelper.GetValue(cmbTrangThai, "ALL");
        ComboBoxHelper.SetChoices(cmbTrangThai,
        [
            ("ALL", "-- Tất cả --"),
            ("PENDING", "Đang trình (chưa kết thúc)"),
            ("MOI", "Chờ tiếp nhận"),
            ("TIEPNHAN", "Đã tiếp nhận"),
            ("CHUYEN", "Đã chuyển cấp trên"),
            ("DUYET", "Đã phê duyệt"),
            ("TUCHOI", "Từ chối")
        ], prev);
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
        string stFilter = ComboBoxHelper.GetValue(cmbTrangThai, "ALL");

        var filtered = new List<HoSoDeXuat>();
        foreach (var hs in repo.HoSoDeXuats)
        {
            if (!repo.IsHoSoVisible(hs)) continue;
            var st = repo.TrangThaiHoSoCuaHoSo(hs.MaHoSo);
            if (stFilter == "PENDING")
            {
                if (st.HanhDongCuoi is "DUYET" or "TUCHOI") continue;
            }
            else if (stFilter != "ALL" && st.HanhDongCuoi != stFilter)
            {
                continue;
            }
            filtered.Add(hs);
        }

        var pageRows = pagination.Slice(filtered);
        grid.Rows.Clear();
        foreach (var hs in pageRows)
        {
            var st = repo.TrangThaiHoSoCuaHoSo(hs.MaHoSo);
            string loaiTxt = hs.MaKeHoach.HasValue ? "Kế hoạch" : "CV đột xuất";
            string tenTxt = hs.MaKeHoach.HasValue
                ? (repo.FindKeHoach(hs.MaKeHoach.Value)?.TenKeHoach ?? string.Empty)
                : (hs.MaCongViec.HasValue ? repo.FindCongViec(hs.MaCongViec.Value)?.TenCongViec ?? string.Empty : string.Empty);

            string nguoiTrinh = repo.TenNguoiDungTaiKhoan(hs.MaNguoiTrinh);
            var dvCho = repo.FindDonVi(st.MaDonViDangCho);

            int rIdx = DataGridViewHelper.AddRowWithTag(grid, hs.MaHoSo,
                false,
                $"HS-{hs.MaHoSo:D4}",
                loaiTxt,
                tenTxt,
                nguoiTrinh,
                dvCho?.TenDonVi ?? string.Empty,
                hs.TrinhLuc.ToString("dd/MM/yyyy HH:mm"),
                st.TenTrangThaiHienThi);

            grid.Rows[rIdx].Cells[7].Style.ForeColor = st.HanhDongCuoi switch
            {
                "DUYET" => Color.FromArgb(21, 128, 61),
                "TUCHOI" => Color.FromArgb(185, 28, 28),
                _ => Color.FromArgb(29, 78, 216)
            };
        }
        OnRowSelected();
    }

    private void OnRowSelected()
    {
        long hsId = DataGridViewHelper.GetSelectedTag<long>(grid);
        var repo = MockRepository.Instance;

        gridHistory.Rows.Clear();
        bool canAct = false;
        if (hsId > 0)
        {
            var st = repo.TrangThaiHoSoCuaHoSo(hsId);
            canAct = st.HanhDongCuoi is not ("DUYET" or "TUCHOI");

            foreach (var step in repo.LichSuCuaHoSo(hsId))
            {
                var dvXuLy = repo.FindDonVi(step.MaDonViXuLy);
                var dvNhan = step.MaDonViNhan.HasValue ? repo.FindDonVi(step.MaDonViNhan.Value) : null;
                string nguoiXuLy = repo.TenNguoiDungTaiKhoan(step.MaNguoiXuLy);
                DataGridViewHelper.AddRowWithTag(gridHistory, step.SoBuoc,
                    step.SoBuoc.ToString(),
                    step.ThoiDiem.ToString("dd/MM/yyyy HH:mm"),
                    dvXuLy?.TenDonVi ?? string.Empty,
                    nguoiXuLy,
                    DomainFormatters.FormatHanhDongDuyet(step.HanhDong),
                    dvNhan?.TenDonVi ?? string.Empty,
                    step.YKien);
            }
        }

        btnReceive.Enabled = canAct;
        btnForward.Enabled = canAct;
        btnApprove.Enabled = canAct;
        btnReject.Enabled = canAct;
    }

    private void HandleAction(string hanhDong)
    {
        long hsId = DataGridViewHelper.GetSelectedTag<long>(grid);
        if (hsId <= 0) return;
        using var dlg = new XuLyHoSoDialog(hsId, hanhDong);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }
}
