#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class LoginDialog
{
    private IContainer? components;
    private Panel pnlHeader = null!;
    private Label lblHeaderTitle = null!;
    private Panel pnlBody = null!;
    private PictureBox picPadlock = null!;
    private GroupBox grpForm = null!;
    private Label lblQuick = null!;
    private ComboBox cmbQuickAccount = null!;
    private Label lblUser = null!;
    private TextBox txtUsername = null!;
    private Label lblPass = null!;
    private TextBox txtPassword = null!;
    private Label lblHint = null!;
    private FlowLayoutPanel pnlBtnRow = null!;
    private Button btnLogin = null!;
    private Button btnExit = null!;
    private Button btnSqlConfig = null!;
    private Panel pnlFooter = null!;
    private Label lblFooter = null!;

    protected override void Dispose(bool disposing)
    {
        if (disposing && components != null)
            components.Dispose();
        base.Dispose(disposing);
    }

    private void InitializeComponent()
    {
        components = new Container();
        pnlHeader = new Panel();
        lblHeaderTitle = new Label();
        pnlBody = new Panel();
        picPadlock = new PictureBox();
        grpForm = new GroupBox();
        lblQuick = new Label();
        cmbQuickAccount = new ComboBox();
        lblUser = new Label();
        txtUsername = new TextBox();
        lblPass = new Label();
        txtPassword = new TextBox();
        lblHint = new Label();
        pnlBtnRow = new FlowLayoutPanel();
        btnLogin = new Button();
        btnExit = new Button();
        btnSqlConfig = new Button();
        pnlFooter = new Panel();
        lblFooter = new Label();

        pnlHeader.SuspendLayout();
        pnlBody.SuspendLayout();
        ((ISupportInitialize)picPadlock).BeginInit();
        grpForm.SuspendLayout();
        pnlBtnRow.SuspendLayout();
        pnlFooter.SuspendLayout();
        SuspendLayout();

        pnlHeader.Dock = DockStyle.Top;
        pnlHeader.Height = 44;
        pnlHeader.Paint += OnHeaderPaint;

        lblHeaderTitle.Dock = DockStyle.Fill;
        lblHeaderTitle.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(10.5F, FontStyle.Bold);
        lblHeaderTitle.ForeColor = Color.FromArgb(243, 198, 79);
        lblHeaderTitle.Text = "HỌC VIỆN KỸ THUẬT QUÂN SỰ - QUẢN LÝ CÔNG TÁC";
        lblHeaderTitle.TextAlign = ContentAlignment.MiddleCenter;
        pnlHeader.Controls.Add(lblHeaderTitle);

        pnlFooter.Dock = DockStyle.Bottom;
        pnlFooter.Height = 28;
        pnlFooter.BackColor = Color.FromArgb(243, 244, 246);
        pnlFooter.Paint += (_, e) =>
        {
            using var pen = new Pen(Color.FromArgb(215, 220, 226));
            e.Graphics.DrawLine(pen, 0, 0, pnlFooter.Width, 0);
        };

        lblFooter.Dock = DockStyle.Fill;
        lblFooter.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(8.5F, FontStyle.Regular);
        lblFooter.ForeColor = Color.FromArgb(75, 85, 99);
        lblFooter.Text = "Học viện Kỹ thuật Quân sự - Tiểu đoàn 1";
        lblFooter.TextAlign = ContentAlignment.MiddleCenter;
        pnlFooter.Controls.Add(lblFooter);

        pnlBody.Dock = DockStyle.Fill;
        pnlBody.BackColor = Color.White;
        pnlBody.Padding = new Padding(18, 14, 18, 12);

        picPadlock.Location = new Point(22, 26);
        picPadlock.Size = new Size(76, 76);
        picPadlock.SizeMode = PictureBoxSizeMode.Zoom;
        picPadlock.TabStop = false;

        btnSqlConfig.Location = new Point(14, 114);
        btnSqlConfig.Size = new Size(92, 28);
        btnSqlConfig.Text = "Cấu hình SQL";
        btnSqlConfig.Click += OnSqlConfigClick;

        grpForm.Location = new Point(112, 16);
        grpForm.Size = new Size(346, 174);
        grpForm.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Bold);
        grpForm.ForeColor = Color.FromArgb(30, 78, 121);
        grpForm.Text = "Đăng nhập hệ thống";

        lblQuick.Location = new Point(14, 26);
        lblQuick.Size = new Size(106, 22);
        lblQuick.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Regular);
        lblQuick.ForeColor = Color.FromArgb(31, 41, 55);
        lblQuick.Text = "Chọn nhanh:";
        lblQuick.TextAlign = ContentAlignment.MiddleLeft;

        cmbQuickAccount.Location = new Point(122, 25);
        cmbQuickAccount.Size = new Size(208, 23);
        cmbQuickAccount.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbQuickAccount.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(8.75F, FontStyle.Regular);
        cmbQuickAccount.SelectedIndexChanged += OnQuickAccountChanged;

        lblUser.Location = new Point(14, 58);
        lblUser.Size = new Size(106, 22);
        lblUser.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Regular);
        lblUser.ForeColor = Color.FromArgb(31, 41, 55);
        lblUser.Text = "Mã người dùng:";
        lblUser.TextAlign = ContentAlignment.MiddleLeft;

        txtUsername.Location = new Point(122, 57);
        txtUsername.Size = new Size(208, 23);
        txtUsername.BackColor = Color.FromArgb(255, 255, 216);
        txtUsername.BorderStyle = BorderStyle.FixedSingle;
        txtUsername.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Bold);

        lblPass.Location = new Point(14, 90);
        lblPass.Size = new Size(106, 22);
        lblPass.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Regular);
        lblPass.ForeColor = Color.FromArgb(31, 41, 55);
        lblPass.Text = "Mật khẩu:";
        lblPass.TextAlign = ContentAlignment.MiddleLeft;

        txtPassword.Location = new Point(122, 89);
        txtPassword.Size = new Size(208, 23);
        txtPassword.BorderStyle = BorderStyle.FixedSingle;
        txtPassword.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Regular);
        txtPassword.UseSystemPasswordChar = true;

        lblHint.Location = new Point(122, 115);
        lblHint.Size = new Size(208, 18);
        lblHint.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(8F, FontStyle.Italic);
        lblHint.ForeColor = Color.FromArgb(107, 114, 128);
        lblHint.Text = "Mật khẩu mặc định tài khoản mẫu: 123456";

        pnlBtnRow.Location = new Point(122, 136);
        pnlBtnRow.Size = new Size(208, 30);
        pnlBtnRow.FlowDirection = FlowDirection.RightToLeft;

        btnExit.Size = new Size(82, 26);
        btnExit.Text = "Thoát";
        btnExit.DialogResult = DialogResult.Cancel;

        btnLogin.Size = new Size(108, 26);
        btnLogin.Text = "Đăng nhập";
        btnLogin.Click += OnLoginClick;

        pnlBtnRow.Controls.Add(btnExit);
        pnlBtnRow.Controls.Add(btnLogin);

        grpForm.Controls.Add(lblQuick);
        grpForm.Controls.Add(cmbQuickAccount);
        grpForm.Controls.Add(lblUser);
        grpForm.Controls.Add(txtUsername);
        grpForm.Controls.Add(lblPass);
        grpForm.Controls.Add(txtPassword);
        grpForm.Controls.Add(lblHint);
        grpForm.Controls.Add(pnlBtnRow);

        pnlBody.Controls.Add(picPadlock);
        pnlBody.Controls.Add(btnSqlConfig);
        pnlBody.Controls.Add(grpForm);

        AcceptButton = btnLogin;
        CancelButton = btnExit;
        ClientSize = new Size(478, 274);
        Controls.Add(pnlBody);
        Controls.Add(pnlFooter);
        Controls.Add(pnlHeader);
        FormBorderStyle = FormBorderStyle.FixedDialog;
        MaximizeBox = false;
        MinimizeBox = false;
        Name = "LoginDialog";
        StartPosition = FormStartPosition.CenterScreen;
        Text = "Đăng nhập hệ thống";

        pnlHeader.ResumeLayout(false);
        pnlBody.ResumeLayout(false);
        ((ISupportInitialize)picPadlock).EndInit();
        grpForm.ResumeLayout(false);
        grpForm.PerformLayout();
        pnlBtnRow.ResumeLayout(false);
        pnlFooter.ResumeLayout(false);
        ResumeLayout(false);
    }
}
