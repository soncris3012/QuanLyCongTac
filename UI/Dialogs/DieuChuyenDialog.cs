using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class DieuChuyenDialog : Form
{
    private readonly int _maQuanNhan;

    public DieuChuyenDialog(int maQuanNhan)
    {
        _maQuanNhan = maQuanNhan;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Điều chuyển đơn vị công tác", 460);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        var qn = repo.FindQuanNhan(maQuanNhan);
        int curUnitId = repo.DonViHienTaiCuaQuanNhan(maQuanNhan);
        lblPersonValue.Text = qn != null ? $"{qn.SoHieu} — {qn.HoTen}" : string.Empty;
        lblCurrentUnitValue.Text = curUnitId > 0 ? repo.TenDonViDayDu(curUnitId) : "Chưa biên chế";
        RepoComboHelper.FillDonVi(cmbNewUnit, includeAll: false, selectedId: null, activeOnly: true);
        dtpThoiDiem.Value = repo.SystemDate.Date.AddHours(8);
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        int newUnitId = ComboBoxHelper.GetValue(cmbNewUnit, 0);
        var res = MockRepository.Instance.DieuChuyenQuanNhan(_maQuanNhan, newUnitId, dtpThoiDiem.Value);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
