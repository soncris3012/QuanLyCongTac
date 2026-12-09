#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class QuanNhanDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private TextBox txtSoHieu = null!;
    private TextBox txtHoTen = null!;
    private ComboBox cmbCapBac = null!;
    private ComboBox cmbChucVu = null!;
    private ComboBox cmbDonVi = null!;
    private DateTimePicker dtpTuLuc = null!;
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
        txtSoHieu = new TextBox();
        txtHoTen = new TextBox();
        cmbCapBac = new ComboBox();
        cmbChucVu = new ComboBox();
        cmbDonVi = new ComboBox();
        dtpTuLuc = new DateTimePicker();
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
        tblMain.RowCount = 8;
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 130F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        for (int i = 0; i < 7; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        string[] labels = ["Số hiệu:", "Họ và tên:", "Cấp bậc:", "Chức vụ:", "Đơn vị biên chế:", "Từ thời điểm:", "Trạng thái:"];
        for (int i = 0; i < labels.Length; i++)
            tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = labels[i], TextAlign = ContentAlignment.MiddleLeft }, 0, i);

        txtSoHieu.Dock = DockStyle.Fill; txtSoHieu.Margin = new Padding(4, 4, 0, 4);
        txtHoTen.Dock = DockStyle.Fill; txtHoTen.Margin = new Padding(4, 4, 0, 4);
        cmbCapBac.Dock = DockStyle.Fill; cmbCapBac.Margin = new Padding(4, 4, 0, 4); cmbCapBac.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbChucVu.Dock = DockStyle.Fill; cmbChucVu.Margin = new Padding(4, 4, 0, 4); cmbChucVu.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbDonVi.Dock = DockStyle.Fill; cmbDonVi.Margin = new Padding(4, 4, 0, 4); cmbDonVi.DropDownStyle = ComboBoxStyle.DropDownList;
        dtpTuLuc.Dock = DockStyle.Fill; dtpTuLuc.Margin = new Padding(4, 4, 0, 4); dtpTuLuc.Format = DateTimePickerFormat.Custom; dtpTuLuc.CustomFormat = "dd/MM/yyyy";
        chkHoatDong.Dock = DockStyle.Fill; chkHoatDong.Text = "Đang công tác tại đơn vị"; chkHoatDong.Checked = true; chkHoatDong.Margin = new Padding(4, 4, 0, 4);

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(100, 26); btnSave.Text = "Lưu quân nhân"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(txtSoHieu, 1, 0);
        tblMain.Controls.Add(txtHoTen, 1, 1);
        tblMain.Controls.Add(cmbCapBac, 1, 2);
        tblMain.Controls.Add(cmbChucVu, 1, 3);
        tblMain.Controls.Add(cmbDonVi, 1, 4);
        tblMain.Controls.Add(dtpTuLuc, 1, 5);
        tblMain.Controls.Add(chkHoatDong, 1, 6);
        tblMain.Controls.Add(pnlButtons, 0, 7);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(470, 294);
        Controls.Add(tblMain);
        Name = "QuanNhanDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
