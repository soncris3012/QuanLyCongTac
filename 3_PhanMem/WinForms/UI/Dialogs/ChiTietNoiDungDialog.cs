using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Theme;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Dialogs;

public sealed class ChiTietNoiDungDialog : Form
{
    private ChiTietNoiDungDialog(string title, string summaryText, string contentTitle, string contentBody, List<CongViec>? childTasks = null, List<LichSuDuyet>? history = null)
    {
        DialogUiHelper.StyleDialog(this, title, 760);
        int height = 270;
        if (childTasks != null) height += 195;
        if (history != null) height += 155;
        ClientSize = new Size(760, Math.Min(height, 640));

        var lblMeta = new Label
        {
            Location = new Point(16, 12),
            Size = new Size(728, 72),
            BackColor = Color.FromArgb(240, 247, 255),
            BorderStyle = BorderStyle.FixedSingle,
            Font = AppTheme.FontDefault,
            ForeColor = AppTheme.TextPrimary,
            Padding = new Padding(8, 6, 8, 6),
            Text = summaryText
        };

        var lblContent = new Label
        {
            Location = new Point(16, 92),
            Size = new Size(728, 20),
            Font = AppTheme.FontBold,
            ForeColor = AppTheme.HeaderNavy,
            Text = contentTitle
        };

        var txtContent = new TextBox
        {
            Location = new Point(16, 114),
            Size = new Size(728, childTasks == null && history == null ? 104 : 90),
            Multiline = true,
            ReadOnly = true,
            ScrollBars = ScrollBars.Vertical,
            BackColor = Color.FromArgb(248, 250, 252),
            Font = AppTheme.FontDefault,
            Text = string.IsNullOrWhiteSpace(contentBody) ? "(Chưa có mô tả nội dung chi tiết)" : contentBody
        };

        Controls.AddRange([lblMeta, lblContent, txtContent]);
        int nextY = txtContent.Bottom + 10;

        var repo = MockRepository.Instance;

        if (childTasks != null)
        {
            var lblTasks = new Label
            {
                Location = new Point(16, nextY),
                Size = new Size(728, 20),
                Font = AppTheme.FontBold,
                ForeColor = AppTheme.HeaderNavy,
                Text = $"Danh sách công việc thuộc kế hoạch ({childTasks.Count}):"
            };
            var gridTasks = new BufferedDataGridView
            {
                Location = new Point(16, nextY + 22),
                Size = new Size(728, 160)
            };
            DataGridViewHelper.StyleReadOnlySubGrid(gridTasks,
                new GridCol("Số CV", 86),
                new GridCol("Tên công việc", 170),
                new GridCol("Đơn vị QL", 120),
                new GridCol("Thời gian", 126, false, DataGridViewContentAlignment.MiddleCenter),
                new GridCol("Nội dung công việc", 200, true));

            foreach (var cv in childTasks)
            {
                gridTasks.Rows.Add(
                    cv.SoCongViec,
                    cv.TenCongViec,
                    repo.TenDonViDayDu(cv.MaDonViQuanLy),
                    $"{cv.BatDau:dd/MM HH:mm} - {cv.KetThuc:dd/MM HH:mm}",
                    cv.NoiDung);
            }

            Controls.AddRange([lblTasks, gridTasks]);
            nextY = gridTasks.Bottom + 10;
        }

        if (history != null)
        {
            var lblHist = new Label
            {
                Location = new Point(16, nextY),
                Size = new Size(728, 20),
                Font = AppTheme.FontBold,
                ForeColor = AppTheme.HeaderNavy,
                Text = $"Lịch sử xử lý hồ sơ ({history.Count} bước):"
            };
            var gridHist = new BufferedDataGridView
            {
                Location = new Point(16, nextY + 22),
                Size = new Size(728, 120)
            };
            DataGridViewHelper.StyleReadOnlySubGrid(gridHist,
                new GridCol("Bước", 48, false, DataGridViewContentAlignment.MiddleCenter),
                new GridCol("Thời điểm", 112, false, DataGridViewContentAlignment.MiddleCenter),
                new GridCol("Đơn vị xử lý", 130),
                new GridCol("Hành động", 104, false, DataGridViewContentAlignment.MiddleCenter),
                new GridCol("Ý kiến", 280, true));

            foreach (var s in history)
            {
                gridHist.Rows.Add(
                    s.SoBuoc,
                    s.ThoiDiem.ToString("dd/MM/yyyy HH:mm"),
                    repo.TenDonViDayDu(s.MaDonViXuLy),
                    DomainFormatters.FormatHanhDongDuyet(s.HanhDong),
                    s.YKien);
            }

            Controls.AddRange([lblHist, gridHist]);
            nextY = gridHist.Bottom + 10;
        }

        var btnClose = DialogUiHelper.CreateCancelButton("Đóng");
        btnClose.Location = new Point(656, nextY);
        btnClose.Size = new Size(88, 28);
        btnClose.DialogResult = DialogResult.OK;
        CancelButton = btnClose;
        Controls.Add(btnClose);
        ClientSize = new Size(760, btnClose.Bottom + 14);
    }

