using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class CongViecDialog : Form
{
    private readonly CongViec? _editing;

    public CongViecDialog(CongViec? editing = null, int? defaultKeHoachId = null)
    {
        _editing = editing;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, editing == null ? "Thêm công việc" : "Sửa công việc", 520);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        ComboBoxHelper.SetChoices(cmbLoai,
        [
            ("KEHOACH", "Theo kế hoạch"),
            ("THUONGXUYEN", "Thường xuyên"),
            ("DOTXUAT", "Đột xuất")
        ], editing?.Loai ?? "KEHOACH");

        RepoComboHelper.FillKeHoach(cmbKeHoach, includeAll: true, allLabel: "-- Không gắn kế hoạch --",
            selectedId: editing?.MaKeHoach ?? defaultKeHoachId);
        RepoComboHelper.FillDonVi(cmbDonVi, includeAll: false,
            selectedId: editing?.MaDonViQuanLy ?? repo.CurrentDonViId, activeOnly: true);

        ComboBoxHelper.SetChoices(cmbCheDo,
        [
            ("XACNHAN", "Xác nhận"),
            ("CHATLUONG", "Chất lượng")
        ], editing?.CheDoDanhGia ?? "XACNHAN");

        if (editing != null)
        {
            txtSo.Text = editing.SoCongViec;
            txtTen.Text = editing.TenCongViec;
            dtpBatDau.Value = editing.BatDau;
            dtpKetThuc.Value = editing.KetThuc;
            txtNoiDung.Text = editing.NoiDung;
            if (repo.IsCongViecFrozen(editing.MaCongViec))
            {
                btnSave.Enabled = false;
                Text += " (Đã có hồ sơ — Chỉ xem)";
            }
        }
        else
        {
            txtSo.Text = repo.NextSoCongViec();
            dtpBatDau.Value = repo.SystemDate.Date.AddHours(7.5);
            dtpKetThuc.Value = repo.SystemDate.Date.AddHours(17);
        }

        OnLoaiChanged(null, EventArgs.Empty);
    }

    private void OnLoaiChanged(object? sender, EventArgs e)
    {
        string loai = ComboBoxHelper.GetValue(cmbLoai, "KEHOACH");
        cmbKeHoach.Enabled = loai == "KEHOACH";
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        string loai = ComboBoxHelper.GetValue(cmbLoai, "KEHOACH");
        int khVal = ComboBoxHelper.GetValue(cmbKeHoach, 0);
        var cv = new CongViec
        {
            MaCongViec = _editing?.MaCongViec ?? 0,
            SoCongViec = txtSo.Text.Trim(),
            Loai = loai,
            MaKeHoach = loai == "KEHOACH" && khVal > 0 ? khVal : null,
            MaDonViQuanLy = ComboBoxHelper.GetValue(cmbDonVi, 1),
            TenCongViec = txtTen.Text.Trim(),
            CheDoDanhGia = ComboBoxHelper.GetValue(cmbCheDo, "XACNHAN"),
            BatDau = dtpBatDau.Value,
            KetThuc = dtpKetThuc.Value,
            NoiDung = txtNoiDung.Text.Trim()
        };

        var res = _editing == null
            ? MockRepository.Instance.ThemCongViec(cv)
            : MockRepository.Instance.SuaCongViec(cv);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
