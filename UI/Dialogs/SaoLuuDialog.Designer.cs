#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class SaoLuuDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private ComboBox cmbLoai = null!;
    private TextBox txtViTriTep = null!;
    private TextBox txtMaKiemTra = null!;
    private CheckBox chkThanhCong = null!;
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
        cmbLoai = new ComboBox();
        txtViTriTep = new TextBox();
        txtMaKiemTra = new TextBox();
        chkThanhCong = new CheckBox();
        pnlButtons = new FlowLayoutPanel();
        btnSave = new Button();
        btnCancel = new Button();

        tblMain.SuspendLayout();
        pnlButtons.SuspendLayout();
        SuspendLayout();

        tblMain.Dock = DockStyle.Fill;
        tblMain.Padding = new Padding(14);
        tblMain.ColumnCount = 2;
        tblMain.RowCount = 5;
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 125F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        for (int i = 0; i < 4; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Loại sao lưu:", TextAlign = ContentAlignment.MiddleLeft }, 0, 0);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Đường dẫn tệp:", TextAlign = ContentAlignment.MiddleLeft }, 0, 1);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Mã kiểm tra (SHA):", TextAlign = ContentAlignment.MiddleLeft }, 0, 2);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Kết quả:", TextAlign = ContentAlignment.MiddleLeft }, 0, 3);

        cmbLoai.Dock = DockStyle.Fill; cmbLoai.Margin = new Padding(4, 4, 0, 4); cmbLoai.DropDownStyle = ComboBoxStyle.DropDownList;
        txtViTriTep.Dock = DockStyle.Fill; txtViTriTep.Margin = new Padding(4, 4, 0, 4);
        txtMaKiemTra.Dock = DockStyle.Fill; txtMaKiemTra.Margin = new Padding(4, 4, 0, 4);
        chkThanhCong.Dock = DockStyle.Fill; chkThanhCong.Text = "Thực hiện thành công"; chkThanhCong.Checked = true; chkThanhCong.Margin = new Padding(4, 4, 0, 4);

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(108, 26); btnSave.Text = "Thực hiện"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(cmbLoai, 1, 0);
        tblMain.Controls.Add(txtViTriTep, 1, 1);
        tblMain.Controls.Add(txtMaKiemTra, 1, 2);
        tblMain.Controls.Add(chkThanhCong, 1, 3);
        tblMain.Controls.Add(pnlButtons, 0, 4);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(480, 198);
        Controls.Add(tblMain);
        Name = "SaoLuuDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
