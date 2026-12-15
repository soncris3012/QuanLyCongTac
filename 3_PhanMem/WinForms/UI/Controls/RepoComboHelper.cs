using QuanLyCongTac.Data;
using QuanLyCongTac.Models;

namespace QuanLyCongTac.UI.Controls;

public static class RepoComboHelper
{
    public static void FillDonVi(ComboBox combo, bool includeAll = false, string allLabel = "-- Tất cả --",
        int? selectedId = null, bool activeOnly = false, bool topTwoLevelsOnly = false, bool scoped = true)
    {
        var repo = MockRepository.Instance;
        var scope = scoped ? repo.VisibleDonViIds() : null;
        var items = new List<(int Value, string Display)>();
        if (includeAll)
            items.Add((0, allLabel));

        foreach (var dv in repo.DonVis)
        {
            if (activeOnly && !dv.HoatDong) continue;
            if (scope != null && !scope.Contains(dv.MaDonVi)) continue;
            if (topTwoLevelsOnly && dv.CapDonVi != "TIEUDOAN" && dv.CapDonVi != "DAIDOI") continue;
            string prefix = dv.CapDonVi switch
            {
                "TIEUDOAN" => string.Empty,
                "DAIDOI" => "  • ",
                _ => "      ◦ "
            };
            items.Add((dv.MaDonVi, $"{prefix}{dv.TenDonVi} ({dv.KyHieu})"));
        }

        ComboBoxHelper.SetChoices(combo, items, selectedId ?? (items.Count > 0 ? items[0].Value : 0));
    }

    public static void FillNullableDonVi(ComboBox combo, string noneLabel = "-- Tất cả --", int? selectedId = null,
        int? excludeId = null, bool scoped = true)
    {
        var repo = MockRepository.Instance;
        var scope = scoped ? repo.VisibleDonViIds() : null;
        var items = new List<(int? Value, string Display)> { (null, noneLabel) };
        foreach (var dv in repo.DonVis)
        {
            if (excludeId.HasValue && dv.MaDonVi == excludeId.Value) continue;
            if (scope != null && !scope.Contains(dv.MaDonVi)) continue;
            items.Add((dv.MaDonVi, $"{dv.TenDonVi} ({dv.KyHieu})"));
        }
        ComboBoxHelper.SetChoices(combo, items, selectedId);
    }

    public static void FillQuanNhan(ComboBox combo, bool includeAll = false, string allLabel = "-- Tất cả --",
        int selectedId = 0, int filterDonViId = 0, bool includeDescendants = true)
    {
        var repo = MockRepository.Instance;
        var allowedUnits = filterDonViId > 0
            ? repo.LayConChauDonVi(filterDonViId, includeDescendants).ToHashSet()
            : repo.VisibleDonViIds();

        var items = new List<(int Value, string Display)>();
        if (includeAll)
            items.Add((0, allLabel));

        foreach (var qn in repo.QuanNhans.Where(q => q.HoatDong))
        {
            int dvId = repo.DonViHienTaiCuaQuanNhan(qn.MaQuanNhan);
            if (!allowedUnits.Contains(dvId)) continue;
            var cb = repo.FindCapBac(qn.MaCapBac)?.TenCapBac ?? string.Empty;
            var dv = repo.FindDonVi(dvId)?.KyHieu ?? string.Empty;
            items.Add((qn.MaQuanNhan, $"{qn.SoHieu} - {cb} {qn.HoTen} ({dv})"));
        }

        ComboBoxHelper.SetChoices(combo, items, selectedId);
    }

    public static void FillKeHoach(ComboBox combo, bool includeAll = false, string allLabel = "-- Tất cả --", int? selectedId = null)
    {
        var repo = MockRepository.Instance;
        var items = new List<(int Value, string Display)>();
        if (includeAll)
            items.Add((0, allLabel));
        foreach (var kh in repo.KeHoachs)
        {
            if (!repo.IsKeHoachVisible(kh)) continue;
            items.Add((kh.MaKeHoach, $"{kh.SoKeHoach} - {kh.TenKeHoach}"));
        }
        ComboBoxHelper.SetChoices(combo, items, selectedId ?? (items.Count > 0 ? items[0].Value : 0));
    }

    public static void FillCongViec(ComboBox combo, bool includeAll = false, string allLabel = "-- Tất cả --", int? selectedId = null)
    {
        var repo = MockRepository.Instance;
        var items = new List<(int Value, string Display)>();
        if (includeAll)
            items.Add((0, allLabel));
        foreach (var cv in repo.CongViecs)
        {
            if (!repo.IsCongViecVisible(cv)) continue;
            items.Add((cv.MaCongViec, $"{cv.SoCongViec} - {cv.TenCongViec}"));
        }
        ComboBoxHelper.SetChoices(combo, items, selectedId ?? (items.Count > 0 ? items[0].Value : 0));
    }

    public static void FillMauCongViec(ComboBox combo, int? selectedId = null)
    {
        var repo = MockRepository.Instance;
        var items = repo.MauCongViecs
            .Select(m => (m.MaMau, $"MCV-{m.MaMau:D3} - {m.TenMau} ({DomainFormatters.FormatCheDoDanhGia(m.CheDoDanhGia)})"))
            .ToList();
        ComboBoxHelper.SetChoices(combo, items, selectedId ?? (items.Count > 0 ? items[0].MaMau : 0));
    }

    public static void FillCapBac(ComboBox combo, int? selectedId = null)
    {
        var items = MockRepository.Instance.CapBacs.Select(c => (c.MaCapBac, c.TenCapBac)).ToList();
        ComboBoxHelper.SetChoices(combo, items, selectedId ?? (items.Count > 0 ? items[0].MaCapBac : 0));
    }

    public static void FillChucVu(ComboBox combo, int? selectedId = null)
    {
        var items = MockRepository.Instance.ChucVus.Select(c => (c.MaChucVu, c.TenChucVu)).ToList();
        ComboBoxHelper.SetChoices(combo, items, selectedId ?? (items.Count > 0 ? items[0].MaChucVu : 0));
    }

    public static void FillMucDanhGia(ComboBox combo, int? selectedId = null)
    {
        var items = MockRepository.Instance.MucDanhGias.Select(m => (m.MaMuc, m.TenMuc)).ToList();
        ComboBoxHelper.SetChoices(combo, items, selectedId ?? (items.Count > 0 ? items[0].MaMuc : 0));
    }

    public static void FillTaiKhoan(ComboBox combo, int? selectedId = null)
    {
        var repo = MockRepository.Instance;
        var items = repo.TaiKhoans.Select(t => (t.MaTaiKhoan, $"{t.TenDangNhap} ({repo.TenNguoiDungTaiKhoan(t.MaTaiKhoan)})")).ToList();
        ComboBoxHelper.SetChoices(combo, items, selectedId ?? (items.Count > 0 ? items[0].MaTaiKhoan : 0));
    }

    public static void FillChucNang(ComboBox combo, string? selectedCode = null)
    {
        var items = MockRepository.Instance.ChucNangs.Select(c => (c.MaChucNang, $"{c.MaChucNang} - {c.TenChucNang}")).ToList();
        ComboBoxHelper.SetChoices(combo, items, selectedCode ?? (items.Count > 0 ? items[0].MaChucNang : string.Empty));
    }
}
