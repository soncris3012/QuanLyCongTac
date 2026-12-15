#nullable enable
using System.ComponentModel;
using System.Drawing;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Dialogs;

partial class SqlConfigDialog
{
    private IContainer? components;
    private GroupBox grpConn = null!;
    private Label lblServer = null!;
    private TextBox txtServer = null!;
    private Label lblPort = null!;
    private NumericUpDown numPort = null!;
    private Label lblDatabase = null!;
    private TextBox txtDatabase = null!;
    private Label lblUser = null!;
    private TextBox txtUser = null!;
    private Label lblPassword = null!;
    private TextBox txtPassword = null!;
    private CheckBox chkAutoConnect = null!;
    private Label lblStatus = null!;
    private FlowLayoutPanel pnlActionsLeft = null!;
    private Button btnTest = null!;
    private Button btnInitDb = null!;
    private FlowLayoutPanel pnlActionsRight = null!;
    private Button btnSave = null!;
    private Button btnUseLocal = null!;
    private Button btnClose = null!;

    protected override void Dispose(bool disposing)
    {
        if (disposing && components != null) components.Dispose();
        base.Dispose(disposing);
    }

    private void InitializeComponent()
    {
        components = new Container();
        grpConn = new GroupBox();
        lblServer = new Label();
        txtServer = new TextBox();
        lblPort = new Label();
        numPort = new NumericUpDown();
        lblDatabase = new Label();
        txtDatabase = new TextBox();
        lblUser = new Label();
        txtUser = new TextBox();
        lblPassword = new Label();
        txtPassword = new TextBox();
        chkAutoConnect = new CheckBox();
        lblStatus = new Label();
        pnlActionsLeft = new FlowLayoutPanel();
        btnTest = new Button();
        btnInitDb = new Button();
        pnlActionsRight = new FlowLayoutPanel();
        btnSave = new Button();
        btnUseLocal = new Button();
        btnClose = new Button();

        grpConn.SuspendLayout();
        ((ISupportInitialize)numPort).BeginInit();
        pnlActionsLeft.SuspendLayout();
        pnlActionsRight.SuspendLayout();
        SuspendLayout();

        grpConn.Location = new Point(14, 12);
        grpConn.Size = new Size(492, 232);
        grpConn.Font = AppTheme.FontBold;
        grpConn.ForeColor = AppTheme.HeaderNavy;
        grpConn.Text = "Thông số kết nối Microsoft SQL Server";

        lblServer.Location = new Point(16, 28);
        lblServer.Size = new Size(128, 22);
        lblServer.Font = AppTheme.FontDefault;
        lblServer.ForeColor = AppTheme.TextPrimary;
        lblServer.Text = "Máy chủ / IP:";
        lblServer.TextAlign = ContentAlignment.MiddleLeft;

        txtServer.Location = new Point(148, 27);
        txtServer.Size = new Size(216, 23);
        txtServer.Font = AppTheme.FontDefault;

        lblPort.Location = new Point(372, 28);
        lblPort.Size = new Size(40, 22);
        lblPort.Font = AppTheme.FontDefault;
        lblPort.ForeColor = AppTheme.TextPrimary;
        lblPort.Text = "Cổng:";
        lblPort.TextAlign = ContentAlignment.MiddleLeft;

        numPort.Location = new Point(414, 27);
        numPort.Size = new Size(62, 23);
        numPort.Font = AppTheme.FontDefault;
        numPort.Minimum = 1;
        numPort.Maximum = 65535;
        numPort.Value = 1433;

        lblDatabase.Location = new Point(16, 62);
        lblDatabase.Size = new Size(128, 22);
        lblDatabase.Font = AppTheme.FontDefault;
        lblDatabase.ForeColor = AppTheme.TextPrimary;
        lblDatabase.Text = "Tên cơ sở dữ liệu:";
        lblDatabase.TextAlign = ContentAlignment.MiddleLeft;

        txtDatabase.Location = new Point(148, 61);
        txtDatabase.Size = new Size(328, 23);
        txtDatabase.Font = AppTheme.FontDefault;

        lblUser.Location = new Point(16, 96);
        lblUser.Size = new Size(128, 22);
        lblUser.Font = AppTheme.FontDefault;
        lblUser.ForeColor = AppTheme.TextPrimary;
        lblUser.Text = "Tài khoản SQL:";
        lblUser.TextAlign = ContentAlignment.MiddleLeft;

        txtUser.Location = new Point(148, 95);
        txtUser.Size = new Size(328, 23);
        txtUser.Font = AppTheme.FontDefault;

        lblPassword.Location = new Point(16, 130);
        lblPassword.Size = new Size(128, 22);
        lblPassword.Font = AppTheme.FontDefault;
        lblPassword.ForeColor = AppTheme.TextPrimary;
        lblPassword.Text = "Mật khẩu SQL:";
        lblPassword.TextAlign = ContentAlignment.MiddleLeft;

        txtPassword.Location = new Point(148, 129);
        txtPassword.Size = new Size(328, 23);
        txtPassword.Font = AppTheme.FontDefault;
        txtPassword.UseSystemPasswordChar = true;

        chkAutoConnect.Location = new Point(148, 160);
        chkAutoConnect.Size = new Size(328, 22);
        chkAutoConnect.Font = AppTheme.FontDefault;
        chkAutoConnect.ForeColor = AppTheme.TextPrimary;
        chkAutoConnect.Text = "Tự động kết nối SQL Server khi khởi động";

        lblStatus.Location = new Point(16, 188);
        lblStatus.Size = new Size(460, 36);
        lblStatus.BackColor = Color.FromArgb(248, 250, 252);
        lblStatus.BorderStyle = BorderStyle.FixedSingle;
        lblStatus.Font = AppTheme.FontSmall;
        lblStatus.ForeColor = AppTheme.TextMuted;
        lblStatus.Padding = new Padding(6, 4, 6, 4);
        lblStatus.Text = "Sẵn sàng kiểm tra kết nối SQL Server.";
        lblStatus.TextAlign = ContentAlignment.MiddleLeft;

        grpConn.Controls.AddRange([
            lblServer, txtServer, lblPort, numPort,
            lblDatabase, txtDatabase, lblUser, txtUser,
            lblPassword, txtPassword, chkAutoConnect, lblStatus
        ]);

        pnlActionsLeft.Location = new Point(14, 254);
        pnlActionsLeft.Size = new Size(260, 32);
        pnlActionsLeft.FlowDirection = FlowDirection.LeftToRight;
        pnlActionsLeft.WrapContents = false;

        btnTest.Size = new Size(120, 28);
        btnTest.Text = "Kiểm tra";
        btnTest.Click += OnTestClick;

        btnInitDb.Size = new Size(132, 28);
        btnInitDb.Text = "Nạp CSDL & Seed";
        btnInitDb.Click += OnInitDbClick;

        pnlActionsLeft.Controls.Add(btnTest);
        pnlActionsLeft.Controls.Add(btnInitDb);

        pnlActionsRight.Location = new Point(14, 294);
        pnlActionsRight.Size = new Size(492, 34);
        pnlActionsRight.FlowDirection = FlowDirection.RightToLeft;
        pnlActionsRight.WrapContents = false;

        btnClose.Size = new Size(78, 28);
        btnClose.Text = "Đóng";
        btnClose.DialogResult = DialogResult.Cancel;

        btnUseLocal.Size = new Size(124, 28);
        btnUseLocal.Text = "Dùng cục bộ";
        btnUseLocal.Click += OnUseLocalClick;

        btnSave.Size = new Size(140, 28);
        btnSave.Text = "Lưu & Kết nối";
        btnSave.Click += OnSaveAndConnectClick;

        pnlActionsRight.Controls.Add(btnClose);
        pnlActionsRight.Controls.Add(btnUseLocal);
        pnlActionsRight.Controls.Add(btnSave);

        AcceptButton = btnSave;
        CancelButton = btnClose;
        ClientSize = new Size(520, 338);
        Controls.AddRange([grpConn, pnlActionsLeft, pnlActionsRight]);
        Name = "SqlConfigDialog";

        grpConn.ResumeLayout(false);
        grpConn.PerformLayout();
        ((ISupportInitialize)numPort).EndInit();
        pnlActionsLeft.ResumeLayout(false);
        pnlActionsRight.ResumeLayout(false);
        ResumeLayout(false);
    }
}
