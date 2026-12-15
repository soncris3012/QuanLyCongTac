using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class NhanXetCaNhanDialog : Form
{
    private readonly long _maBaoCao;

    public NhanXetCaNhanDialog(long maBaoCao)
    {
        _maBaoCao = maBaoCao;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Thêm nhận xét cá nhân", 490);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        var bc = repo.FindBaoCaoTapThe(maBaoCao);
        var cv = bc != null ? repo.FindCongViec(bc.MaCongViec) : null;
        lblBaoCaoValue.Text = bc != null && cv != null ? $"BC-{bc.MaBaoCao} — {cv.TenCongViec}" : $"Báo cáo #{maBaoCao}";

        RepoComboHelper.FillQuanNhan(cmbQuanNhan, includeAll: false, filterDonViId: bc?.MaDonVi ?? 0, includeDescendants: true);
        ComboBoxHelper.SetChoices(cmbLoai,
        [
            ("TICHCUC", "Tích cực / Biểu dương"),
            ("CANRUTKINHNGHIEM", "Cần rút kinh nghiệm")
        ], "TICHCUC");
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        var res = MockRepository.Instance.ThemNhanXetCaNhan(
            _maBaoCao,
            ComboBoxHelper.GetValue(cmbQuanNhan, 0),
            ComboBoxHelper.GetValue(cmbLoai, "TICHCUC"),
            txtNoiDung.Text.Trim());

        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
