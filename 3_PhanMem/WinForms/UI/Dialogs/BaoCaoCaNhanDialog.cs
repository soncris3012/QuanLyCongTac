using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class BaoCaoCaNhanDialog : Form
{
    private readonly int? _defaultQuanNhanId;

    public BaoCaoCaNhanDialog(int? defaultViecNhoId = null, int? defaultQuanNhanId = null)
    {
        _defaultQuanNhanId = defaultQuanNhanId;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Nộp báo cáo cá nhân (Bổ sung lần mới)", 520);
        ActionButtonFactory.StyleToolbarButton(btnSave, "report_person");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        var vnChoices = repo.ViecNhos
            .Select(v => (v.MaViecNho, $"VN-{v.MaViecNho:D3} — {v.TenViecNho}"))
            .ToList();
        ComboBoxHelper.SetChoices(cmbViecNho, vnChoices, defaultViecNhoId ?? (vnChoices.Count > 0 ? vnChoices[0].MaViecNho : 0));

        ComboBoxHelper.SetChoices(cmbKetQua,
        [
            ("HOAN_THANH", "Hoàn thành"),
            ("DANG_LAM", "Đang thực hiện"),
            ("KHONG_HOAN_THANH", "Không hoàn thành")
        ], "HOAN_THANH");

        dtpThucTeLuc.Value = repo.SystemDate.Date.AddHours(17);
        RefreshAssignees();
        OnKetQuaChanged(null, EventArgs.Empty);
    }

    private void OnViecNhoChanged(object? sender, EventArgs e) => RefreshAssignees();

    private void OnPersonChanged(object? sender, EventArgs e) => UpdateNextLan();

    private void RefreshAssignees()
    {
        var repo = MockRepository.Instance;
        int vnId = ComboBoxHelper.GetValue(cmbViecNho, 0);
        var assignees = repo.CaNhanCuaViecNho(vnId);
        if (assignees.Count > 0)
        {
            var items = assignees.Select(a =>
            {
                var qn = repo.FindQuanNhan(a.MaQuanNhan);
                string cb = qn != null ? (repo.FindCapBac(qn.MaCapBac)?.TenCapBac ?? string.Empty) : string.Empty;
                return (a.MaQuanNhan, qn != null ? $"{qn.SoHieu} - {cb} {qn.HoTen}" : $"QN #{a.MaQuanNhan}");
            }).ToList();
            ComboBoxHelper.SetChoices(cmbQuanNhan, items, _defaultQuanNhanId ?? items[0].MaQuanNhan);
        }
        else
        {
            RepoComboHelper.FillQuanNhan(cmbQuanNhan, includeAll: false, selectedId: _defaultQuanNhanId ?? 0);
        }
        UpdateNextLan();
    }

    private void UpdateNextLan()
    {
        int vnId = ComboBoxHelper.GetValue(cmbViecNho, 0);
        int qnId = ComboBoxHelper.GetValue(cmbQuanNhan, 0);
        var latest = MockRepository.Instance.BaoCaoCaNhanMoiNhat(vnId, qnId);
        int next = (latest?.LanBaoCao ?? 0) + 1;
        lblNextLanValue.Text = $"Lần {next} (Append-only — giữ nguyên lịch sử các lần trước)";
    }

    private void OnKetQuaChanged(object? sender, EventArgs e)
    {
        string kq = ComboBoxHelper.GetValue(cmbKetQua, "HOAN_THANH");
        txtLyDo.Enabled = kq == "KHONG_HOAN_THANH";
        if (!txtLyDo.Enabled) txtLyDo.Clear();
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        var res = MockRepository.Instance.NopBaoCaoCaNhan(
            ComboBoxHelper.GetValue(cmbViecNho, 0),
            ComboBoxHelper.GetValue(cmbQuanNhan, 0),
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
