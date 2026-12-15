using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class MauCongViecDialog : Form
{
    private readonly MauCongViec? _editing;

    public MauCongViecDialog(MauCongViec? editing = null)
    {
        _editing = editing;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, editing == null ? "Thêm mẫu công việc" : "Sửa mẫu công việc", 560);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        if (editing != null)
        {
            txtTen.Text = editing.TenMau;
            txtNoiDung.Text = editing.NoiDungMau;
            rdoChatLuong.Checked = editing.CheDoDanhGia == "CHATLUONG";
            rdoXacNhan.Checked = !rdoChatLuong.Checked;
        }
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        var mau = new MauCongViec
        {
            MaMau = _editing?.MaMau ?? 0,
            TenMau = txtTen.Text.Trim(),
            NoiDungMau = txtNoiDung.Text.Trim(),
            CheDoDanhGia = rdoChatLuong.Checked ? "CHATLUONG" : "XACNHAN"
        };

        var res = _editing == null
            ? MockRepository.Instance.ThemMauCongViec(mau)
            : MockRepository.Instance.SuaMauCongViec(mau);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
