using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class ViecNhoCaNhanPage : UserControl, IAppPage
{
    public ViecNhoCaNhanPage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã VN", 74, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Công việc", 170),
            new GridCol("Đơn vị", 130),
            new GridCol("Tên việc nhỏ", 220, true),
            new GridCol("Bắt đầu", 112, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Kết thúc", 112, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Số quân nhân", 90, false, DataGridViewContentAlignment.MiddleCenter));

        DataGridViewHelper.StyleReadOnlySubGrid(gridAssignees,
            new GridCol("Số hiệu", 95),
            new GridCol("Cấp bậc", 105),
            new GridCol("Họ và tên", 180, true),
            new GridCol("Đơn vị", 130),
            new GridCol("Thời điểm giao", 115, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Kiểm tra xung đột", 160));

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
        Setup(btnAddViecNho, "add");
        Setup(btnAssignPerson, "person_task");
        Setup(btnRemovePerson, "delete");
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

        var filtered = new List<ViecNho>();
        foreach (var vn in repo.ViecNhos)
        {
            if (!repo.IsDonViVisible(vn.MaDonVi)) continue;
            if (cvFilter > 0 && vn.MaCongViec != cvFilter) continue;
            if (dvFilter > 0 && vn.MaDonVi != dvFilter) continue;
            filtered.Add(vn);
        }

        var pageRows = pagination.Slice(filtered);
        grid.Rows.Clear();
        foreach (var vn in pageRows)
        {
            var cv = repo.FindCongViec(vn.MaCongViec);
            var dv = repo.FindDonVi(vn.MaDonVi);
            int qnCount = repo.CaNhanCuaViecNho(vn.MaViecNho).Count;
            DataGridViewHelper.AddRowWithTag(grid, vn.MaViecNho,
                false,
                $"VN-{vn.MaViecNho:D3}",
                cv != null ? $"{cv.SoCongViec} - {cv.TenCongViec}" : string.Empty,
                dv?.TenDonVi ?? string.Empty,
                vn.TenViecNho,
                vn.BatDau.ToString("dd/MM/yyyy HH:mm"),
                vn.KetThuc.ToString("dd/MM/yyyy HH:mm"),
                qnCount.ToString());
        }
        OnRowSelected();
    }

    private void OnRowSelected()
    {
        int vnId = DataGridViewHelper.GetSelectedTag<int>(grid);
        var repo = MockRepository.Instance;
        var vn = repo.FindViecNho(vnId);

        gridAssignees.Rows.Clear();
        if (vn != null)
        {
            foreach (var pc in repo.CaNhanCuaViecNho(vnId))
            {
                var qn = repo.FindQuanNhan(pc.MaQuanNhan);
                var cb = qn != null ? repo.FindCapBac(qn.MaCapBac) : null;
                var dv = qn != null ? repo.FindDonVi(repo.DonViHienTaiCuaQuanNhan(qn.MaQuanNhan)) : null;
                var xd = repo.KiemTraXungDot(pc.MaQuanNhan, vn.BatDau, vn.KetThuc, vn.MaViecNho);
                string xdTxt = xd.MucDo == "KHONG_GHI_NHAN"
                    ? "Hợp lệ"
                    : $"{DomainFormatters.FormatLoaiLichBan(xd.MucDo)}: {xd.ChiTiet}";

                int rIdx = DataGridViewHelper.AddRowWithTag(gridAssignees, pc.MaQuanNhan,
                    qn?.SoHieu ?? string.Empty,
                    cb?.TenCapBac ?? string.Empty,
                    qn?.HoTen ?? string.Empty,
                    dv?.TenDonVi ?? string.Empty,
                    pc.GiaoLuc.ToString("dd/MM/yyyy HH:mm"),
                    xdTxt);

                gridAssignees.Rows[rIdx].Cells[5].Style.ForeColor = xd.MucDo switch
                {
                    "CUNG" => Color.FromArgb(185, 28, 28),
                    "MEM" => Color.FromArgb(180, 83, 9),
                    _ => Color.FromArgb(21, 128, 61)
                };
            }
        }
        UpdateActionStates();
    }

    private void UpdateActionStates()
    {
        int vnId = DataGridViewHelper.GetSelectedTag<int>(grid);
        btnAssignPerson.Enabled = vnId > 0;
        btnRemovePerson.Enabled = vnId > 0 && DataGridViewHelper.GetSelectedTag<int>(gridAssignees) > 0;
    }

    private void OnAddViecNhoClick(object? sender, EventArgs e)
    {
        int cvId = ComboBoxHelper.GetValue(cmbCongViec, 0);
        if (cvId <= 0)
        {
            int vnSel = DataGridViewHelper.GetSelectedTag<int>(grid);
            cvId = MockRepository.Instance.FindViecNho(vnSel)?.MaCongViec
                ?? (MockRepository.Instance.CongViecs.Count > 0 ? MockRepository.Instance.CongViecs[0].MaCongViec : 0);
        }
        if (cvId <= 0) return;

        using var dlg = new ViecNhoDialog(cvId);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnAssignPersonClick(object? sender, EventArgs e)
    {
        int vnId = DataGridViewHelper.GetSelectedTag<int>(grid);
        if (vnId <= 0) return;
        using var dlg = new PhanCongCaNhanDialog(vnId);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnRemovePersonClick(object? sender, EventArgs e)
    {
        int vnId = DataGridViewHelper.GetSelectedTag<int>(grid);
        int qnId = DataGridViewHelper.GetSelectedTag<int>(gridAssignees);
        if (vnId <= 0 || qnId <= 0) return;

        var res = MockRepository.Instance.XoaPhanCongCaNhan(vnId, qnId);
        if (!res.Ok) DialogUiHelper.ShowResultError(this, res);
        else RefreshGrid();
    }
}
