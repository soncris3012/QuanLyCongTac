using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class SaoLuuPage : UserControl, IAppPage
{
    public SaoLuuPage()
    {
        InitializeComponent();
        btnBackup.Height = 26;
        btnBackup.AutoSize = true;
        btnBackup.MinimumSize = Size.Empty;
        btnBackup.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnBackup, "backup");

        btnSearch.Height = 25;
        btnSearch.AutoSize = true;
        btnSearch.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        btnSearch.MinimumSize = Size.Empty;
        btnSearch.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnSearch, "search");

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã lần", 76, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Loại", 90, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Bắt đầu", 122, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Kết thúc", 122, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Trạng thái", 110, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Vị trí tệp sao lưu", 250, true),
            new GridCol("Mã kiểm tra", 140));

        cmbLoai.SelectedIndexChanged += OnFilterChanged;
        RefreshData();
    }

    public void RefreshData()
    {
        string prev = ComboBoxHelper.GetValue(cmbLoai, "ALL");
        ComboBoxHelper.SetChoices(cmbLoai,
        [
            ("ALL", "-- Tất cả --"),
            ("FULL", "FULL"),
            ("DIFF", "DIFF"),
            ("LOG", "LOG"),
            ("RESTORE", "RESTORE")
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
        bool canBackup = repo.CoQuyen(repo.CurrentTaiKhoanId, "QUAN_TRI_SAO_LUU", repo.CurrentDonViId);
        btnBackup.Enabled = canBackup;
        string loai = ComboBoxHelper.GetValue(cmbLoai, "ALL");

        var filtered = canBackup
            ? repo.LichSuSaoLuus.Where(s => loai == "ALL" || s.Loai == loai).ToList()
            : new List<LichSuSaoLuu>();

        var pageRows = pagination.Slice(filtered);
        grid.Rows.Clear();
        foreach (var sl in pageRows)
        {
            string stTxt = sl.ThanhCong switch
            {
                true => "Thành công",
                false => "Thất bại",
                null => "Đang chạy"
            };
            int rIdx = DataGridViewHelper.AddRowWithTag(grid, sl.MaLan,
                false,
                $"SL-{sl.MaLan:D3}",
                sl.Loai,
                sl.BatDau.ToString("dd/MM/yyyy HH:mm:ss"),
                sl.KetThuc?.ToString("dd/MM/yyyy HH:mm:ss") ?? string.Empty,
                stTxt,
                sl.ViTriTep,
                sl.MaKiemTra);

            grid.Rows[rIdx].Cells[5].Style.ForeColor = sl.ThanhCong == true
                ? Color.FromArgb(21, 128, 61)
                : Color.FromArgb(185, 28, 28);
        }
    }

    private void OnBackupClick(object? sender, EventArgs e)
    {
        using var dlg = new SaoLuuDialog();
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }
}
