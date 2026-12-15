using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class SinhLichDialog : Form
{
    public int CreatedCount { get; private set; }

    public SinhLichDialog(int? defaultDonViId = null)
    {
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Sinh công việc định kỳ", 460);
        ActionButtonFactory.StyleToolbarButton(btnGenerate, "generate");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var today = MockRepository.Instance.SystemDate.Date;
        dtpTuNgay.Value = today;
        dtpDenNgay.Value = today.AddDays(6);
        RepoComboHelper.FillDonVi(cmbDonVi, includeAll: true, allLabel: "-- Tất cả đơn vị --", selectedId: defaultDonViId);
    }

    private void OnGenerateClick(object? sender, EventArgs e)
    {
        int dvVal = ComboBoxHelper.GetValue(cmbDonVi, 0);
        var res = MockRepository.Instance.SinhCongViecDinhKy(
            dtpTuNgay.Value.Date,
            dtpDenNgay.Value.Date,
            dvVal > 0 ? dvVal : null,
            chkTuDongGiao.Checked,
            out int count);

        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }

        CreatedCount = count;
        DialogUiHelper.Info(this, res.Message, "Sinh công việc định kỳ");
        DialogResult = DialogResult.OK;
        Close();
    }
}
