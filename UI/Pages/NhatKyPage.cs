using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class NhatKyPage : UserControl, IAppPage
{
    public NhatKyPage()
    {
        InitializeComponent();
        btnRefresh.Height = 26;
        btnRefresh.AutoSize = true;
        btnRefresh.MinimumSize = Size.Empty;
        btnRefresh.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnRefresh, "log");

        btnSearch.Height = 25;
        btnSearch.AutoSize = true;
        btnSearch.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        btnSearch.MinimumSize = Size.Empty;
        btnSearch.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnSearch, "search");

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã NK", 76, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Thời điểm", 122, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Tài khoản", 160),
            new GridCol("Loại thao tác", 145),
            new GridCol("Đối tượng", 120),
            new GridCol("Chi tiết thao tác", 280, true));

        cmbTaiKhoan.SelectedIndexChanged += OnFilterChanged;
        txtSearch.KeyDown += (_, e) => { if (e.KeyCode == Keys.Enter) { e.SuppressKeyPress = true; OnFilterChanged(null, EventArgs.Empty); } };

        RefreshData();
    }

    public void RefreshData()
    {
        var repo = MockRepository.Instance;
        int prev = ComboBoxHelper.GetValue(cmbTaiKhoan, 0);
        var items = new List<(int Value, string Display)> { (0, "-- Tất cả tài khoản --") };
        items.AddRange(repo.TaiKhoans
            .Where(t => repo.IsTaiKhoanVisible(t))
            .Select(t => (t.MaTaiKhoan, $"{t.TenDangNhap} ({repo.TenNguoiDungTaiKhoan(t.MaTaiKhoan)})")));
        ComboBoxHelper.SetChoices(cmbTaiKhoan, items, prev);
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
        int tkFilter = ComboBoxHelper.GetValue(cmbTaiKhoan, 0);
        string kw = txtSearch.Text.Trim();

        var filtered = new List<NhatKyThaoTac>();
        foreach (var nk in repo.NhatKys)
        {
            if (nk.MaTaiKhoan is int nkTk && repo.FindTaiKhoan(nkTk) is { } tkObj && !repo.IsTaiKhoanVisible(tkObj)) continue;
            if (tkFilter > 0 && nk.MaTaiKhoan != tkFilter) continue;
            if (!string.IsNullOrEmpty(kw)
                && !nk.LoaiThaoTac.Contains(kw, StringComparison.OrdinalIgnoreCase)
                && !nk.ChiTiet.Contains(kw, StringComparison.OrdinalIgnoreCase)
                && !nk.DoiTuong.Contains(kw, StringComparison.OrdinalIgnoreCase))
                continue;
            filtered.Add(nk);
        }

        var pageRows = pagination.Slice(filtered);
        grid.Rows.Clear();
        foreach (var nk in pageRows)
        {
            string tkName = nk.MaTaiKhoan.HasValue
                ? repo.FindTaiKhoan(nk.MaTaiKhoan.Value)?.TenDangNhap ?? string.Empty
                : "Hệ thống";
            DataGridViewHelper.AddRowWithTag(grid, nk.MaNhatKy,
                false,
                $"NK-{nk.MaNhatKy:D4}",
                nk.ThoiDiem.ToString("dd/MM/yyyy HH:mm:ss"),
                tkName,
                nk.LoaiThaoTac,
                $"{nk.DoiTuong} #{nk.MaDoiTuong}",
                nk.ChiTiet);
        }
    }
}
