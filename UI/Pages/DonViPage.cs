using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using QuanLyCongTac.UI.Theme;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class DonViPage : UserControl, IAppPage
{
    public DonViPage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Ký hiệu", 115),
            new GridCol("Cơ cấu đơn vị (3 cấp)", 260, true),
            new GridCol("Cấp đơn vị", 135, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Đơn vị trực thuộc", 170),
            new GridCol("Quân số", 80, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Trạng thái", 120, false, DataGridViewContentAlignment.MiddleCenter));

        cmbCap.SelectedIndexChanged += OnFilterChanged;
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
        Setup(btnEdit, "edit");
        Setup(btnToggle, "check_green");
        btnSearch.Height = 25;
        btnSearch.AutoSize = true;
        btnSearch.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        btnSearch.MinimumSize = Size.Empty;
        btnSearch.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnSearch, "search");
    }

    public void RefreshData()
    {
        string prev = ComboBoxHelper.GetValue(cmbCap, "ALL");
        ComboBoxHelper.SetChoices(cmbCap,
        [
            ("ALL", "-- Tất cả cấp --"),
            ("TIEUDOAN", "Tiểu đoàn"),
            ("DAIDOI", "Đại đội"),
            ("LOPCN", "Lớp chuyên ngành"),
            ("TRUNGDOI", "Trung đội"),
            ("TIEUDOI", "Tiểu đội")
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
        string kw = txtSearch.Text.Trim();
        string capFilter = ComboBoxHelper.GetValue(cmbCap, "ALL");

        var scope = repo.VisibleDonViIds();
        var scopedDvs = repo.DonVis.Where(d => scope.Contains(d.MaDonVi)).ToList();
        var ordered = new List<(DonVi Dv, int Depth)>();
        void TraverseNode(DonVi dv, int depth)
        {
            bool matchKw = string.IsNullOrEmpty(kw)
                || dv.TenDonVi.Contains(kw, StringComparison.OrdinalIgnoreCase)
                || dv.KyHieu.Contains(kw, StringComparison.OrdinalIgnoreCase);
            bool matchCap = capFilter == "ALL" || dv.CapDonVi == capFilter;
            if (matchKw && matchCap)
                ordered.Add((dv, depth));
            foreach (var child in scopedDvs.Where(d => d.MaDonViCha == dv.MaDonVi))
                TraverseNode(child, depth + 1);
        }
        foreach (var root in scopedDvs.Where(d => !d.MaDonViCha.HasValue || !scope.Contains(d.MaDonViCha.Value)))
            TraverseNode(root, 0);

        var pageRows = pagination.Slice(ordered);
        grid.Rows.Clear();
        foreach (var (dv, depth) in pageRows)
        {
            string indent = depth switch
            {
                0 => "▾ ",
                1 => "    ├─ ",
                _ => "          └─ "
            };
            var cha = dv.MaDonViCha.HasValue ? repo.FindDonVi(dv.MaDonViCha.Value) : null;
            int quanSo = repo.DemQuanSoDonVi(dv.MaDonVi, true);

            int rIdx = DataGridViewHelper.AddRowWithTag(grid, dv.MaDonVi,
                false,
                dv.KyHieu,
                $"{indent}{dv.TenDonVi}",
                DomainFormatters.FormatCapDonVi(dv.CapDonVi),
                cha?.TenDonVi ?? "-- Gốc --",
                quanSo.ToString(),
                dv.HoatDong ? "Hoạt động" : "Ngừng hoạt động");

            if (depth <= 1)
                grid.Rows[rIdx].Cells[2].Style.Font = AppTheme.FontBold;
            grid.Rows[rIdx].Cells[6].Style.ForeColor = dv.HoatDong
                ? Color.FromArgb(21, 128, 61)
                : Color.FromArgb(107, 114, 128);
        }
        UpdateActionStates();
    }

    private void UpdateActionStates()
    {
        bool hasSel = DataGridViewHelper.GetSelectedTag<int>(grid) > 0;
        btnEdit.Enabled = hasSel;
        btnToggle.Enabled = hasSel;
    }

    private void OnAddClick(object? sender, EventArgs e)
    {
        int selId = DataGridViewHelper.GetSelectedTag<int>(grid);
        using var dlg = new DonViDialog(null, selId > 0 ? selId : null);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnEditClick(object? sender, EventArgs e)
    {
        int id = DataGridViewHelper.GetSelectedTag<int>(grid);
        var dv = MockRepository.Instance.FindDonVi(id);
        if (dv == null) return;
        using var dlg = new DonViDialog(dv);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnToggleClick(object? sender, EventArgs e)
    {
        int id = DataGridViewHelper.GetSelectedTag<int>(grid);
        if (id <= 0) return;
        var res = MockRepository.Instance.DaoTrangThaiDonVi(id);
        if (!res.Ok) DialogUiHelper.ShowResultError(this, res);
        else RefreshGrid();
    }
}
