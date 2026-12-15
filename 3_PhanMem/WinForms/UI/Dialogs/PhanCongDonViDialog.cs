using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class PhanCongDonViDialog : Form
{
    private readonly int _maCongViec;
    private readonly PhanCongDonVi? _editing;

    public PhanCongDonViDialog(int maCongViec, PhanCongDonVi? editing = null)
    {
        _maCongViec = maCongViec;
        _editing = editing;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, editing == null ? "Phân công đơn vị" : "Cập nhật phân công đơn vị", 510);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        var cv = repo.FindCongViec(maCongViec);
        lblCongViecValue.Text = cv != null ? $"{cv.SoCongViec} — {cv.TenCongViec}" : $"Công việc #{maCongViec}";

        RepoComboHelper.FillDonVi(cmbDonVi, includeAll: false,
            selectedId: editing?.MaDonVi ?? cv?.MaDonViQuanLy ?? repo.CurrentDonViId, activeOnly: true);

        bool hasChuTri = repo.PhanCongCuaCongViec(maCongViec).Any(p => p.VaiTro == "CHUTRI");
        ComboBoxHelper.SetChoices(cmbVaiTro,
        [
            ("CHUTRI", "Chủ trì"),
            ("PHOIHOP", "Phối hợp")
        ], editing?.VaiTro ?? (hasChuTri ? "PHOIHOP" : "CHUTRI"));

        if (editing != null)
        {
            cmbDonVi.Enabled = false;
            cmbVaiTro.Enabled = false;
            txtNoiDung.Text = editing.NoiDungPhanViec;
        }
        RefreshLeaders();
    }

    private void OnDonViChanged(object? sender, EventArgs e) => RefreshLeaders();

    private void RefreshLeaders()
    {
        int dvId = ComboBoxHelper.GetValue(cmbDonVi, 0);
        RepoComboHelper.FillQuanNhan(cmbNguoiPhuTrach, includeAll: true, allLabel: "-- Chưa chỉ định --",
            selectedId: _editing?.MaNguoiPhuTrach ?? 0, filterDonViId: dvId, includeDescendants: true);
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        int leaderVal = ComboBoxHelper.GetValue(cmbNguoiPhuTrach, 0);
        int? leaderId = leaderVal > 0 ? leaderVal : null;
        string content = txtNoiDung.Text.Trim();

        OpResult res;
        if (_editing == null)
        {
            res = MockRepository.Instance.PhanCongDonVi(
                _maCongViec,
                ComboBoxHelper.GetValue(cmbDonVi, 1),
                ComboBoxHelper.GetValue(cmbVaiTro, "CHUTRI"),
                content,
                leaderId);
        }
        else
        {
            res = MockRepository.Instance.SuaPhanCongDonVi(_maCongViec, _editing.MaDonVi, content, leaderId);
        }

        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
