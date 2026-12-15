using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class DonViDialog : Form
{
    private readonly DonVi? _editing;

    public DonViDialog(DonVi? editing = null, int? defaultParentId = null)
    {
        _editing = editing;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, editing == null ? "Thêm đơn vị" : "Cập nhật thông tin đơn vị", 450);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        ComboBoxHelper.SetChoices(cmbCap,
        [
            ("TIEUDOAN", "Tiểu đoàn"),
            ("DAIDOI", "Đại đội"),
            ("TRUNGDOI", "Trung đội"),
            ("LOPCN", "Lớp chuyên ngành"),
            ("TIEUDOI", "Tiểu đội")
        ], editing?.CapDonVi ?? "LOPCN");

        RepoComboHelper.FillNullableDonVi(cmbCha, "-- Không có (đơn vị gốc) --",
            editing != null ? editing.MaDonViCha : defaultParentId,
            editing?.MaDonVi);

        if (editing != null)
        {
            txtKyHieu.Text = editing.KyHieu;
            txtTen.Text = editing.TenDonVi;
            chkHoatDong.Checked = editing.HoatDong;
        }
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        var dv = new DonVi
        {
            MaDonVi = _editing?.MaDonVi ?? 0,
            KyHieu = txtKyHieu.Text.Trim(),
            TenDonVi = txtTen.Text.Trim(),
            CapDonVi = ComboBoxHelper.GetValue(cmbCap, "LOPCN"),
            MaDonViCha = ComboBoxHelper.GetValue<int?>(cmbCha, null),
            HoatDong = chkHoatDong.Checked
        };

        var res = _editing == null
            ? MockRepository.Instance.ThemDonVi(dv)
            : MockRepository.Instance.SuaDonVi(dv);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
