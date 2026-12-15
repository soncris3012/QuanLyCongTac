#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class DoiMatKhauDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private Label lblOld = null!;
    private TextBox txtOld = null!;
    private Label lblNew = null!;
    private TextBox txtNew = null!;
    private Label lblConfirm = null!;
    private TextBox txtConfirm = null!;
    private FlowLayoutPanel pnlButtons = null!;
    private Button btnSave = null!;
    private Button btnCancel = null!;

    protected override void Dispose(bool disposing)
    {
        if (disposing && components != null) components.Dispose();
        base.Dispose(disposing);
    }

    private void InitializeComponent()
    {
        components = new Container();
        tblMain = new TableLayoutPanel();
        lblOld = new Label();
        txtOld = new TextBox();
        lblNew = new Label();
        txtNew = new TextBox();
        lblConfirm = new Label();
        txtConfirm = new TextBox();
        pnlButtons = new FlowLayoutPanel();
        btnSave = new Button();
        btnCancel = new Button();
        tblMain.SuspendLayout();
        pnlButtons.SuspendLayout();
        SuspendLayout();

        tblMain.Dock = DockStyle.Fill;
        tblMain.Padding = new Padding(14);
        tblMain.ColumnCount = 2;
        tblMain.RowCount = 4;
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 135F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        lblOld.Dock = DockStyle.Fill;
        lblOld.Text = "Mật khẩu hiện tại:";
        lblOld.TextAlign = ContentAlignment.MiddleLeft;
        txtOld.Dock = DockStyle.Fill;
        txtOld.Margin = new Padding(4, 4, 0, 4);
        txtOld.UseSystemPasswordChar = true;

        lblNew.Dock = DockStyle.Fill;
        lblNew.Text = "Mật khẩu mới:";
        lblNew.TextAlign = ContentAlignment.MiddleLeft;
        txtNew.Dock = DockStyle.Fill;
        txtNew.Margin = new Padding(4, 4, 0, 4);
        txtNew.UseSystemPasswordChar = true;

        lblConfirm.Dock = DockStyle.Fill;
        lblConfirm.Text = "Nhập lại mật khẩu mới:";
        lblConfirm.TextAlign = ContentAlignment.MiddleLeft;
        txtConfirm.Dock = DockStyle.Fill;
        txtConfirm.Margin = new Padding(4, 4, 0, 4);
        txtConfirm.UseSystemPasswordChar = true;

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26);
        btnCancel.Text = "Đóng";
        btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(105, 26);
        btnSave.Text = "Cập nhật";
        btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(lblOld, 0, 0);
        tblMain.Controls.Add(txtOld, 1, 0);
        tblMain.Controls.Add(lblNew, 0, 1);
        tblMain.Controls.Add(txtNew, 1, 1);
        tblMain.Controls.Add(lblConfirm, 0, 2);
        tblMain.Controls.Add(txtConfirm, 1, 2);
        tblMain.Controls.Add(pnlButtons, 0, 3);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(400, 168);
        Controls.Add(tblMain);
        Name = "DoiMatKhauDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
