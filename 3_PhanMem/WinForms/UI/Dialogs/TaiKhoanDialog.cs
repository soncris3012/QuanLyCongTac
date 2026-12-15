using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class TaiKhoanDialog : Form
{
    public TaiKhoanDialog()
    {
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Thêm tài khoản người dùng", 460);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);
        RepoComboHelper.FillQuanNhan(cmbQuanNhan);
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        int qnId = ComboBoxHelper.GetValue(cmbQuanNhan, 0);
        var res = MockRepository.Instance.ThemTaiKhoan(qnId, txtUsername.Text.Trim(), txtPassword.Text);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
