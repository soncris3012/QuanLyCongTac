using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class LichDinhKyPage : UserControl, IAppPage
{
    public LichDinhKyPage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã lịch", 86, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Tên mẫu", 190, true),
            new GridCol("Đơn vị", 180),
            new GridCol("Thứ", 90, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Giờ bắt đầu", 94, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Giờ kết thúc", 94, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Từ ngày", 96, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Đến ngày", 100, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Hoạt động", 132, false, DataGridViewContentAlignment.MiddleCenter));

        cmbDonVi.SelectedIndexChanged += OnFilterChanged;
        cmbHoatDong.SelectedIndexChanged += OnFilterChanged;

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
        Setup(btnGenerate, "generate");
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
        string prevHd = ComboBoxHelper.GetValue(cmbHoatDong, "ALL");

        RepoComboHelper.FillDonVi(cmbDonVi, includeAll: true, allLabel: "-- Tất cả --", selectedId: prevDv);
        ComboBoxHelper.SetChoices(cmbHoatDong,
        [
            ("ALL", "-- Tất cả --"),
            ("ACTIVE", "Đang hoạt động"),
            ("INACTIVE", "Ngừng hoạt động")
        ], prevHd);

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
        int dvFilter = ComboBoxHelper.GetValue(cmbDonVi, 0);
        string hdFilter = ComboBoxHelper.GetValue(cmbHoatDong, "ALL");

        var filtered = new List<LichDinhKy>();
        foreach (var l in repo.LichDinhKys)
        {
            if (!repo.IsDonViVisible(l.MaDonVi)) continue;
            if (dvFilter > 0 && l.MaDonVi != dvFilter) continue;
            if (hdFilter == "ACTIVE" && !l.HoatDong) continue;
            if (hdFilter == "INACTIVE" && l.HoatDong) continue;
            filtered.Add(l);
        }

        var pageRows = pagination.Slice(filtered);
        grid.Rows.Clear();
        foreach (var l in pageRows)
        {
            var mau = repo.FindMauCongViec(l.MaMau);
            var dv = repo.FindDonVi(l.MaDonVi);
            int rIdx = DataGridViewHelper.AddRowWithTag(grid, l.MaLich,
                false,
                $"LĐK-{l.MaLich:D3}",
                mau?.TenMau ?? $"Mẫu #{l.MaMau}",
                dv != null ? $"{dv.TenDonVi} ({dv.KyHieu})" : string.Empty,
                DomainFormatters.FormatThuTrongTuan(l.ThuTrongTuan),
                $"{l.GioBatDau:hh\\:mm}",
                $"{l.GioKetThuc:hh\\:mm}",
                l.TuNgay.ToString("dd/MM/yyyy"),
                l.DenNgay?.ToString("dd/MM/yyyy") ?? "Không giới hạn",
                l.HoatDong ? "Đang hoạt động" : "Ngừng hoạt động");

            grid.Rows[rIdx].Cells[9].Style.ForeColor = l.HoatDong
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
        using var dlg = new LichDinhKyDialog();
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnEditClick(object? sender, EventArgs e)
    {
        int id = DataGridViewHelper.GetSelectedTag<int>(grid);
        var lich = MockRepository.Instance.FindLichDinhKy(id);
        if (lich == null) return;
        using var dlg = new LichDinhKyDialog(lich);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnToggleClick(object? sender, EventArgs e)
    {
        int id = DataGridViewHelper.GetSelectedTag<int>(grid);
        if (id <= 0) return;
        var res = MockRepository.Instance.DaoTrangThaiLichDinhKy(id);
        if (!res.Ok) DialogUiHelper.ShowResultError(this, res);
        else RefreshGrid();
    }

    private void OnGenerateClick(object? sender, EventArgs e)
    {
        int dvFilter = ComboBoxHelper.GetValue(cmbDonVi, 0);
        using var dlg = new SinhLichDialog(dvFilter > 0 ? dvFilter : null);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }
}
