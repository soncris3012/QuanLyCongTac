using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class DanhGiaCaNhanPage : UserControl, IAppPage
{
    public DanhGiaCaNhanPage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã BC", 82, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Việc nhỏ", 200),
            new GridCol("Quân nhân", 170),
            new GridCol("Chế độ", 95, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Báo cáo gần nhất", 130),
            new GridCol("Đánh giá gần nhất", 145, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Mức đánh giá / Lý do", 220, true));

        DataGridViewHelper.StyleReadOnlySubGrid(gridHistory,
            new GridCol("Lần ĐG", 64, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Đơn vị ĐG", 140),
            new GridCol("Kết quả", 120, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Mức đánh giá", 110, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Lý do", 140),
            new GridCol("Nhận xét", 210, true),
            new GridCol("Người đánh giá", 140),
            new GridCol("Thời điểm", 115, false, DataGridViewContentAlignment.MiddleCenter));

        cmbQuanNhan.SelectedIndexChanged += OnFilterChanged;
        cmbTrangThai.SelectedIndexChanged += OnFilterChanged;

        RefreshData();
    }

    private void ConfigureToolbarButtons()
    {
        btnEvaluate.Height = 26;
        btnEvaluate.AutoSize = true;
        btnEvaluate.MinimumSize = Size.Empty;
        btnEvaluate.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnEvaluate, "star_eval");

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
        string prevSt = ComboBoxHelper.GetValue(cmbTrangThai, "ALL");

        RepoComboHelper.FillQuanNhan(cmbQuanNhan, includeAll: true, allLabel: "-- Tất cả quân nhân --", selectedId: prevQn);
        ComboBoxHelper.SetChoices(cmbTrangThai,
        [
            ("ALL", "-- Tất cả --"),
            ("UNRATED", "Chưa đánh giá"),
            ("DONE", "Hoàn thành"),
            ("FAIL", "Chưa hoàn thành")
        ], prevSt);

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
        string stFilter = ComboBoxHelper.GetValue(cmbTrangThai, "ALL");

        var latestList = new List<BaoCaoCaNhan>();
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
            var dg = repo.DanhGiaCaNhanMoiNhat(latest.MaBaoCaoCaNhan);
            if (stFilter == "UNRATED" && dg != null) continue;
            if (stFilter == "DONE" && dg is not { HoanThanh: true }) continue;
            if (stFilter == "FAIL" && dg is not { HoanThanh: false }) continue;
            latestList.Add(latest);
        }

        var pageRows = pagination.Slice(latestList);
        grid.Rows.Clear();
        foreach (var bc in pageRows)
        {
            var vn = repo.FindViecNho(bc.MaViecNho);
            var cv = vn != null ? repo.FindCongViec(vn.MaCongViec) : null;
            var qn = repo.FindQuanNhan(bc.MaQuanNhan);
            var cb = qn != null ? repo.FindCapBac(qn.MaCapBac) : null;
            var dg = repo.DanhGiaCaNhanMoiNhat(bc.MaBaoCaoCaNhan);

            string statusTxt = dg == null
                ? "Chưa đánh giá"
                : (dg.HoanThanh ? $"Hoàn thành (Lần {dg.LanDanhGia})" : $"Chưa HT (Lần {dg.LanDanhGia})");
            string detailTxt = dg == null
                ? string.Empty
                : (dg.HoanThanh
                    ? (dg.MaMuc.HasValue ? repo.FindMucDanhGia(dg.MaMuc.Value)?.TenMuc ?? string.Empty : dg.NhanXet)
                    : dg.LyDo);

            int rIdx = DataGridViewHelper.AddRowWithTag(grid, bc.MaBaoCaoCaNhan,
                false,
                $"BCN-{bc.MaBaoCaoCaNhan:D3}",
                vn != null ? $"VN-{vn.MaViecNho:D3} — {vn.TenViecNho}" : string.Empty,
                qn != null ? $"{cb?.TenCapBac} {qn.HoTen}".Trim() : string.Empty,
                DomainFormatters.FormatCheDoDanhGia(cv?.CheDoDanhGia ?? "XACNHAN"),
                $"Lần {bc.LanBaoCao}: {DomainFormatters.FormatKetQuaBaoCao(bc.KetQua)}",
                statusTxt,
                detailTxt);

            grid.Rows[rIdx].Cells[6].Style.ForeColor = dg == null
                ? Color.FromArgb(107, 114, 128)
                : (dg.HoanThanh ? Color.FromArgb(21, 128, 61) : Color.FromArgb(185, 28, 28));
        }
        OnRowSelected();
    }

    private void OnRowSelected()
    {
        long bcId = DataGridViewHelper.GetSelectedTag<long>(grid);
        var repo = MockRepository.Instance;

        gridHistory.Rows.Clear();
        btnEvaluate.Enabled = bcId > 0;
        if (bcId <= 0) return;

        foreach (var dg in repo.DanhGiaCaNhans.Where(d => d.MaBaoCaoCaNhan == bcId).OrderByDescending(d => d.LanDanhGia))
        {
            var dv = repo.FindDonVi(dg.MaDonViDanhGia);
            var muc = dg.MaMuc.HasValue ? repo.FindMucDanhGia(dg.MaMuc.Value)?.TenMuc ?? string.Empty : string.Empty;
            string nguoiDg = repo.TenNguoiDungTaiKhoan(dg.MaNguoiDanhGia);
            DataGridViewHelper.AddRowWithTag(gridHistory, dg.MaDanhGiaCaNhan,
                dg.LanDanhGia.ToString(),
                dv?.TenDonVi ?? string.Empty,
                dg.HoanThanh ? "Hoàn thành" : "Chưa hoàn thành",
                muc,
                dg.LyDo,
                dg.NhanXet,
                nguoiDg,
                dg.DanhGiaLuc.ToString("dd/MM/yyyy HH:mm"));
        }
    }

    private void OnEvaluateClick(object? sender, EventArgs e)
    {
        long bcId = DataGridViewHelper.GetSelectedTag<long>(grid);
        if (bcId <= 0) return;
        using var dlg = new DanhGiaDialog(isTapThe: false, bcId);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }
}
