using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class SaoLuuDialog : Form
{
    public SaoLuuDialog()
    {
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Ghi nhận sao lưu / phục hồi", 480);
        ActionButtonFactory.StyleToolbarButton(btnSave, "backup");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        ComboBoxHelper.SetChoices(cmbLoai,
        [
            ("FULL", "FULL — Sao lưu toàn bộ"),
            ("DIFF", "DIFF — Sao lưu khác biệt"),
            ("LOG", "LOG — Sao lưu nhật ký giao dịch"),
            ("RESTORE", "RESTORE — Phục hồi dữ liệu")
        ], "FULL");

        var stamp = MockRepository.Instance.SystemDate.ToString("yyyyMMdd_1700");
        txtViTriTep.Text = $@"D:\Backup\QLYCONGTAC\QLYCONGTAC_{stamp}.bak";
        txtMaKiemTra.Text = $"SHA256:{Guid.NewGuid().ToString("N")[..12].ToUpperInvariant()}";
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        var batDau = DateTime.Now;
        var ketThuc = batDau.AddSeconds(4);
        var res = MockRepository.Instance.GhiNhanSaoLuu(
            ComboBoxHelper.GetValue(cmbLoai, "FULL"),
            batDau,
            ketThuc,
            chkThanhCong.Checked,
            txtViTriTep.Text.Trim(),
            txtMaKiemTra.Text.Trim());
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
