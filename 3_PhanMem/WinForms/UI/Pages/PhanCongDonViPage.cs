using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class PhanCongDonViPage : UserControl, IAppPage
{
    public PhanCongDonViPage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Số CV", 92),
            new GridCol("Tên công việc", 190),
            new GridCol("Đơn vị nhận", 175),
            new GridCol("Vai trò", 90, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Người phụ trách", 145),
            new GridCol("Nội dung phân việc", 210, true),
            new GridCol("Thời điểm giao", 122, false, DataGridViewContentAlignment.MiddleCenter));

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
        Setup(btnAssign, "dept_task");
        Setup(btnEdit, "edit");
        Setup(btnDelete, "delete");
        Setup(btnDeploy, "send");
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

        var filtered = new List<PhanCongDonVi>();
        foreach (var pc in repo.PhanCongDonVis)
        {
            var cvCheck = repo.FindCongViec(pc.MaCongViec);
            if (!repo.IsDonViVisible(pc.MaDonVi) && !(cvCheck != null && repo.IsDonViVisible(cvCheck.MaDonViQuanLy))) continue;
            if (cvFilter > 0 && pc.MaCongViec != cvFilter) continue;
            if (dvFilter > 0 && pc.MaDonVi != dvFilter) continue;
            filtered.Add(pc);
        }

        var pageRows = pagination.Slice(filtered);
        grid.Rows.Clear();
        foreach (var pc in pageRows)
        {
            var cv = repo.FindCongViec(pc.MaCongViec);
            var dv = repo.FindDonVi(pc.MaDonVi);
            string leader = pc.MaNguoiPhuTrach.HasValue && repo.FindQuanNhan(pc.MaNguoiPhuTrach.Value) is { } qn
                ? qn.HoTen
                : string.Empty;

            int rIdx = DataGridViewHelper.AddRowWithTag(grid, pc,
                false,
                cv?.SoCongViec ?? string.Empty,
                cv?.TenCongViec ?? string.Empty,
                dv != null ? $"{dv.TenDonVi} ({dv.KyHieu})" : string.Empty,
                DomainFormatters.FormatVaiTro(pc.VaiTro),
                leader,
                pc.NoiDungPhanViec,
                pc.GiaoLuc.ToString("dd/MM/yyyy HH:mm"));

            grid.Rows[rIdx].Cells[4].Style.ForeColor = pc.VaiTro == "CHUTRI"
                ? Color.FromArgb(200, 16, 24)
                : Color.FromArgb(29, 78, 216);
        }
        UpdateActionStates();
    }

    private void UpdateActionStates()
    {
        var pc = DataGridViewHelper.GetSelectedTag<PhanCongDonVi>(grid);
        bool hasSel = pc != null;
        btnEdit.Enabled = hasSel;
        btnDelete.Enabled = hasSel;
        btnDeploy.Enabled = hasSel;
    }

    private void OnAssignClick(object? sender, EventArgs e)
    {
        int cvId = ComboBoxHelper.GetValue(cmbCongViec, 0);
        if (cvId <= 0)
            cvId = DataGridViewHelper.GetSelectedTag<PhanCongDonVi>(grid)?.MaCongViec
                ?? (MockRepository.Instance.CongViecs.Count > 0 ? MockRepository.Instance.CongViecs[0].MaCongViec : 0);
        if (cvId <= 0) return;

        using var dlg = new PhanCongDonViDialog(cvId);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnEditClick(object? sender, EventArgs e)
    {
        var pc = DataGridViewHelper.GetSelectedTag<PhanCongDonVi>(grid);
        if (pc == null) return;
        using var dlg = new PhanCongDonViDialog(pc.MaCongViec, pc);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnDeleteClick(object? sender, EventArgs e)
    {
        var pc = DataGridViewHelper.GetSelectedTag<PhanCongDonVi>(grid);
        if (pc == null) return;
        var dv = MockRepository.Instance.FindDonVi(pc.MaDonVi);
        if (MessageBox.Show(this, $"Hủy phân công đơn vị {dv?.TenDonVi}?", "Xác nhận",
                MessageBoxButtons.YesNo, MessageBoxIcon.Question) != DialogResult.Yes) return;

        var res = MockRepository.Instance.XoaPhanCongDonVi(pc.MaCongViec, pc.MaDonVi);
        if (!res.Ok) DialogUiHelper.ShowResultError(this, res);
        else RefreshGrid();
    }

    private void OnDeployClick(object? sender, EventArgs e)
    {
        var pc = DataGridViewHelper.GetSelectedTag<PhanCongDonVi>(grid);
        if (pc == null) return;
        using var dlg = new KeHoachDialog(null, (pc.MaCongViec, pc.MaDonVi));
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }
}
