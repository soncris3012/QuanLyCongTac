using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class DanhGiaTapThePage : UserControl, IAppPage
{
    public DanhGiaTapThePage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã BC", 80, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Công việc", 200),
            new GridCol("Đơn vị", 145),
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

        cmbCongViec.SelectedIndexChanged += OnFilterChanged;
        cmbDonVi.SelectedIndexChanged += OnFilterChanged;

        RefreshData();
    }

    private void ConfigureToolbarButtons()
    {
        btnEvaluate.Height = 26;
        btnEvaluate.AutoSize = true;
        btnEvaluate.MinimumSize = Size.Empty;
        btnEvaluate.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnEvaluate, "check_green");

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

        var latestList = new List<BaoCaoTapThe>();
        var grouped = repo.BaoCaoTapThes
            .Where(b =>
            {
                var cv = repo.FindCongViec(b.MaCongViec);
                if (!repo.IsDonViVisible(b.MaDonVi) && !(cv != null && repo.IsDonViVisible(cv.MaDonViQuanLy))) return false;
                return (cvFilter == 0 || b.MaCongViec == cvFilter) && (dvFilter == 0 || b.MaDonVi == dvFilter);
            })
            .GroupBy(b => (b.MaCongViec, b.MaDonVi));
        foreach (var grp in grouped)
        {
            var latest = grp.OrderByDescending(x => x.LanBaoCao).FirstOrDefault();
            if (latest != null) latestList.Add(latest);
        }

        var pageRows = pagination.Slice(latestList);
        grid.Rows.Clear();
        foreach (var bc in pageRows)
        {
            var cv = repo.FindCongViec(bc.MaCongViec);
            var dv = repo.FindDonVi(bc.MaDonVi);
            var dg = repo.DanhGiaTapTheMoiNhat(bc.MaBaoCao);
            string statusTxt = dg == null
                ? "Chưa đánh giá"
                : (dg.HoanThanh ? $"Hoàn thành (Lần {dg.LanDanhGia})" : $"Chưa HT (Lần {dg.LanDanhGia})");
            string detailTxt = dg == null
                ? string.Empty
                : (dg.HoanThanh
                    ? (dg.MaMuc.HasValue ? repo.FindMucDanhGia(dg.MaMuc.Value)?.TenMuc ?? string.Empty : dg.NhanXet)
                    : dg.LyDo);

            int rIdx = DataGridViewHelper.AddRowWithTag(grid, bc.MaBaoCao,
                false,
                $"BC-{bc.MaBaoCao:D4}",
                cv != null ? $"{cv.SoCongViec} — {cv.TenCongViec}" : string.Empty,
                dv?.TenDonVi ?? string.Empty,
                DomainFormatters.FormatCheDoDanhGia(cv?.CheDoDanhGia ?? string.Empty),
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

        foreach (var dg in repo.DanhGiaTapThes.Where(d => d.MaBaoCao == bcId).OrderByDescending(d => d.LanDanhGia))
        {
            var dv = repo.FindDonVi(dg.MaDonViDanhGia);
            var muc = dg.MaMuc.HasValue ? repo.FindMucDanhGia(dg.MaMuc.Value)?.TenMuc ?? string.Empty : string.Empty;
            string nguoiDg = repo.TenNguoiDungTaiKhoan(dg.MaNguoiDanhGia);
            DataGridViewHelper.AddRowWithTag(gridHistory, dg.MaDanhGia,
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
        using var dlg = new DanhGiaDialog(isTapThe: true, bcId);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }
}
