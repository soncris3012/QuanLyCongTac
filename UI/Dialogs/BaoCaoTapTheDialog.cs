using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class BaoCaoTapTheDialog : Form
{
    public BaoCaoTapTheDialog(int? defaultCongViecId = null, int? defaultDonViId = null)
    {
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Nộp báo cáo tập thể (Bổ sung lần mới)", 520);
        ActionButtonFactory.StyleToolbarButton(btnSave, "report_group");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        RepoComboHelper.FillCongViec(cmbCongViec, includeAll: false, selectedId: defaultCongViecId);
        RepoComboHelper.FillDonVi(cmbDonVi, includeAll: false, selectedId: defaultDonViId ?? repo.CurrentDonViId, activeOnly: true);
        ComboBoxHelper.SetChoices(cmbKetQua,
        [
            ("HOAN_THANH", "Hoàn thành"),
            ("DANG_LAM", "Đang thực hiện"),
            ("KHONG_HOAN_THANH", "Không hoàn thành")
        ], "HOAN_THANH");

        dtpThucTeLuc.Value = repo.SystemDate.Date.AddHours(17);
        UpdateNextLan();
        OnKetQuaChanged(null, EventArgs.Empty);
    }

    private void OnSelectionChanged(object? sender, EventArgs e) => UpdateNextLan();

    private void OnKetQuaChanged(object? sender, EventArgs e)
    {
        string kq = ComboBoxHelper.GetValue(cmbKetQua, "HOAN_THANH");
        txtLyDo.Enabled = kq == "KHONG_HOAN_THANH";
        if (!txtLyDo.Enabled) txtLyDo.Clear();
    }

    private void UpdateNextLan()
    {
        int cvId = ComboBoxHelper.GetValue(cmbCongViec, 0);
        int dvId = ComboBoxHelper.GetValue(cmbDonVi, 0);
        var latest = MockRepository.Instance.BaoCaoTapTheMoiNhat(cvId, dvId);
        int next = (latest?.LanBaoCao ?? 0) + 1;
        lblNextLanValue.Text = $"Lần {next} (Append-only — giữ nguyên lịch sử các lần trước)";
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        var res = MockRepository.Instance.NopBaoCaoTapThe(
            ComboBoxHelper.GetValue(cmbCongViec, 0),
            ComboBoxHelper.GetValue(cmbDonVi, 1),
            dtpThucTeLuc.Value,
            ComboBoxHelper.GetValue(cmbKetQua, "HOAN_THANH"),
            txtLyDo.Text.Trim(),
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
