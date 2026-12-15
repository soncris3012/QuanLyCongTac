using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class ThamGiaThucTeDialog : Form
{
    private readonly long _maBaoCao;

    public ThamGiaThucTeDialog(long maBaoCao)
    {
        _maBaoCao = maBaoCao;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Ghi nhận quân số tham gia thực tế", 490);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        var bc = repo.FindBaoCaoTapThe(maBaoCao);
        var cv = bc != null ? repo.FindCongViec(bc.MaCongViec) : null;
        lblBaoCaoValue.Text = bc != null && cv != null
            ? $"BC-{bc.MaBaoCao} (Lần {bc.LanBaoCao}) — {cv.SoCongViec}"
            : $"Báo cáo #{maBaoCao}";

        RepoComboHelper.FillQuanNhan(cmbQuanNhan, includeAll: false, filterDonViId: bc?.MaDonVi ?? 0, includeDescendants: true);
        ComboBoxHelper.SetChoices(cmbTrangThai,
        [
            ("COMAT", "Có mặt"),
            ("VANG", "Vắng"),
            ("MIEN", "Miễn")
        ], "COMAT");
        OnStatusChanged(null, EventArgs.Empty);
    }

    private void OnStatusChanged(object? sender, EventArgs e)
    {
        string st = ComboBoxHelper.GetValue(cmbTrangThai, "COMAT");
        txtLyDo.Enabled = st != "COMAT";
        if (!txtLyDo.Enabled) txtLyDo.Clear();
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        var res = MockRepository.Instance.GhiNhanThamGiaThucTe(
            _maBaoCao,
            ComboBoxHelper.GetValue(cmbQuanNhan, 0),
            ComboBoxHelper.GetValue(cmbTrangThai, "COMAT"),
            txtLyDo.Text.Trim());

        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
