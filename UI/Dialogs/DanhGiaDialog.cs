using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class DanhGiaDialog : Form
{
    private readonly bool _isTapThe;
    private readonly long _maBaoCao;
    private readonly string _cheDo;

    public DanhGiaDialog(bool isTapThe, long maBaoCao)
    {
        _isTapThe = isTapThe;
        _maBaoCao = maBaoCao;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, isTapThe ? "Đánh giá tập thể (Bổ sung lần mới)" : "Đánh giá cá nhân (Bổ sung lần mới)", 520);
        ActionButtonFactory.StyleToolbarButton(btnSave, isTapThe ? "check_green" : "star_eval");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        var repo = MockRepository.Instance;
        _cheDo = "XACNHAN";

        if (isTapThe)
        {
            var bc = repo.FindBaoCaoTapThe(maBaoCao);
            var cv = bc != null ? repo.FindCongViec(bc.MaCongViec) : null;
            var dv = bc != null ? repo.FindDonVi(bc.MaDonVi) : null;
            _cheDo = cv?.CheDoDanhGia ?? "XACNHAN";
            lblTargetValue.Text = bc != null && cv != null
                ? $"{cv.SoCongViec} — {dv?.TenDonVi ?? string.Empty} (BC lần {bc.LanBaoCao})"
                : $"Báo cáo tập thể #{maBaoCao}";
        }
        else
        {
            var bc = repo.FindBaoCaoCaNhan(maBaoCao);
            var vn = bc != null ? repo.FindViecNho(bc.MaViecNho) : null;
            var cv = vn != null ? repo.FindCongViec(vn.MaCongViec) : null;
            var qn = bc != null ? repo.FindQuanNhan(bc.MaQuanNhan) : null;
            _cheDo = cv?.CheDoDanhGia ?? "XACNHAN";
            lblTargetValue.Text = bc != null && qn != null
                ? $"{qn.HoTen} — {vn?.TenViecNho ?? string.Empty} (BC lần {bc.LanBaoCao})"
                : $"Báo cáo cá nhân #{maBaoCao}";
        }

        lblCheDoValue.Text = _cheDo == "CHATLUONG"
            ? "Chất lượng (Bắt buộc chọn Mức đánh giá khi hoàn thành)"
            : "Xác nhận (Hoàn thành / Chưa hoàn thành)";

        RepoComboHelper.FillDonVi(cmbDonViDanhGia, includeAll: false, selectedId: repo.CurrentDonViId, activeOnly: true);
        RepoComboHelper.FillMucDanhGia(cmbMucDanhGia);
        UpdateFieldStates();
    }

    private void OnHoanThanhChanged(object? sender, EventArgs e) => UpdateFieldStates();

    private void UpdateFieldStates()
    {
        bool ht = chkHoanThanh.Checked;
        cmbMucDanhGia.Enabled = ht && _cheDo == "CHATLUONG";
        txtLyDo.Enabled = !ht;
        if (!txtLyDo.Enabled) txtLyDo.Clear();
    }

    private void OnSaveClick(object? sender, EventArgs e)
    {
        bool ht = chkHoanThanh.Checked;
        int? maMuc = (ht && _cheDo == "CHATLUONG") ? ComboBoxHelper.GetValue(cmbMucDanhGia, 0) : null;
        int dvDanhGia = ComboBoxHelper.GetValue(cmbDonViDanhGia, 1);

        var res = _isTapThe
            ? MockRepository.Instance.DanhGiaTapThe(_maBaoCao, dvDanhGia, ht, maMuc, txtLyDo.Text.Trim(), txtNhanXet.Text.Trim())
            : MockRepository.Instance.DanhGiaCaNhan(_maBaoCao, dvDanhGia, ht, maMuc, txtLyDo.Text.Trim(), txtNhanXet.Text.Trim());

        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
