using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class ViecNhoDialog : Form
{
    private readonly int _maCongViec;

    public ViecNhoDialog(int maCongViec, int? defaultDonViId = null, int? parentViecNhoId = null)
    {
        _maCongViec = maCongViec;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Chia việc nhỏ cho đơn vị", 510);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        var cv = repo.FindCongViec(maCongViec);
        lblCongViecValue.Text = cv != null ? $"{cv.SoCongViec} — {cv.TenCongViec}" : $"Công việc #{maCongViec}";

        RepoComboHelper.FillDonVi(cmbDonVi, includeAll: false,
            selectedId: defaultDonViId ?? cv?.MaDonViQuanLy ?? repo.CurrentDonViId, activeOnly: true);

        var parentChoices = new List<(int Value, string Display)> { (0, "-- Việc nhỏ cấp 1 (không có việc cha) --") };
        foreach (var vn in repo.ViecNhoCuaCongViec(maCongViec))
            parentChoices.Add((vn.MaViecNho, $"#{vn.MaViecNho} - {vn.TenViecNho}"));
        ComboBoxHelper.SetChoices(cmbViecCha, parentChoices, parentViecNhoId ?? 0);

        dtpBatDau.Value = cv?.BatDau ?? repo.SystemDate.Date.AddHours(8);
        dtpKetThuc.Value = cv?.KetThuc ?? repo.SystemDate.Date.AddHours(17);
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        int chaVal = ComboBoxHelper.GetValue(cmbViecCha, 0);
        var vn = new ViecNho
        {
            MaCongViec = _maCongViec,
            MaDonVi = ComboBoxHelper.GetValue(cmbDonVi, 1),
            MaViecNhoCha = chaVal > 0 ? chaVal : null,
            TenViecNho = txtTen.Text.Trim(),
            BatDau = dtpBatDau.Value,
            KetThuc = dtpKetThuc.Value,
            NoiDung = txtNoiDung.Text.Trim()
        };

        var res = MockRepository.Instance.ChiaViecNho(vn);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
