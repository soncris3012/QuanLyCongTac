using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class PhanCongCaNhanDialog : Form
{
    private readonly int _maViecNho;

    public PhanCongCaNhanDialog(int maViecNho)
    {
        _maViecNho = maViecNho;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Phân công cá nhân thực hiện việc nhỏ", 520);
        ActionButtonFactory.StyleToolbarButton(btnSave, "person_task");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        var vn = repo.FindViecNho(maViecNho);
        if (vn != null)
        {
            lblViecNhoValue.Text = $"#{vn.MaViecNho} — {vn.TenViecNho}";
            lblKhungGioValue.Text = $"{vn.BatDau:dd/MM/yyyy HH:mm}  ->  {vn.KetThuc:dd/MM/yyyy HH:mm}";
        }

        RepoComboHelper.FillDonVi(cmbDonViFilter, includeAll: true, allLabel: "-- Tất cả đơn vị --", selectedId: vn?.MaDonVi ?? 0);
        RefreshPeople();
    }

    private void OnUnitFilterChanged(object? sender, EventArgs e) => RefreshPeople();

    private void RefreshPeople()
    {
        int dvId = ComboBoxHelper.GetValue(cmbDonViFilter, 0);
        RepoComboHelper.FillQuanNhan(cmbQuanNhan, includeAll: false, filterDonViId: dvId, includeDescendants: true);
        UpdateConflictBanner();
    }

    private void OnPersonChanged(object? sender, EventArgs e) => UpdateConflictBanner();

    private void UpdateConflictBanner()
    {
        var repo = MockRepository.Instance;
        var vn = repo.FindViecNho(_maViecNho);
        int qnId = ComboBoxHelper.GetValue(cmbQuanNhan, 0);
        if (vn == null || qnId <= 0)
        {
            lblXungDotValue.Text = "Chưa có dữ liệu kiểm tra.";
            lblXungDotValue.BackColor = Color.FromArgb(248, 250, 252);
            lblXungDotValue.ForeColor = Color.FromArgb(55, 65, 81);
            return;
        }

        var xd = repo.KiemTraXungDot(qnId, vn.BatDau, vn.KetThuc, vn.MaViecNho);
        if (xd.MucDo == "CUNG")
        {
            lblXungDotValue.Text = $"XUNG ĐỘT CỨNG (Bị chặn): {xd.ChiTiet}";
            lblXungDotValue.BackColor = Color.FromArgb(254, 226, 226);
            lblXungDotValue.ForeColor = Color.FromArgb(153, 27, 27);
        }
        else if (xd.MucDo == "MEM")
        {
            lblXungDotValue.Text = $"Cảnh báo xung đột mềm: {xd.ChiTiet}";
            lblXungDotValue.BackColor = Color.FromArgb(254, 243, 199);
            lblXungDotValue.ForeColor = Color.FromArgb(146, 64, 14);
        }
        else
        {
            lblXungDotValue.Text = "Không trùng lịch bận / việc nhỏ khác — Có thể phân công.";
            lblXungDotValue.BackColor = Color.FromArgb(220, 252, 231);
            lblXungDotValue.ForeColor = Color.FromArgb(22, 101, 52);
        }
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        int qnId = ComboBoxHelper.GetValue(cmbQuanNhan, 0);
        if (qnId <= 0)
        {
            DialogUiHelper.Warn(this, "Vui lòng chọn quân nhân.");
            return;
        }

        var res = MockRepository.Instance.PhanCongCaNhan(_maViecNho, qnId, choPhepXungDotMem: false);
        if (!res.Ok && res.RequiresSoftConflictConfirm)
        {
            var ask = MessageBox.Show(this,
                $"{res.Message}\n\nBạn có xác nhận tiếp tục phân công (Cho phép xung đột mềm)?",
                "Xác nhận xung đột mềm",
                MessageBoxButtons.YesNo,
                MessageBoxIcon.Warning);
            if (ask != DialogResult.Yes) return;

            res = MockRepository.Instance.PhanCongCaNhan(_maViecNho, qnId, choPhepXungDotMem: true);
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
