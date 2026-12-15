using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class CapQuyenDialog : Form
{
    public CapQuyenDialog(int maTaiKhoan = 0)
    {
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Cấp quyền phạm vi đơn vị", 460);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        RepoComboHelper.FillTaiKhoan(cmbTaiKhoan, maTaiKhoan > 0 ? maTaiKhoan : null);
        RepoComboHelper.FillChucNang(cmbChucNang);
        RepoComboHelper.FillDonVi(cmbDonViPhamVi);
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        var cq = new CapQuyen
        {
            MaTaiKhoan = ComboBoxHelper.GetValue(cmbTaiKhoan, 0),
            MaChucNang = ComboBoxHelper.GetValue(cmbChucNang, string.Empty),
            MaDonViPhamVi = ComboBoxHelper.GetValue(cmbDonViPhamVi, 1),
            BaoGomCapDuoi = chkCapDuoi.Checked
        };
        var res = MockRepository.Instance.CapQuyen(cq);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
