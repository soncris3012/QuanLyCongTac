using System.Drawing;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Dialogs;

public static class DialogUiHelper
{
    public static void StyleDialog(Form form, string title, int width = 480)
    {
        form.Text = title;
        form.FormBorderStyle = FormBorderStyle.FixedDialog;
        form.MaximizeBox = false;
        form.MinimizeBox = false;
        form.ShowInTaskbar = false;
        form.StartPosition = FormStartPosition.CenterParent;
        form.BackColor = Color.White;
        form.Font = AppTheme.FontDefault;
        form.Width = width;
    }

    public static Button CreateSaveButton(string text = "Lưu")
    {
        var btn = ActionButtonFactory.CreateToolbarButton(text, "check_green", 28);
        btn.BackColor = Color.FromArgb(22, 104, 38);
        btn.ForeColor = Color.White;
        btn.FlatAppearance.BorderColor = Color.FromArgb(18, 86, 30);
        btn.FlatAppearance.MouseOverBackColor = Color.FromArgb(28, 128, 48);
        return btn;
    }

    public static Button CreateCancelButton(string text = "Đóng")
    {
        return ActionButtonFactory.CreateToolbarButton(text, null, 28);
    }

    public static void ShowResultError(IWin32Window owner, OpResult result, string title = "Kiểm tra nghiệp vụ")
    {
        MessageBox.Show(owner, result.Message, title, MessageBoxButtons.OK, MessageBoxIcon.Warning);
    }

    public static void Warn(IWin32Window owner, string message, string title = "Thông báo")
    {
        MessageBox.Show(owner, message, title, MessageBoxButtons.OK, MessageBoxIcon.Warning);
    }

    public static void Info(IWin32Window owner, string message, string title = "Thông báo")
    {
        MessageBox.Show(owner, message, title, MessageBoxButtons.OK, MessageBoxIcon.Information);
    }

    public static string FormatDtp => "dd/MM/yyyy HH:mm";
}
