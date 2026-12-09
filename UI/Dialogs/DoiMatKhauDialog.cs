using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class DoiMatKhauDialog : Form
{
    public DoiMatKhauDialog()
    {
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Đổi mật khẩu tài khoản", 400);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        if (txtNew.Text != txtConfirm.Text)
        {
            DialogUiHelper.Warn(this, "Mật khẩu nhập lại chưa khớp.");
            return;
        }
        var res = MockRepository.Instance.DoiMatKhau(txtOld.Text, txtNew.Text);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogUiHelper.Info(this, res.Message);
        DialogResult = DialogResult.OK;
        Close();
    }
}
