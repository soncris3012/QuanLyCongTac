using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class TrinhHoSoDialog : Form
{
    private readonly int? _maKeHoach;
    private readonly int? _maCongViec;

    public TrinhHoSoDialog(int? maKeHoach, int? maCongViec)
    {
        _maKeHoach = maKeHoach;
        _maCongViec = maCongViec;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Trình hồ sơ đề xuất", 460);
        ActionButtonFactory.StyleToolbarButton(btnSubmit, "send");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        int? defaultReceiver = 1;
        if (maKeHoach.HasValue)
        {
            var kh = repo.FindKeHoach(maKeHoach.Value);
            lblTargetValue.Text = kh != null ? $"Kế hoạch: {kh.SoKeHoach} — {kh.TenKeHoach}" : $"Kế hoạch #{maKeHoach}";
            var dv = kh != null ? repo.FindDonVi(kh.MaDonViLap) : null;
            defaultReceiver = dv?.MaDonViCha ?? kh?.MaDonViLap ?? 1;
        }
        else if (maCongViec.HasValue)
        {
            var cv = repo.FindCongViec(maCongViec.Value);
            lblTargetValue.Text = cv != null ? $"Công việc: {cv.SoCongViec} — {cv.TenCongViec}" : $"Công việc #{maCongViec}";
            var dv = cv != null ? repo.FindDonVi(cv.MaDonViQuanLy) : null;
            defaultReceiver = dv?.MaDonViCha ?? cv?.MaDonViQuanLy ?? 1;
        }

        RepoComboHelper.FillDonVi(cmbDonViNhan, includeAll: false, selectedId: defaultReceiver, activeOnly: true, topTwoLevelsOnly: true);
    }

    private void OnSubmitClick(object? sender, EventArgs e)
    {
        int dvNhan = ComboBoxHelper.GetValue(cmbDonViNhan, 1);
        var res = MockRepository.Instance.TrinhHoSo(_maKeHoach, _maCongViec, dvNhan);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
