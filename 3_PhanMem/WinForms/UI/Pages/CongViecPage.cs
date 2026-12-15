using System.Drawing;
using System.Text;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class CongViecPage : UserControl, IAppPage
{
    private readonly List<CongViec> _lastFiltered = [];
    private Button? _btnProcess;

    public CongViecPage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Số công việc", 105),
            new GridCol("Tên công việc", 220, true),
            new GridCol("Loại", 106, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Đơn vị quản lý", 195),
            new GridCol("Bắt đầu", 124, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Kết thúc", 124, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Chế độ đánh giá", 136, false, DataGridViewContentAlignment.MiddleCenter));

        DataGridViewHelper.StyleReadOnlySubGrid(gridAssign,
            new GridCol("Đơn vị", 160),
            new GridCol("Vai trò", 90, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Người phụ trách", 150),
            new GridCol("Nội dung phân việc", 220, true),
            new GridCol("Thời điểm giao", 118, false, DataGridViewContentAlignment.MiddleCenter));

        DataGridViewHelper.StyleReadOnlySubGrid(gridSmall,
            new GridCol("Mã VN", 72, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Tên việc nhỏ", 220, true),
            new GridCol("Đơn vị", 140),
            new GridCol("Bắt đầu", 112, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Kết thúc", 112, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Số quân nhân", 90, false, DataGridViewContentAlignment.MiddleCenter));

        DataGridViewHelper.StyleReadOnlySubGrid(gridReport,
            new GridCol("Lần", 55, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Đơn vị", 140),
            new GridCol("Kết quả", 120, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Thời điểm", 115, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Nội dung", 200, true),
            new GridCol("Đánh giá", 140));

        DataGridViewHelper.StyleReadOnlySubGrid(gridHistory,
            new GridCol("Bước", 55, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Thời điểm", 118, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Đơn vị xử lý", 130),
            new GridCol("Người xử lý", 140),
            new GridCol("Hành động", 110, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Đơn vị nhận", 130),
            new GridCol("Ý kiến", 180, true));

        cmbKeHoach.SelectedIndexChanged += OnFilterChanged;
        rdoAll.CheckedChanged += OnRadioFilterChanged;
        rdoKeHoach.CheckedChanged += OnRadioFilterChanged;
        rdoThuongXuyen.CheckedChanged += OnRadioFilterChanged;
        rdoDotXuat.CheckedChanged += OnRadioFilterChanged;
        grid.CellDoubleClick += (_, e) => { if (e.RowIndex >= 0 && grid.Rows[e.RowIndex].Tag is int id) ChiTietNoiDungDialog.ShowCongViec(this, id); };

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
        Setup(btnAssign, "dept_task");
        Setup(btnSubmit, "send");
        Setup(btnExport, "csv");

        if (btnAdd.Parent is FlowLayoutPanel flp)
        {
            var btnView = new Button { Text = "Xem nội dung" };
            Setup(btnView, "page_plan");
            btnView.Click += (_, _) =>
            {
                int id = DataGridViewHelper.GetSelectedTag<int>(grid);
                if (id <= 0) { DialogUiHelper.Warn(this, "Vui lòng chọn một công việc để xem nội dung."); return; }
                ChiTietNoiDungDialog.ShowCongViec(this, id);
            };
            flp.Controls.Add(btnView);
            flp.Controls.SetChildIndex(btnView, flp.Controls.GetChildIndex(btnAdd) + 1);

            _btnProcess = new Button { Text = "Phê duyệt / Xử lý ▾" };
            Setup(_btnProcess, "check_green");
            _btnProcess.Click += OnProcessClick;
            flp.Controls.Add(_btnProcess);
            flp.Controls.SetChildIndex(_btnProcess, flp.Controls.GetChildIndex(btnSubmit) + 1);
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
        int prevKh = ComboBoxHelper.GetValue(cmbKeHoach, 0);
        RepoComboHelper.FillKeHoach(cmbKeHoach, includeAll: true, allLabel: "-- Tất cả kế hoạch --", selectedId: prevKh);
        RefreshGrid();
    }

    private void OnRadioFilterChanged(object? sender, EventArgs e)
    {
        if (sender is RadioButton { Checked: true })
            OnFilterChanged(sender, e);
    }

    private void OnFilterChanged(object? sender, EventArgs e)
    {
        pagination.ResetToFirstPage();
        RefreshGrid();
    }

    private string SelectedLoaiFilter()
    {
        if (rdoKeHoach.Checked) return "KEHOACH";
        if (rdoThuongXuyen.Checked) return "THUONGXUYEN";
        if (rdoDotXuat.Checked) return "DOTXUAT";
        return "ALL";
    }

    private void RefreshGrid()
    {
        var repo = MockRepository.Instance;
        int khFilter = ComboBoxHelper.GetValue(cmbKeHoach, 0);
        string loaiFilter = SelectedLoaiFilter();

        _lastFiltered.Clear();
        foreach (var cv in repo.CongViecs)
        {
            if (!repo.IsCongViecVisible(cv)) continue;
            if (khFilter > 0 && cv.MaKeHoach != khFilter) continue;
            if (loaiFilter != "ALL" && cv.Loai != loaiFilter) continue;
            _lastFiltered.Add(cv);
        }

        var pageRows = pagination.Slice(_lastFiltered);
        grid.Rows.Clear();
        foreach (var cv in pageRows)
        {
            var dv = repo.FindDonVi(cv.MaDonViQuanLy);
            DataGridViewHelper.AddRowWithTag(grid, cv.MaCongViec,
                false,
                cv.SoCongViec,
                cv.TenCongViec,
                DomainFormatters.FormatLoaiCongViec(cv.Loai),
                dv != null ? $"{dv.TenDonVi} ({dv.KyHieu})" : string.Empty,
                cv.BatDau.ToString("dd/MM/yyyy HH:mm"),
                cv.KetThuc.ToString("dd/MM/yyyy HH:mm"),
                DomainFormatters.FormatCheDoDanhGia(cv.CheDoDanhGia));
        }
        OnRowSelected();
    }

    private void OnRowSelected()
    {
        int cvId = DataGridViewHelper.GetSelectedTag<int>(grid);
        var repo = MockRepository.Instance;
        var cv = repo.FindCongViec(cvId);
        bool hasSel = cv != null;
        bool frozen = hasSel && repo.IsCongViecFrozen(cvId);

        btnEdit.Enabled = hasSel && !frozen;
        btnDelete.Enabled = hasSel && !frozen;
        btnAssign.Enabled = hasSel;
        btnSubmit.Visible = !repo.IsTopCommander;
        btnSubmit.Enabled = cv != null && cv.Loai == "DOTXUAT" && !repo.IsCongViecFrozen(cvId) && !repo.IsTopCommander;

        if (_btnProcess != null)
        {
            var effHs = hasSel ? repo.FindEffectiveHoSoForCongViec(cvId) : null;
            var effSt = effHs != null ? repo.TrangThaiHoSoCuaHoSo(effHs.MaHoSo) : null;
            bool isDecided = effSt != null && effSt.HanhDongCuoi is "DUYET" or "TUCHOI";
            bool canReDecide = isDecided && effSt!.MaDonViXuLy is int dvXl && repo.CoQuyen(repo.CurrentTaiKhoanId, "XU_LY_HO_SO", dvXl);
            _btnProcess.Text = isDecided ? "Sửa quyết định ▾" : "Phê duyệt / Xử lý ▾";
            _btnProcess.Enabled = effHs != null && effSt != null && (!isDecided || canReDecide);
        }

        gridAssign.Rows.Clear();
        gridSmall.Rows.Clear();
        gridReport.Rows.Clear();
        gridHistory.Rows.Clear();

        if (cv == null) return;

        foreach (var pc in repo.PhanCongCuaCongViec(cvId))
        {
            var dv = repo.FindDonVi(pc.MaDonVi);
            string leader = pc.MaNguoiPhuTrach.HasValue && repo.FindQuanNhan(pc.MaNguoiPhuTrach.Value) is { } qn
                ? qn.HoTen
                : string.Empty;
            DataGridViewHelper.AddRowWithTag(gridAssign, pc.MaDonVi,
                dv != null ? $"{dv.TenDonVi} ({dv.KyHieu})" : string.Empty,
                DomainFormatters.FormatVaiTro(pc.VaiTro),
                leader,
                pc.NoiDungPhanViec,
                pc.GiaoLuc.ToString("dd/MM/yyyy HH:mm"));
        }

        foreach (var vn in repo.ViecNhoCuaCongViec(cvId))
        {
            var dv = repo.FindDonVi(vn.MaDonVi);
            int count = repo.CaNhanCuaViecNho(vn.MaViecNho).Count;
            DataGridViewHelper.AddRowWithTag(gridSmall, vn.MaViecNho,
                $"VN-{vn.MaViecNho:D3}",
                vn.TenViecNho,
                dv?.TenDonVi ?? string.Empty,
                vn.BatDau.ToString("dd/MM/yyyy HH:mm"),
                vn.KetThuc.ToString("dd/MM/yyyy HH:mm"),
                count.ToString());
        }

        foreach (var bc in repo.BaoCaoCuaCongViec(cvId))
        {
            var dv = repo.FindDonVi(bc.MaDonVi);
            var dg = repo.DanhGiaTapTheMoiNhat(bc.MaBaoCao);
            string evalTxt = "Chưa đánh giá";
            if (dg != null)
            {
                string muc = dg.MaMuc.HasValue ? (repo.FindMucDanhGia(dg.MaMuc.Value)?.TenMuc ?? string.Empty) : string.Empty;
                evalTxt = dg.HoanThanh
                    ? (string.IsNullOrEmpty(muc) ? "Hoàn thành" : $"Hoàn thành ({muc})")
                    : $"Chưa HT: {dg.LyDo}";
            }
            DataGridViewHelper.AddRowWithTag(gridReport, bc.MaBaoCao,
                bc.LanBaoCao.ToString(),
                dv?.TenDonVi ?? string.Empty,
                DomainFormatters.FormatKetQuaBaoCao(bc.KetQua),
                bc.ThucTeLuc.ToString("dd/MM/yyyy HH:mm"),
                bc.NoiDung,
                evalTxt);
        }

        var hs = repo.FindEffectiveHoSoForCongViec(cvId);
        if (hs != null)
        {
            foreach (var step in repo.LichSuCuaHoSo(hs.MaHoSo))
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
    }

    private void OnProcessClick(object? sender, EventArgs e)
    {
        int cvId = DataGridViewHelper.GetSelectedTag<int>(grid);
        var repo = MockRepository.Instance;
        var hs = cvId > 0 ? repo.FindEffectiveHoSoForCongViec(cvId) : null;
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
        int khVal = ComboBoxHelper.GetValue(cmbKeHoach, 0);
        using var dlg = new CongViecDialog(null, khVal > 0 ? khVal : null);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnEditClick(object? sender, EventArgs e)
    {
        int cvId = DataGridViewHelper.GetSelectedTag<int>(grid);
        var cv = MockRepository.Instance.FindCongViec(cvId);
        if (cv == null) return;
        using var dlg = new CongViecDialog(cv);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnDeleteClick(object? sender, EventArgs e)
    {
        int cvId = DataGridViewHelper.GetSelectedTag<int>(grid);
        var cv = MockRepository.Instance.FindCongViec(cvId);
        if (cv == null) return;
        if (MessageBox.Show(this, $"Xóa công việc {cv.SoCongViec} — {cv.TenCongViec}?", "Xác nhận xóa",
                MessageBoxButtons.YesNo, MessageBoxIcon.Question) != DialogResult.Yes) return;

        var res = MockRepository.Instance.XoaCongViec(cvId);
        if (!res.Ok) DialogUiHelper.ShowResultError(this, res);
        else RefreshGrid();
    }

    private void OnAssignClick(object? sender, EventArgs e)
    {
        int cvId = DataGridViewHelper.GetSelectedTag<int>(grid);
        if (cvId <= 0) return;
        using var dlg = new PhanCongDonViDialog(cvId);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnSubmitClick(object? sender, EventArgs e)
    {
        int cvId = DataGridViewHelper.GetSelectedTag<int>(grid);
        if (cvId <= 0) return;
        using var dlg = new TrinhHoSoDialog(null, cvId);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnExportClick(object? sender, EventArgs e)
    {
        using var sfd = new SaveFileDialog
        {
            Title = "Xuất danh sách công việc ra CSV",
            Filter = "CSV files (*.csv)|*.csv",
            FileName = "CongViec_TieuDoan1.csv"
        };
        if (sfd.ShowDialog(this) != DialogResult.OK) return;

        var repo = MockRepository.Instance;
        var sb = new StringBuilder();
        sb.AppendLine("SoCongViec,TenCongViec,Loai,DonViQuanLy,BatDau,KetThuc,CheDoDanhGia");
        string Esc(string s) => $"\"{s.Replace("\"", "\"\"")}\"";
        foreach (var cv in _lastFiltered)
        {
            var dv = repo.FindDonVi(cv.MaDonViQuanLy)?.TenDonVi ?? string.Empty;
            sb.AppendLine(string.Join(",",
                Esc(cv.SoCongViec),
                Esc(cv.TenCongViec),
                Esc(DomainFormatters.FormatLoaiCongViec(cv.Loai)),
                Esc(dv),
                Esc(cv.BatDau.ToString("dd/MM/yyyy HH:mm")),
                Esc(cv.KetThuc.ToString("dd/MM/yyyy HH:mm")),
                Esc(DomainFormatters.FormatCheDoDanhGia(cv.CheDoDanhGia))));
        }

        File.WriteAllText(sfd.FileName, sb.ToString(), new UTF8Encoding(encoderShouldEmitUTF8Identifier: true));
        DialogUiHelper.Info(this, $"Đã xuất {_lastFiltered.Count} công việc ra:\n{sfd.FileName}");
    }
}
