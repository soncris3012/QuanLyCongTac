#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class LichDinhKyDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private ComboBox cmbMau = null!;
    private ComboBox cmbDonVi = null!;
    private ComboBox cmbThu = null!;
    private DateTimePicker dtpGioBatDau = null!;
    private DateTimePicker dtpGioKetThuc = null!;
    private DateTimePicker dtpTuNgay = null!;
    private FlowLayoutPanel pnlDenNgay = null!;
    private CheckBox chkDenNgay = null!;
    private DateTimePicker dtpDenNgay = null!;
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
        cmbMau = new ComboBox();
        cmbDonVi = new ComboBox();
        cmbThu = new ComboBox();
        dtpGioBatDau = new DateTimePicker();
        dtpGioKetThuc = new DateTimePicker();
        dtpTuNgay = new DateTimePicker();
        pnlDenNgay = new FlowLayoutPanel();
        chkDenNgay = new CheckBox();
        dtpDenNgay = new DateTimePicker();
        chkHoatDong = new CheckBox();
        pnlButtons = new FlowLayoutPanel();
        btnSave = new Button();
        btnCancel = new Button();

        tblMain.SuspendLayout();
        pnlDenNgay.SuspendLayout();
        pnlButtons.SuspendLayout();
        SuspendLayout();

        tblMain.Dock = DockStyle.Fill;
        tblMain.Padding = new Padding(14);
        tblMain.ColumnCount = 2;
        tblMain.RowCount = 9;
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 125F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        for (int i = 0; i < 8; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 30F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        string[] labels = ["Mẫu công việc:", "Đơn vị thực hiện:", "Thứ trong tuần:", "Giờ bắt đầu:", "Giờ kết thúc:", "Hiệu lực từ ngày:", "Đến ngày:", "Trạng thái:"];
        for (int i = 0; i < labels.Length; i++)
            tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = labels[i], TextAlign = ContentAlignment.MiddleLeft }, 0, i);

        cmbMau.Dock = DockStyle.Fill; cmbMau.Margin = new Padding(4, 3, 0, 3); cmbMau.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbDonVi.Dock = DockStyle.Fill; cmbDonVi.Margin = new Padding(4, 3, 0, 3); cmbDonVi.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbThu.Dock = DockStyle.Fill; cmbThu.Margin = new Padding(4, 3, 0, 3); cmbThu.DropDownStyle = ComboBoxStyle.DropDownList;

        dtpGioBatDau.Dock = DockStyle.Fill; dtpGioBatDau.Margin = new Padding(4, 3, 0, 3);
        dtpGioBatDau.Format = DateTimePickerFormat.Custom; dtpGioBatDau.CustomFormat = "HH:mm"; dtpGioBatDau.ShowUpDown = true;

        dtpGioKetThuc.Dock = DockStyle.Fill; dtpGioKetThuc.Margin = new Padding(4, 3, 0, 3);
        dtpGioKetThuc.Format = DateTimePickerFormat.Custom; dtpGioKetThuc.CustomFormat = "HH:mm"; dtpGioKetThuc.ShowUpDown = true;

        dtpTuNgay.Dock = DockStyle.Fill; dtpTuNgay.Margin = new Padding(4, 3, 0, 3);
        dtpTuNgay.Format = DateTimePickerFormat.Custom; dtpTuNgay.CustomFormat = "dd/MM/yyyy";

        pnlDenNgay.Dock = DockStyle.Fill;
        pnlDenNgay.FlowDirection = FlowDirection.LeftToRight;
        pnlDenNgay.Margin = new Padding(4, 2, 0, 2);
        chkDenNgay.AutoSize = true; chkDenNgay.Text = "Có ngày kết thúc"; chkDenNgay.Margin = new Padding(0, 4, 8, 0);
        chkDenNgay.CheckedChanged += (_, _) => dtpDenNgay.Enabled = chkDenNgay.Checked;
        dtpDenNgay.Width = 140; dtpDenNgay.Format = DateTimePickerFormat.Custom; dtpDenNgay.CustomFormat = "dd/MM/yyyy";
        pnlDenNgay.Controls.Add(chkDenNgay);
        pnlDenNgay.Controls.Add(dtpDenNgay);

        chkHoatDong.Dock = DockStyle.Fill; chkHoatDong.Text = "Đang hoạt động"; chkHoatDong.Checked = true; chkHoatDong.Margin = new Padding(4, 3, 0, 3);

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(92, 26); btnSave.Text = "Lưu"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(cmbMau, 1, 0);
        tblMain.Controls.Add(cmbDonVi, 1, 1);
        tblMain.Controls.Add(cmbThu, 1, 2);
        tblMain.Controls.Add(dtpGioBatDau, 1, 3);
        tblMain.Controls.Add(dtpGioKetThuc, 1, 4);
        tblMain.Controls.Add(dtpTuNgay, 1, 5);
        tblMain.Controls.Add(pnlDenNgay, 1, 6);
        tblMain.Controls.Add(chkHoatDong, 1, 7);
        tblMain.Controls.Add(pnlButtons, 0, 8);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(490, 316);
        Controls.Add(tblMain);
        Name = "LichDinhKyDialog";
        tblMain.ResumeLayout(false);
        pnlDenNgay.ResumeLayout(false);
        pnlDenNgay.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
