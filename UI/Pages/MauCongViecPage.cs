using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class MauCongViecPage : UserControl, IAppPage
{
    public MauCongViecPage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã mẫu", 92, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Tên mẫu", 200),
            new GridCol("Nội dung mẫu", 260, true),
            new GridCol("Xác nhận", 96, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Chất lượng", 96, false, DataGridViewContentAlignment.MiddleCenter));
        DataGridViewHelper.EnableGroupedHeader(grid, 4, 5, "Chế độ đánh giá");

        cmbCheDo.SelectedIndexChanged += OnFilterChanged;
        txtTen.KeyDown += (_, e) => { if (e.KeyCode == Keys.Enter) { e.SuppressKeyPress = true; OnFilterChanged(null, EventArgs.Empty); } };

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
        btnSearch.Height = 25;
        btnSearch.AutoSize = true;
        btnSearch.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        btnSearch.MinimumSize = Size.Empty;
        btnSearch.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnSearch, "search");
    }

    public void RefreshData()
    {
        string prev = ComboBoxHelper.GetValue(cmbCheDo, "ALL");
        ComboBoxHelper.SetChoices(cmbCheDo,
        [
            ("ALL", "-- Tất cả --"),
            ("XACNHAN", "Xác nhận"),
            ("CHATLUONG", "Chất lượng")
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
        string kw = txtTen.Text.Trim();
        string cheDoFilter = ComboBoxHelper.GetValue(cmbCheDo, "ALL");

        var filtered = new List<MauCongViec>();
        foreach (var m in repo.MauCongViecs)
        {
            if (!string.IsNullOrEmpty(kw)
                && !m.TenMau.Contains(kw, StringComparison.OrdinalIgnoreCase)
                && !$"MCV-{m.MaMau:D3}".Contains(kw, StringComparison.OrdinalIgnoreCase))
                continue;
            if (cheDoFilter != "ALL" && m.CheDoDanhGia != cheDoFilter) continue;
            filtered.Add(m);
        }

        var pageRows = pagination.Slice(filtered);
        grid.Rows.Clear();
        foreach (var m in pageRows)
        {
            bool isXacNhan = m.CheDoDanhGia == "XACNHAN";
            int rIdx = DataGridViewHelper.AddRowWithTag(grid, m.MaMau,
                false,
                $"MCV-{m.MaMau:D3}",
                m.TenMau,
                m.NoiDungMau,
                isXacNhan ? "☑" : "☐",
                !isXacNhan ? "☑" : "☐");

            grid.Rows[rIdx].Cells[4].Style.ForeColor = isXacNhan ? Color.FromArgb(29, 78, 216) : Color.FromArgb(148, 163, 184);
            grid.Rows[rIdx].Cells[5].Style.ForeColor = !isXacNhan ? Color.FromArgb(21, 128, 61) : Color.FromArgb(148, 163, 184);
        }
        UpdateActionStates();
    }

    private void UpdateActionStates()
    {
        bool hasSel = DataGridViewHelper.GetSelectedTag<int>(grid) > 0;
        btnEdit.Enabled = hasSel;
        btnDelete.Enabled = hasSel;
    }

    private void OnAddClick(object? sender, EventArgs e)
    {
        using var dlg = new MauCongViecDialog();
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnEditClick(object? sender, EventArgs e)
    {
        int id = DataGridViewHelper.GetSelectedTag<int>(grid);
        var mau = MockRepository.Instance.FindMauCongViec(id);
        if (mau == null) return;
        using var dlg = new MauCongViecDialog(mau);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnDeleteClick(object? sender, EventArgs e)
    {
        int id = DataGridViewHelper.GetSelectedTag<int>(grid);
        var mau = MockRepository.Instance.FindMauCongViec(id);
        if (mau == null) return;
        if (MessageBox.Show(this, $"Xóa mẫu công việc MCV-{mau.MaMau:D3} — {mau.TenMau}?", "Xác nhận xóa",
                MessageBoxButtons.YesNo, MessageBoxIcon.Question) != DialogResult.Yes) return;

        var res = MockRepository.Instance.XoaMauCongViec(id);
        if (!res.Ok) DialogUiHelper.ShowResultError(this, res);
        else RefreshGrid();
    }
}
