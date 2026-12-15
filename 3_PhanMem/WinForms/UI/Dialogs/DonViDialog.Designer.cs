#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class DonViDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private TextBox txtKyHieu = null!;
    private TextBox txtTen = null!;
    private ComboBox cmbCap = null!;
    private ComboBox cmbCha = null!;
    private CheckBox chkHoatDong = null!;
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
        txtKyHieu = new TextBox();
        txtTen = new TextBox();
        cmbCap = new ComboBox();
        cmbCha = new ComboBox();
        chkHoatDong = new CheckBox();
        pnlButtons = new FlowLayoutPanel();
        btnSave = new Button();
        btnCancel = new Button();

        tblMain.SuspendLayout();
        pnlButtons.SuspendLayout();
        SuspendLayout();

        tblMain.Dock = DockStyle.Fill;
        tblMain.Padding = new Padding(14);
        tblMain.ColumnCount = 2;
        tblMain.RowCount = 6;
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 125F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        for (int i = 0; i < 5; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        var lbl1 = new Label { Dock = DockStyle.Fill, Text = "Ký hiệu đơn vị:", TextAlign = ContentAlignment.MiddleLeft };
        var lbl2 = new Label { Dock = DockStyle.Fill, Text = "Tên đơn vị:", TextAlign = ContentAlignment.MiddleLeft };
        var lbl3 = new Label { Dock = DockStyle.Fill, Text = "Cấp đơn vị:", TextAlign = ContentAlignment.MiddleLeft };
        var lbl4 = new Label { Dock = DockStyle.Fill, Text = "Đơn vị cha:", TextAlign = ContentAlignment.MiddleLeft };
        var lbl5 = new Label { Dock = DockStyle.Fill, Text = "Trạng thái:", TextAlign = ContentAlignment.MiddleLeft };

        txtKyHieu.Dock = DockStyle.Fill;
        txtKyHieu.Margin = new Padding(4, 4, 0, 4);
        txtTen.Dock = DockStyle.Fill;
        txtTen.Margin = new Padding(4, 4, 0, 4);
        cmbCap.Dock = DockStyle.Fill;
        cmbCap.Margin = new Padding(4, 4, 0, 4);
        cmbCap.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbCha.Dock = DockStyle.Fill;
        cmbCha.Margin = new Padding(4, 4, 0, 4);
        cmbCha.DropDownStyle = ComboBoxStyle.DropDownList;
        chkHoatDong.Dock = DockStyle.Fill;
        chkHoatDong.Text = "Đang hoạt động";
        chkHoatDong.Checked = true;
        chkHoatDong.Margin = new Padding(4, 4, 0, 4);

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26);
        btnCancel.Text = "Đóng";
        btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(92, 26);
        btnSave.Text = "Lưu";
        btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(lbl1, 0, 0); tblMain.Controls.Add(txtKyHieu, 1, 0);
        tblMain.Controls.Add(lbl2, 0, 1); tblMain.Controls.Add(txtTen, 1, 1);
        tblMain.Controls.Add(lbl3, 0, 2); tblMain.Controls.Add(cmbCap, 1, 2);
        tblMain.Controls.Add(lbl4, 0, 3); tblMain.Controls.Add(cmbCha, 1, 3);
        tblMain.Controls.Add(lbl5, 0, 4); tblMain.Controls.Add(chkHoatDong, 1, 4);
        tblMain.Controls.Add(pnlButtons, 0, 5);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(450, 228);
        Controls.Add(tblMain);
        Name = "DonViDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
