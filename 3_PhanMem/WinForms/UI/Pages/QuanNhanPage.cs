using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class QuanNhanPage : UserControl, IAppPage
{
    public QuanNhanPage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Số hiệu", 105),
            new GridCol("Họ và tên", 200, true),
            new GridCol("Cấp bậc", 115),
            new GridCol("Chức vụ", 145),
            new GridCol("Đơn vị hiện tại", 210),
            new GridCol("Trạng thái", 110, false, DataGridViewContentAlignment.MiddleCenter));

        DataGridViewHelper.StyleReadOnlySubGrid(gridHistory,
            new GridCol("Từ thời điểm", 125, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Đến thời điểm", 125, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Đơn vị công tác", 280, true),
            new GridCol("Tình trạng", 140, false, DataGridViewContentAlignment.MiddleCenter));

        cmbDonVi.SelectedIndexChanged += OnFilterChanged;
        cmbCapBac.SelectedIndexChanged += OnFilterChanged;
        txtSearch.KeyDown += (_, e) => { if (e.KeyCode == Keys.Enter) { e.SuppressKeyPress = true; OnFilterChanged(null, EventArgs.Empty); } };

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
        Setup(btnTransfer, "go");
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
        int prevCb = ComboBoxHelper.GetValue(cmbCapBac, 0);

        RepoComboHelper.FillDonVi(cmbDonVi, includeAll: true, allLabel: "-- Tất cả đơn vị --", selectedId: prevDv);
        var cbItems = new List<(int Value, string Display)> { (0, "-- Tất cả cấp bậc --") };
        cbItems.AddRange(MockRepository.Instance.CapBacs.Select(c => (c.MaCapBac, c.TenCapBac)));
        ComboBoxHelper.SetChoices(cmbCapBac, cbItems, prevCb);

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
        string kw = txtSearch.Text.Trim();
        int dvFilter = ComboBoxHelper.GetValue(cmbDonVi, 0);
        int cbFilter = ComboBoxHelper.GetValue(cmbCapBac, 0);
        var allowedUnits = dvFilter > 0 ? repo.LayConChauDonVi(dvFilter, true).ToHashSet() : repo.VisibleDonViIds();

        var filtered = new List<QuanNhan>();
        foreach (var qn in repo.QuanNhans)
        {
            if (!string.IsNullOrEmpty(kw)
                && !qn.HoTen.Contains(kw, StringComparison.OrdinalIgnoreCase)
                && !qn.SoHieu.Contains(kw, StringComparison.OrdinalIgnoreCase))
                continue;
            if (cbFilter > 0 && qn.MaCapBac != cbFilter) continue;
            int curUnit = repo.DonViHienTaiCuaQuanNhan(qn.MaQuanNhan);
            if (allowedUnits != null && !allowedUnits.Contains(curUnit)) continue;
            filtered.Add(qn);
        }

        var pageRows = pagination.Slice(filtered);
        grid.Rows.Clear();
        foreach (var qn in pageRows)
        {
            var cb = repo.FindCapBac(qn.MaCapBac)?.TenCapBac ?? string.Empty;
            var cv = repo.FindChucVu(qn.MaChucVu)?.TenChucVu ?? string.Empty;
            int dvId = repo.DonViHienTaiCuaQuanNhan(qn.MaQuanNhan);
            string dvTxt = dvId > 0 ? repo.TenDonViDayDu(dvId) : "Chưa biên chế";

            int rIdx = DataGridViewHelper.AddRowWithTag(grid, qn.MaQuanNhan,
                false,
                qn.SoHieu,
                qn.HoTen,
                cb,
                cv,
                dvTxt,
                qn.HoatDong ? "Đang công tác" : "Đã chuyển/Nghỉ");

            grid.Rows[rIdx].Cells[6].Style.ForeColor = qn.HoatDong
                ? Color.FromArgb(21, 128, 61)
                : Color.FromArgb(107, 114, 128);
        }
        OnRowSelected();
    }

    private void OnRowSelected()
    {
        int qnId = DataGridViewHelper.GetSelectedTag<int>(grid);
        btnTransfer.Enabled = qnId > 0;
        gridHistory.Rows.Clear();
        if (qnId <= 0) return;

        var repo = MockRepository.Instance;
        foreach (var qt in repo.QuaTrinhDonVis.Where(q => q.MaQuanNhan == qnId).OrderByDescending(q => q.TuLuc))
        {
            string dvTxt = repo.TenDonViDayDu(qt.MaDonVi);
            DataGridViewHelper.AddRowWithTag(gridHistory, qt.MaDonVi,
                qt.TuLuc.ToString("dd/MM/yyyy"),
                qt.DenLuc?.ToString("dd/MM/yyyy") ?? "Hiện nay",
                dvTxt,
                qt.DenLuc == null ? "Đơn vị hiện tại" : "Đã điều chuyển");
        }
    }

    private void OnAddClick(object? sender, EventArgs e)
    {
        int dvFilter = ComboBoxHelper.GetValue(cmbDonVi, 0);
        using var dlg = new QuanNhanDialog(dvFilter > 0 ? dvFilter : null);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnTransferClick(object? sender, EventArgs e)
    {
        int qnId = DataGridViewHelper.GetSelectedTag<int>(grid);
        if (qnId <= 0) return;
        using var dlg = new DieuChuyenDialog(qnId);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }
}
