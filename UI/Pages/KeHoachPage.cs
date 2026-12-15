using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class KeHoachPage : UserControl, IAppPage
{
    private Button? _btnProcess;

    public KeHoachPage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();
        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Số kế hoạch", 105),
            new GridCol("Tên kế hoạch", 220, true),
            new GridCol("Đơn vị lập", 178),
            new GridCol("Ngày lập", 96, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Người lập", 160),
            new GridCol("Bắt đầu", 96, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Kết thúc", 96, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Trạng thái hồ sơ", 136, false, DataGridViewContentAlignment.MiddleCenter));

        cmbDonVi.SelectedIndexChanged += OnFilterChanged;
        cmbTrangThai.SelectedIndexChanged += OnFilterChanged;
        txtTen.KeyDown += (_, e) => { if (e.KeyCode == Keys.Enter) { e.SuppressKeyPress = true; OnFilterChanged(null, EventArgs.Empty); } };
        grid.CellDoubleClick += (_, e) => { if (e.RowIndex >= 0 && grid.Rows[e.RowIndex].Tag is int id) ChiTietNoiDungDialog.ShowKeHoach(this, id); };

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
        Setup(btnAdd, "add");
        Setup(btnEdit, "edit");
        Setup(btnDelete, "delete");
        Setup(btnSubmit, "send");

        if (btnAdd.Parent is FlowLayoutPanel flp)
        {
            var btnView = new Button { Text = "Xem nội dung" };
            Setup(btnView, "page_plan");
            btnView.Click += (_, _) =>
            {
                int id = DataGridViewHelper.GetSelectedTag<int>(grid);
                if (id <= 0) { DialogUiHelper.Warn(this, "Vui lòng chọn một kế hoạch để xem nội dung."); return; }
                ChiTietNoiDungDialog.ShowKeHoach(this, id);
            };
            flp.Controls.Add(btnView);
            flp.Controls.SetChildIndex(btnView, flp.Controls.GetChildIndex(btnAdd) + 1);

            _btnProcess = new Button { Text = "Phê duyệt / Xử lý ▾" };
            Setup(_btnProcess, "check_green");
            _btnProcess.Click += OnProcessClick;
            flp.Controls.Add(_btnProcess);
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
        int prevDv = ComboBoxHelper.GetValue(cmbDonVi, 0);
        string prevSt = ComboBoxHelper.GetValue(cmbTrangThai, "ALL");

        RepoComboHelper.FillDonVi(cmbDonVi, includeAll: true, allLabel: "-- Tất cả --", selectedId: prevDv, topTwoLevelsOnly: true);
        ComboBoxHelper.SetChoices(cmbTrangThai,
        [
            ("ALL", "-- Tất cả --"),
            ("Chưa trình", "Chưa trình"),
            ("Đang trình", "Đang trình"),
            ("Đã phê duyệt", "Đã phê duyệt"),
            ("Từ chối", "Từ chối")
        ], prevSt);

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
        string kw = txtTen.Text.Trim();
        int dvFilter = ComboBoxHelper.GetValue(cmbDonVi, 0);
        string stFilter = ComboBoxHelper.GetValue(cmbTrangThai, "ALL");

        var filtered = new List<KeHoach>();
        foreach (var kh in repo.KeHoachs)
        {
            if (!repo.IsKeHoachVisible(kh)) continue;
            if (!string.IsNullOrEmpty(kw)
                && !kh.TenKeHoach.Contains(kw, StringComparison.OrdinalIgnoreCase)
                && !kh.SoKeHoach.Contains(kw, StringComparison.OrdinalIgnoreCase))
                continue;
            if (dvFilter > 0 && kh.MaDonViLap != dvFilter) continue;

            var status = repo.TrangThaiHoSoCuaKeHoach(kh.MaKeHoach);
            if (stFilter != "ALL")
            {
                if (stFilter == "Đang trình")
                {
                    if (status.TenTrangThaiHienThi is "Chưa trình" or "Đã phê duyệt" or "Từ chối")
                        continue;
                }
                else if (status.TenTrangThaiHienThi != stFilter)
                {
                    continue;
                }
            }
            filtered.Add(kh);
        }

        var pageRows = pagination.Slice(filtered);
        grid.Rows.Clear();
        foreach (var kh in pageRows)
        {
            var dv = repo.FindDonVi(kh.MaDonViLap);
            string nguoiLap = repo.TenNguoiDungTaiKhoan(kh.MaNguoiLap);
            var status = repo.TrangThaiHoSoCuaKeHoach(kh.MaKeHoach);

            int rIdx = DataGridViewHelper.AddRowWithTag(grid, kh.MaKeHoach,
                false,
                kh.SoKeHoach,
                kh.TenKeHoach,
                dv != null ? $"{dv.TenDonVi} ({dv.KyHieu})" : string.Empty,
                kh.NhapLuc.ToString("dd/MM/yyyy"),
                nguoiLap,
                kh.BatDau.ToString("dd/MM/yyyy"),
                kh.KetThuc.ToString("dd/MM/yyyy"),
                status.TenTrangThaiHienThi);

            var cell = grid.Rows[rIdx].Cells[8];
            if (status.TenTrangThaiHienThi == "Đã phê duyệt")
                cell.Style.ForeColor = Color.FromArgb(21, 128, 61);
            else if (status.TenTrangThaiHienThi == "Từ chối")
                cell.Style.ForeColor = Color.FromArgb(185, 28, 28);
            else if (status.TenTrangThaiHienThi != "Chưa trình")
                cell.Style.ForeColor = Color.FromArgb(29, 78, 216);
        }

        UpdateActionStates();
    }

    private void UpdateActionStates()
    {
        int khId = DataGridViewHelper.GetSelectedTag<int>(grid);
        bool hasSel = khId > 0;
        var repo = MockRepository.Instance;
        bool frozen = hasSel && repo.IsKeHoachFrozen(khId);
        btnEdit.Enabled = hasSel && !frozen;
        btnDelete.Enabled = hasSel && !frozen;
        btnSubmit.Visible = !repo.IsTopCommander;
        btnSubmit.Enabled = hasSel && !frozen && !repo.IsTopCommander;

        if (_btnProcess != null)
        {
            var hs = hasSel ? repo.HoSoDeXuats.FirstOrDefault(h => h.MaKeHoach == khId) : null;
            var st = hs != null ? repo.TrangThaiHoSoCuaHoSo(hs.MaHoSo) : null;
            bool isDecided = st != null && st.HanhDongCuoi is "DUYET" or "TUCHOI";
            bool canReDecide = isDecided && st!.MaDonViXuLy is int dvXl && repo.CoQuyen(repo.CurrentTaiKhoanId, "XU_LY_HO_SO", dvXl);
            _btnProcess.Text = isDecided ? "Sửa quyết định ▾" : "Phê duyệt / Xử lý ▾";
            _btnProcess.Enabled = hs != null && st != null && (!isDecided || canReDecide);
        }
    }

    private void OnProcessClick(object? sender, EventArgs e)
    {
        int khId = DataGridViewHelper.GetSelectedTag<int>(grid);
        var repo = MockRepository.Instance;
        var hs = khId > 0 ? repo.HoSoDeXuats.FirstOrDefault(h => h.MaKeHoach == khId) : null;
        if (hs == null || _btnProcess == null) return;
        var st = repo.TrangThaiHoSoCuaHoSo(hs.MaHoSo);
        bool isDecided = st.HanhDongCuoi is "DUYET" or "TUCHOI";

        var menu = new ContextMenuStrip();
        void AddAction(string text, string code)
        {
            menu.Items.Add(text, null, (_, _) =>
            {
                using var dlg = new XuLyHoSoDialog(hs.MaHoSo, code);
                if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
            });
        }
        AddAction("Phê duyệt", "DUYET");
        AddAction("Từ chối", "TUCHOI");
        if (!isDecided)
        {
            AddAction("Tiếp nhận", "TIEPNHAN");
            AddAction("Chuyển cấp trên", "CHUYEN");
        }
        menu.Show(_btnProcess, new Point(0, _btnProcess.Height));
    }

    private void OnAddClick(object? sender, EventArgs e)
    {
        using var dlg = new KeHoachDialog();
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnEditClick(object? sender, EventArgs e)
    {
        int khId = DataGridViewHelper.GetSelectedTag<int>(grid);
        var kh = MockRepository.Instance.FindKeHoach(khId);
        if (kh == null) return;
        using var dlg = new KeHoachDialog(kh);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnDeleteClick(object? sender, EventArgs e)
    {
        int khId = DataGridViewHelper.GetSelectedTag<int>(grid);
        var kh = MockRepository.Instance.FindKeHoach(khId);
        if (kh == null) return;
        if (MessageBox.Show(this, $"Xóa kế hoạch {kh.SoKeHoach} — {kh.TenKeHoach}?", "Xác nhận xóa",
                MessageBoxButtons.YesNo, MessageBoxIcon.Question) != DialogResult.Yes) return;

        var res = MockRepository.Instance.XoaKeHoach(khId);
        if (!res.Ok) DialogUiHelper.ShowResultError(this, res);
        else RefreshGrid();
    }

    private void OnSubmitClick(object? sender, EventArgs e)
    {
        int khId = DataGridViewHelper.GetSelectedTag<int>(grid);
        if (khId <= 0)
        {
            DialogUiHelper.Warn(this, "Vui lòng chọn một kế hoạch để trình hồ sơ.");
            return;
        }
        using var dlg = new TrinhHoSoDialog(khId, null);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }
}
