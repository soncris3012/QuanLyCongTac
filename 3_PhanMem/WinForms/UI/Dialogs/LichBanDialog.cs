using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class LichBanDialog : Form
{
    public LichBanDialog(int? defaultQuanNhanId = null)
    {
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Khai báo lịch bận quân nhân", 490);
        ActionButtonFactory.StyleToolbarButton(btnSave, "clock_busy");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        RepoComboHelper.FillQuanNhan(cmbQuanNhan, includeAll: false, selectedId: defaultQuanNhanId ?? 0);
        ComboBoxHelper.SetChoices(cmbLoaiBan,
        [
            ("CUNG", "Bận cứng (Chặn phân công cùng khung giờ)"),
            ("MEM", "Bận mềm (Cảnh báo xác nhận khi phân công)")
        ], "CUNG");
        dtpBatDau.Value = repo.SystemDate.Date.AddHours(7.5);
        dtpKetThuc.Value = repo.SystemDate.Date.AddHours(11.5);
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        var lb = new LichBan
        {
            MaQuanNhan = ComboBoxHelper.GetValue(cmbQuanNhan, 0),
            LoaiBan = ComboBoxHelper.GetValue(cmbLoaiBan, "CUNG"),
            BatDau = dtpBatDau.Value,
            KetThuc = dtpKetThuc.Value,
            LyDo = txtLyDo.Text.Trim()
        };

        var res = MockRepository.Instance.ThemLichBan(lb);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
