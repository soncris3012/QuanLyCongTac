using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class QuanNhanDialog : Form
{
    public QuanNhanDialog(int? defaultDonViId = null)
    {
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Thêm quân nhân mới", 470);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        RepoComboHelper.FillCapBac(cmbCapBac);
        RepoComboHelper.FillChucVu(cmbChucVu);
        RepoComboHelper.FillDonVi(cmbDonVi, includeAll: false, selectedId: defaultDonViId, activeOnly: true);
        dtpTuLuc.Value = MockRepository.Instance.SystemDate;
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        var qn = new QuanNhan
        {
            SoHieu = txtSoHieu.Text.Trim(),
            HoTen = txtHoTen.Text.Trim(),
            MaCapBac = ComboBoxHelper.GetValue(cmbCapBac, 1),
            MaChucVu = ComboBoxHelper.GetValue(cmbChucVu, 1),
            HoatDong = chkHoatDong.Checked
        };
        int dvId = ComboBoxHelper.GetValue(cmbDonVi, 1);
        var res = MockRepository.Instance.ThemQuanNhan(qn, dvId, dtpTuLuc.Value.Date);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
