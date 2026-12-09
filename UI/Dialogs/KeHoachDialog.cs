using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class KeHoachDialog : Form
{
    private readonly KeHoach? _editing;
    private readonly (int MaCongViecGoc, int MaDonViNhan)? _trienKhaiTu;

    public KeHoachDialog(KeHoach? editing = null, (int MaCongViecGoc, int MaDonViNhan)? trienKhaiTu = null)
    {
        _editing = editing;
        _trienKhaiTu = trienKhaiTu;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, editing == null ? "Lập kế hoạch công tác" : "Sửa kế hoạch công tác", 500);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        RepoComboHelper.FillDonVi(cmbDonVi, includeAll: false,
            selectedId: editing?.MaDonViLap ?? trienKhaiTu?.MaDonViNhan ?? repo.CurrentDonViId,
            activeOnly: true);

        if (editing != null)
        {
            txtSo.Text = editing.SoKeHoach;
            txtTen.Text = editing.TenKeHoach;
            dtpBatDau.Value = editing.BatDau;
            dtpKetThuc.Value = editing.KetThuc;
            txtNoiDung.Text = editing.NoiDung;
            if (repo.IsKeHoachFrozen(editing.MaKeHoach))
            {
                btnSave.Enabled = false;
                Text += " (Đã trình hồ sơ — Chỉ xem)";
            }
        }
        else
        {
            txtSo.Text = repo.NextSoKeHoach();
            dtpBatDau.Value = repo.SystemDate;
            dtpKetThuc.Value = repo.SystemDate.AddDays(6);
        }
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        var kh = new KeHoach
        {
            MaKeHoach = _editing?.MaKeHoach ?? 0,
            SoKeHoach = txtSo.Text.Trim(),
            TenKeHoach = txtTen.Text.Trim(),
            MaDonViLap = ComboBoxHelper.GetValue(cmbDonVi, 1),
            BatDau = dtpBatDau.Value.Date,
            KetThuc = dtpKetThuc.Value.Date,
            NoiDung = txtNoiDung.Text.Trim()
        };

        var res = _editing == null
            ? MockRepository.Instance.ThemKeHoach(kh, _trienKhaiTu)
            : MockRepository.Instance.SuaKeHoach(kh);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