    public static void ShowKeHoach(IWin32Window owner, int maKeHoach)
    {
        var repo = MockRepository.Instance;
        var kh = repo.FindKeHoach(maKeHoach);
        if (kh == null) return;
        var st = repo.TrangThaiHoSoCuaKeHoach(maKeHoach);
        string meta =
            $"Số KH: {kh.SoKeHoach}   |   Trạng thái: {st.TenTrangThaiHienThi}\r\n" +
            $"Tên kế hoạch: {kh.TenKeHoach}\r\n" +
            $"Đơn vị lập: {repo.TenDonViDayDu(kh.MaDonViLap)}   |   Người lập: {repo.TenNguoiDungTaiKhoan(kh.MaNguoiLap)}\r\n" +
            $"Thời gian: {kh.BatDau:dd/MM/yyyy HH:mm} → {kh.KetThuc:dd/MM/yyyy HH:mm}";
        using var dlg = new ChiTietNoiDungDialog(
            $"Chi tiết kế hoạch — {kh.SoKeHoach}",
            meta,
            "Nội dung chi tiết kế hoạch:",
            kh.NoiDung,
            repo.CongViecsCuaKeHoach(maKeHoach));
        dlg.ShowDialog(owner);
    }

    public static void ShowCongViec(IWin32Window owner, int maCongViec)
    {
        var repo = MockRepository.Instance;
        var cv = repo.FindCongViec(maCongViec);
        if (cv == null) return;
        string khText = cv.MaKeHoach is int khId && repo.FindKeHoach(khId) is { } kh ? $"{kh.SoKeHoach} - {kh.TenKeHoach}" : "Độc lập";
        string meta =
            $"Số CV: {cv.SoCongViec}   |   Loại: {DomainFormatters.FormatLoaiCongViec(cv.Loai)}   |   Chế độ: {DomainFormatters.FormatCheDoDanhGia(cv.CheDoDanhGia)}\r\n" +
            $"Tên công việc: {cv.TenCongViec}\r\n" +
            $"Đơn vị QL: {repo.TenDonViDayDu(cv.MaDonViQuanLy)}   |   Kế hoạch: {khText}\r\n" +
            $"Thời gian: {cv.BatDau:dd/MM/yyyy HH:mm} → {cv.KetThuc:dd/MM/yyyy HH:mm}";
        using var dlg = new ChiTietNoiDungDialog(
            $"Chi tiết công việc — {cv.SoCongViec}",
            meta,
            "Nội dung chi tiết công việc:",
            cv.NoiDung);
        dlg.ShowDialog(owner);
    }

    public static void ShowHoSo(IWin32Window owner, long maHoSo)
    {
        var repo = MockRepository.Instance;
        var hs = repo.FindHoSoById(maHoSo);
        if (hs == null) return;
        var st = repo.TrangThaiHoSoCuaHoSo(maHoSo);
        var hist = repo.LichSuCuaHoSo(maHoSo);

        if (hs.MaKeHoach is int khId && repo.FindKeHoach(khId) is { } kh)
        {
            string meta =
                $"Hồ sơ: HS-{hs.MaHoSo:D4} (Kế hoạch {kh.SoKeHoach})   |   Trạng thái: {st.TenTrangThaiHienThi}\r\n" +
                $"Tên kế hoạch: {kh.TenKeHoach}\r\n" +
                $"Đơn vị lập: {repo.TenDonViDayDu(kh.MaDonViLap)}   |   Người trình: {repo.TenNguoiDungTaiKhoan(hs.MaNguoiTrinh)}\r\n" +
                $"Thời gian thực hiện: {kh.BatDau:dd/MM/yyyy HH:mm} → {kh.KetThuc:dd/MM/yyyy HH:mm}";
            using var dlg = new ChiTietNoiDungDialog(
                $"Nội dung hồ sơ phê duyệt — HS-{hs.MaHoSo:D4}",
                meta,
                "Nội dung chi tiết kế hoạch đề xuất:",
                kh.NoiDung,
                repo.CongViecsCuaKeHoach(kh.MaKeHoach),
                hist);
            dlg.ShowDialog(owner);
        }
        else if (hs.MaCongViec is int cvId && repo.FindCongViec(cvId) is { } cv)
        {
            string meta =
                $"Hồ sơ: HS-{hs.MaHoSo:D4} (Công việc đột xuất {cv.SoCongViec})   |   Trạng thái: {st.TenTrangThaiHienThi}\r\n" +
                $"Tên công việc: {cv.TenCongViec}\r\n" +
                $"Đơn vị QL: {repo.TenDonViDayDu(cv.MaDonViQuanLy)}   |   Người trình: {repo.TenNguoiDungTaiKhoan(hs.MaNguoiTrinh)}\r\n" +
                $"Thời gian thực hiện: {cv.BatDau:dd/MM/yyyy HH:mm} → {cv.KetThuc:dd/MM/yyyy HH:mm}";
            using var dlg = new ChiTietNoiDungDialog(
                $"Nội dung hồ sơ phê duyệt — HS-{hs.MaHoSo:D4}",
                meta,
                "Nội dung chi tiết công việc đột xuất:",
                cv.NoiDung,
                null,
                hist);
            dlg.ShowDialog(owner);
        }
    }
}
