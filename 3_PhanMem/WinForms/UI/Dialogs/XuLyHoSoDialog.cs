using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class XuLyHoSoDialog : Form
{
    private readonly long _maHoSo;
    private readonly string _hanhDong;

    public XuLyHoSoDialog(long maHoSo, string hanhDong)
    {
        _maHoSo = maHoSo;
        _hanhDong = hanhDong;
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, $"Xử lý hồ sơ — {DomainFormatters.FormatHanhDongDuyet(hanhDong)}", 500);
        ActionButtonFactory.StyleToolbarButton(btnConfirm, hanhDong == "TUCHOI" ? "delete" : "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);

        if (btnConfirm.Parent is FlowLayoutPanel flp)
        {
            var btnView = new Button { Text = "Xem nội dung", Height = 28, AutoSize = true, Padding = new Padding(6, 0, 8, 0) };
            ActionButtonFactory.StyleToolbarButton(btnView, "page_plan");
            btnView.Click += (_, _) => ChiTietNoiDungDialog.ShowHoSo(this, _maHoSo);
            flp.Controls.Add(btnView);
        }

        var repo = MockRepository.Instance;
        var hs = repo.FindHoSoById(maHoSo);
        var st = repo.TrangThaiHoSoCuaHoSo(maHoSo);

        if (hs?.MaKeHoach is int khId && repo.FindKeHoach(khId) is { } kh)
            lblTargetValue.Text = $"Kế hoạch: {kh.SoKeHoach} — {kh.TenKeHoach}";
        else if (hs?.MaCongViec is int cvId && repo.FindCongViec(cvId) is { } cv)
            lblTargetValue.Text = $"Công việc: {cv.SoCongViec} — {cv.TenCongViec}";
        else
            lblTargetValue.Text = $"Hồ sơ HS-{maHoSo:D4}";

        lblActionValue.Text = DomainFormatters.FormatHanhDongDuyet(hanhDong);
        lblActionValue.ForeColor = hanhDong == "TUCHOI" ? Color.FromArgb(185, 28, 28) : Color.FromArgb(22, 104, 38);

        bool isDecided = st.HanhDongCuoi is "DUYET" or "TUCHOI";
        int defaultXuLy = isDecided
            ? (st.MaDonViXuLy ?? repo.CurrentDonViId)
            : (st.MaDonViDangCho > 0 ? st.MaDonViDangCho : repo.CurrentDonViId);
        RepoComboHelper.FillDonVi(cmbDonViXuLy, includeAll: false, selectedId: defaultXuLy, activeOnly: true);

        bool isChuyen = hanhDong == "CHUYEN";
        cmbDonViNhan.Enabled = isChuyen;
        RefreshReceiver();
    }

    private void OnDonViXuLyChanged(object? sender, EventArgs e) => RefreshReceiver();

    private void RefreshReceiver()
    {
        int xuLyId = ComboBoxHelper.GetValue(cmbDonViXuLy, 1);
        var dv = MockRepository.Instance.FindDonVi(xuLyId);
        int defaultParent = dv?.MaDonViCha ?? xuLyId;
        RepoComboHelper.FillDonVi(cmbDonViNhan, includeAll: false, selectedId: defaultParent, activeOnly: true, topTwoLevelsOnly: true, scoped: false);
    }

    private void OnConfirmClick(object? sender, EventArgs e)
    {
        int dvXuLy = ComboBoxHelper.GetValue(cmbDonViXuLy, 1);
        int? dvNhan = _hanhDong == "CHUYEN" ? ComboBoxHelper.GetValue(cmbDonViNhan, 1) : null;
        var res = MockRepository.Instance.XuLyHoSo(_maHoSo, dvXuLy, _hanhDong, dvNhan, txtYKien.Text.Trim());
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res);
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
