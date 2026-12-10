#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class GioiThieuDialog
{
    private IContainer? components;
    private Panel pnlTop = null!;
    private PictureBox picLogo = null!;
    private Label lblTitle = null!;
    private Label lblUnit = null!;
    private TextBox txtBody = null!;
    private FlowLayoutPanel pnlBottom = null!;
    private Button btnClose = null!;

    protected override void Dispose(bool disposing)
    {
        if (disposing && components != null) components.Dispose();
        base.Dispose(disposing);
    }

    private void InitializeComponent()
    {
        components = new Container();
        pnlTop = new Panel();
        picLogo = new PictureBox();
        lblTitle = new Label();
        lblUnit = new Label();
        txtBody = new TextBox();
        pnlBottom = new FlowLayoutPanel();
        btnClose = new Button();

        pnlTop.SuspendLayout();
        ((ISupportInitialize)picLogo).BeginInit();
        pnlBottom.SuspendLayout();
        SuspendLayout();

        pnlTop.Dock = DockStyle.Top;
        pnlTop.Height = 76;
        pnlTop.BackColor = Color.FromArgb(245, 248, 252);
        pnlTop.Padding = new Padding(14, 12, 14, 10);

        picLogo.Location = new Point(14, 12);
        picLogo.Size = new Size(52, 52);
        picLogo.SizeMode = PictureBoxSizeMode.Zoom;

        lblTitle.Location = new Point(78, 12);
        lblTitle.Size = new Size(370, 24);
        lblTitle.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(10.5F, FontStyle.Bold);
        lblTitle.ForeColor = Color.FromArgb(200, 16, 24);
        lblTitle.Text = "HỆ THỐNG QUẢN LÝ CÔNG TÁC";

        lblUnit.Location = new Point(78, 38);
        lblUnit.Size = new Size(370, 22);
        lblUnit.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9.5F, FontStyle.Bold);
        lblUnit.ForeColor = Color.FromArgb(22, 104, 38);
        lblUnit.Text = "Tiểu đoàn 1 - Học viện Kỹ thuật Quân sự";

        pnlTop.Controls.Add(picLogo);
        pnlTop.Controls.Add(lblTitle);
        pnlTop.Controls.Add(lblUnit);

        txtBody.Dock = DockStyle.Fill;
        txtBody.Multiline = true;
        txtBody.ReadOnly = true;
        txtBody.BackColor = Color.White;
        txtBody.BorderStyle = BorderStyle.FixedSingle;
        txtBody.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Regular);
        txtBody.ScrollBars = ScrollBars.Vertical;

        pnlBottom.Dock = DockStyle.Bottom;
        pnlBottom.Height = 40;
        pnlBottom.Padding = new Padding(12, 6, 12, 6);
        pnlBottom.FlowDirection = FlowDirection.RightToLeft;

        btnClose.Size = new Size(88, 26);
        btnClose.Text = "Đóng";
        btnClose.DialogResult = DialogResult.OK;
        pnlBottom.Controls.Add(btnClose);

        AcceptButton = btnClose;
        ClientSize = new Size(470, 290);
        Controls.Add(txtBody);
        Controls.Add(pnlBottom);
        Controls.Add(pnlTop);
        Name = "GioiThieuDialog";
        pnlTop.ResumeLayout(false);
        ((ISupportInitialize)picLogo).EndInit();
        pnlBottom.ResumeLayout(false);
        ResumeLayout(false);
        PerformLayout();
    }
}
