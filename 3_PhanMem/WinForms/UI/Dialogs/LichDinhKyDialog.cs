using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class LichDinhKyDialog : Form
{
    private readonly LichDinhKy? _editing;

    public LichDinhKyDialog(LichDinhKy? editing = null)
    {
        _editing = editing;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, editing == null ? "Thêm lịch định kỳ" : "Cập nhật lịch định kỳ", 490);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        RepoComboHelper.FillMauCongViec(cmbMau, editing?.MaMau);
        RepoComboHelper.FillDonVi(cmbDonVi, includeAll: false,
            selectedId: editing?.MaDonVi ?? repo.CurrentDonViId, activeOnly: true);

        ComboBoxHelper.SetChoices(cmbThu,
        [
            (1, "Thứ Hai"),
            (2, "Thứ Ba"),
            (3, "Thứ Tư"),
            (4, "Thứ Năm"),
            (5, "Thứ Sáu"),
            (6, "Thứ Bảy"),
            (7, "Chủ Nhật")
        ], editing?.ThuTrongTuan ?? 1);

        var today = repo.SystemDate.Date;
        if (editing != null)
        {
            dtpGioBatDau.Value = today.Add(editing.GioBatDau);
            dtpGioKetThuc.Value = today.Add(editing.GioKetThuc);
            dtpTuNgay.Value = editing.TuNgay;
            chkDenNgay.Checked = editing.DenNgay.HasValue;
            dtpDenNgay.Enabled = chkDenNgay.Checked;
            dtpDenNgay.Value = editing.DenNgay ?? today.AddMonths(1);
            chkHoatDong.Checked = editing.HoatDong;
        }
        else
        {
            dtpGioBatDau.Value = today.AddHours(16).AddMinutes(30);
            dtpGioKetThuc.Value = today.AddHours(17).AddMinutes(30);
            dtpTuNgay.Value = today;
            chkDenNgay.Checked = true;
            dtpDenNgay.Enabled = true;
            dtpDenNgay.Value = today.AddDays(21);
        }
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        var lich = new LichDinhKy
        {
            MaLich = _editing?.MaLich ?? 0,
            MaMau = ComboBoxHelper.GetValue(cmbMau, 1),
            MaDonVi = ComboBoxHelper.GetValue(cmbDonVi, 1),
            ThuTrongTuan = ComboBoxHelper.GetValue(cmbThu, 1),
            GioBatDau = dtpGioBatDau.Value.TimeOfDay,
            GioKetThuc = dtpGioKetThuc.Value.TimeOfDay,
            TuNgay = dtpTuNgay.Value.Date,
            DenNgay = chkDenNgay.Checked ? dtpDenNgay.Value.Date : null,
            HoatDong = chkHoatDong.Checked
        };

        var res = _editing == null
            ? MockRepository.Instance.ThemLichDinhKy(lich)
            : MockRepository.Instance.SuaLichDinhKy(lich);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
