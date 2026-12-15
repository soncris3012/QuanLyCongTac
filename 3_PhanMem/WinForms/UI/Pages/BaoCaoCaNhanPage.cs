using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class BaoCaoCaNhanPage : UserControl, IAppPage
{
    public BaoCaoCaNhanPage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã BC", 82, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Việc nhỏ", 210),
            new GridCol("Quân nhân", 175),
            new GridCol("Lần", 55, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Thời điểm thực tế", 120, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Kết quả", 125, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Nội dung", 240, true));

        DataGridViewHelper.StyleReadOnlySubGrid(gridHistory,
            new GridCol("Lần", 55, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Thời điểm thực tế", 120, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Kết quả", 125, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Lý do", 170),
            new GridCol("Nội dung", 240, true),
            new GridCol("Nhập lúc", 118, false, DataGridViewContentAlignment.MiddleCenter));

        cmbQuanNhan.SelectedIndexChanged += OnFilterChanged;
        cmbKetQua.SelectedIndexChanged += OnFilterChanged;

        RefreshData();
    }

    private void ConfigureToolbarButtons()
    {
        btnReport.Height = 26;
        btnReport.AutoSize = true;
        btnReport.MinimumSize = Size.Empty;
        btnReport.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnReport, "report_person");

        btnSearch.Height = 25;
        btnSearch.AutoSize = true;
        btnSearch.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        btnSearch.MinimumSize = Size.Empty;
        btnSearch.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnSearch, "search");
    }

    public void RefreshData()
    {
        int prevQn = ComboBoxHelper.GetValue(cmbQuanNhan, 0);
        string prevKq = ComboBoxHelper.GetValue(cmbKetQua, "ALL");

        RepoComboHelper.FillQuanNhan(cmbQuanNhan, includeAll: true, allLabel: "-- Tất cả quân nhân --", selectedId: prevQn);
        ComboBoxHelper.SetChoices(cmbKetQua,
        [
            ("ALL", "-- Tất cả --"),
            ("HOAN_THANH", "Hoàn thành"),
            ("DANG_LAM", "Đang thực hiện"),
            ("KHONG_HOAN_THANH", "Không hoàn thành")
        ], prevKq);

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
        int qnFilter = ComboBoxHelper.GetValue(cmbQuanNhan, 0);
        string kqFilter = ComboBoxHelper.GetValue(cmbKetQua, "ALL");

        var latestByPair = new List<BaoCaoCaNhan>();
        var grouped = repo.BaoCaoCaNhans
            .Where(b =>
            {
                var vn = repo.FindViecNho(b.MaViecNho);
                if (!(vn != null && repo.IsDonViVisible(vn.MaDonVi)) && !repo.IsQuanNhanVisible(b.MaQuanNhan)) return false;
                return qnFilter == 0 || b.MaQuanNhan == qnFilter;
            })
            .GroupBy(b => (b.MaViecNho, b.MaQuanNhan));
        foreach (var grp in grouped)
        {
            var latest = grp.OrderByDescending(x => x.LanBaoCao).FirstOrDefault();
            if (latest == null) continue;
            if (kqFilter != "ALL" && latest.KetQua != kqFilter) continue;
            latestByPair.Add(latest);
        }

        var pageRows = pagination.Slice(latestByPair);
        grid.Rows.Clear();
        foreach (var bc in pageRows)
        {
            var vn = repo.FindViecNho(bc.MaViecNho);
            var qn = repo.FindQuanNhan(bc.MaQuanNhan);
            var cb = qn != null ? repo.FindCapBac(qn.MaCapBac) : null;
            int rIdx = DataGridViewHelper.AddRowWithTag(grid, bc.MaBaoCaoCaNhan,
                false,
                $"BCN-{bc.MaBaoCaoCaNhan:D3}",
                vn != null ? $"VN-{vn.MaViecNho:D3} — {vn.TenViecNho}" : string.Empty,
                qn != null ? $"{cb?.TenCapBac} {qn.HoTen}".Trim() : string.Empty,
                $"Lần {bc.LanBaoCao}",
                bc.ThucTeLuc.ToString("dd/MM/yyyy HH:mm"),
                DomainFormatters.FormatKetQuaBaoCao(bc.KetQua),
                bc.NoiDung);

            grid.Rows[rIdx].Cells[6].Style.ForeColor = bc.KetQua switch
            {
                "HOAN_THANH" => Color.FromArgb(21, 128, 61),
                "KHONG_HOAN_THANH" => Color.FromArgb(185, 28, 28),
                _ => Color.FromArgb(29, 78, 216)
            };
        }
        OnRowSelected();
    }

    private void OnRowSelected()
    {
        long bcId = DataGridViewHelper.GetSelectedTag<long>(grid);
        var repo = MockRepository.Instance;
        var selected = repo.FindBaoCaoCaNhan(bcId);

        gridHistory.Rows.Clear();
        if (selected == null) return;

        foreach (var h in repo.BaoCaoCaNhans
            .Where(b => b.MaViecNho == selected.MaViecNho && b.MaQuanNhan == selected.MaQuanNhan)
            .OrderByDescending(b => b.LanBaoCao))
        {
            DataGridViewHelper.AddRowWithTag(gridHistory, h.MaBaoCaoCaNhan,
                h.LanBaoCao.ToString(),
                h.ThucTeLuc.ToString("dd/MM/yyyy HH:mm"),
                DomainFormatters.FormatKetQuaBaoCao(h.KetQua),
                h.LyDo,
                h.NoiDung,
                h.NhapLuc.ToString("dd/MM/yyyy HH:mm"));
        }
    }

    private void OnReportClick(object? sender, EventArgs e)
    {
        long bcId = DataGridViewHelper.GetSelectedTag<long>(grid);
        var selected = MockRepository.Instance.FindBaoCaoCaNhan(bcId);
        int qnFilter = ComboBoxHelper.GetValue(cmbQuanNhan, 0);
        using var dlg = new BaoCaoCaNhanDialog(selected?.MaViecNho, selected?.MaQuanNhan ?? (qnFilter > 0 ? qnFilter : null));
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }
}
