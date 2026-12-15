using System.Drawing;
using System.Drawing.Drawing2D;
using QuanLyCongTac.Data;
using QuanLyCongTac.Resources;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Dialogs;

public partial class LoginDialog : Form
{
    public LoginDialog()
    {
        InitializeComponent();
        picPadlock.Image = AppAssets.LoadIcon("padlock", 68);
        ActionButtonFactory.StyleToolbarButton(btnLogin, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnExit);
        btnSqlConfig.Visible = false;
        UpdateSqlBadge();
        LoadAccounts();
    }

    private void UpdateSqlBadge()
    {
        lblFooter.Text = "© Học viện Kỹ thuật Quân sự — Tiểu đoàn 1";
        lblFooter.ForeColor = Color.FromArgb(75, 85, 99);
    }

    private void OnSqlConfigClick(object? sender, EventArgs e)
    {
        using var dlg = new SqlConfigDialog();
        dlg.ShowDialog(this);
        UpdateSqlBadge();
        LoadAccounts();
    }

    private void LoadAccounts()
    {
        var repo = MockRepository.Instance;
        var items = new List<(string Value, string Display)>();
        foreach (var tk in repo.TaiKhoans.Where(t => !t.Khoa))
        {
            var qn = repo.FindQuanNhan(tk.MaQuanNhan);
            int dvId = repo.DonViHienTaiCuaQuanNhan(tk.MaQuanNhan);
            var dv = repo.FindDonVi(dvId);
            string dvTxt = dv != null ? dv.TenDonVi : string.Empty;
            string name = qn != null ? qn.HoTen : tk.TenDangNhap;
            items.Add((tk.TenDangNhap, $"{tk.TenDangNhap} — {name} ({dvTxt})"));
        }

        string initial = repo.CurrentTaiKhoan?.TenDangNhap ?? (items.Count > 0 ? items[0].Value : string.Empty);
        ComboBoxHelper.SetChoices(cmbQuickAccount, items, initial);
        txtUsername.Text = initial;
        txtPassword.Text = "123456";
    }

    private void OnHeaderPaint(object? sender, PaintEventArgs e)
    {
        var rect = pnlHeader.ClientRectangle;
        if (rect.Width <= 0 || rect.Height <= 0) return;

        using (var brush = new LinearGradientBrush(rect, AppTheme.LoginTop, AppTheme.LoginBottom, LinearGradientMode.Vertical))
            e.Graphics.FillRectangle(brush, rect);
        using var pen = new Pen(AppTheme.LoginGoldBorder, 2f);
        e.Graphics.DrawLine(pen, 0, rect.Bottom - 1, rect.Right, rect.Bottom - 1);
    }

    private void OnQuickAccountChanged(object? sender, EventArgs e)
    {
        string user = ComboBoxHelper.GetValue(cmbQuickAccount, string.Empty);
        if (!string.IsNullOrEmpty(user))
        {
            txtUsername.Text = user;
            txtPassword.Text = "123456";
        }
    }

    private void OnLoginClick(object? sender, EventArgs e)
    {
        var res = MockRepository.Instance.DangNhap(txtUsername.Text.Trim(), txtPassword.Text);
        if (!res.Ok)
        {
            DialogUiHelper.ShowResultError(this, res, "Đăng nhập không thành công");
            return;
        }
        DialogResult = DialogResult.OK;
        Close();
    }
}
