#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class CapQuyenDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private ComboBox cmbTaiKhoan = null!;
    private ComboBox cmbChucNang = null!;
    private ComboBox cmbDonViPhamVi = null!;
    private CheckBox chkCapDuoi = null!;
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
        cmbTaiKhoan = new ComboBox();
        cmbChucNang = new ComboBox();
        cmbDonViPhamVi = new ComboBox();
        chkCapDuoi = new CheckBox();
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
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 130F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        for (int i = 0; i < 4; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Tài khoản:", TextAlign = ContentAlignment.MiddleLeft }, 0, 0);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Chức năng:", TextAlign = ContentAlignment.MiddleLeft }, 0, 1);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Đơn vị phạm vi:", TextAlign = ContentAlignment.MiddleLeft }, 0, 2);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Kế thừa:", TextAlign = ContentAlignment.MiddleLeft }, 0, 3);

        cmbTaiKhoan.Dock = DockStyle.Fill; cmbTaiKhoan.Margin = new Padding(4, 4, 0, 4); cmbTaiKhoan.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbChucNang.Dock = DockStyle.Fill; cmbChucNang.Margin = new Padding(4, 4, 0, 4); cmbChucNang.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbDonViPhamVi.Dock = DockStyle.Fill; cmbDonViPhamVi.Margin = new Padding(4, 4, 0, 4); cmbDonViPhamVi.DropDownStyle = ComboBoxStyle.DropDownList;
        chkCapDuoi.Dock = DockStyle.Fill; chkCapDuoi.Text = "Áp dụng cho toàn bộ đơn vị cấp dưới"; chkCapDuoi.Checked = true; chkCapDuoi.Margin = new Padding(4, 4, 0, 4);

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(96, 26); btnSave.Text = "Cấp quyền"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(cmbTaiKhoan, 1, 0);
        tblMain.Controls.Add(cmbChucNang, 1, 1);
        tblMain.Controls.Add(cmbDonViPhamVi, 1, 2);
        tblMain.Controls.Add(chkCapDuoi, 1, 3);
        tblMain.Controls.Add(pnlButtons, 0, 4);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(460, 198);
        Controls.Add(tblMain);
        Name = "CapQuyenDialog";
        tblMain.ResumeLayout(false);
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
