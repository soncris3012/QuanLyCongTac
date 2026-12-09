#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class CongViecDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private TextBox txtSo = null!;
    private ComboBox cmbLoai = null!;
    private ComboBox cmbKeHoach = null!;
    private ComboBox cmbDonVi = null!;
    private TextBox txtTen = null!;
    private ComboBox cmbCheDo = null!;
    private DateTimePicker dtpBatDau = null!;
    private DateTimePicker dtpKetThuc = null!;
    private TextBox txtNoiDung = null!;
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
        txtSo = new TextBox();
        cmbLoai = new ComboBox();
        cmbKeHoach = new ComboBox();
        cmbDonVi = new ComboBox();
        txtTen = new TextBox();
        cmbCheDo = new ComboBox();
        dtpBatDau = new DateTimePicker();
        dtpKetThuc = new DateTimePicker();
        txtNoiDung = new TextBox();
        pnlButtons = new FlowLayoutPanel();
        btnSave = new Button();
        btnCancel = new Button();

        tblMain.SuspendLayout();
        pnlButtons.SuspendLayout();
        SuspendLayout();

        tblMain.Dock = DockStyle.Fill;
        tblMain.Padding = new Padding(14);
        tblMain.ColumnCount = 2;
        tblMain.RowCount = 10;
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 130F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        for (int i = 0; i < 8; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 30F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 76F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        string[] labels = ["Số công việc:", "Loại công việc:", "Thuộc kế hoạch:", "Đơn vị quản lý:", "Tên công việc:", "Chế độ đánh giá:", "Bắt đầu:", "Kết thúc:", "Nội dung:"];
        for (int i = 0; i < labels.Length; i++)
            tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = labels[i], TextAlign = i == 8 ? ContentAlignment.TopLeft : ContentAlignment.MiddleLeft, Padding = new Padding(0, i == 8 ? 6 : 0, 0, 0) }, 0, i);

        txtSo.Dock = DockStyle.Fill; txtSo.Margin = new Padding(4, 3, 0, 3);
        cmbLoai.Dock = DockStyle.Fill; cmbLoai.Margin = new Padding(4, 3, 0, 3); cmbLoai.DropDownStyle = ComboBoxStyle.DropDownList; cmbLoai.SelectedIndexChanged += OnLoaiChanged;
        cmbKeHoach.Dock = DockStyle.Fill; cmbKeHoach.Margin = new Padding(4, 3, 0, 3); cmbKeHoach.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbDonVi.Dock = DockStyle.Fill; cmbDonVi.Margin = new Padding(4, 3, 0, 3); cmbDonVi.DropDownStyle = ComboBoxStyle.DropDownList;
        txtTen.Dock = DockStyle.Fill; txtTen.Margin = new Padding(4, 3, 0, 3);
        cmbCheDo.Dock = DockStyle.Fill; cmbCheDo.Margin = new Padding(4, 3, 0, 3); cmbCheDo.DropDownStyle = ComboBoxStyle.DropDownList;
        dtpBatDau.Dock = DockStyle.Fill; dtpBatDau.Margin = new Padding(4, 3, 0, 3); dtpBatDau.Format = DateTimePickerFormat.Custom; dtpBatDau.CustomFormat = "dd/MM/yyyy HH:mm";
        dtpKetThuc.Dock = DockStyle.Fill; dtpKetThuc.Margin = new Padding(4, 3, 0, 3); dtpKetThuc.Format = DateTimePickerFormat.Custom; dtpKetThuc.CustomFormat = "dd/MM/yyyy HH:mm";
        txtNoiDung.Dock = DockStyle.Fill; txtNoiDung.Margin = new Padding(4, 3, 0, 3); txtNoiDung.Multiline = true; txtNoiDung.ScrollBars = ScrollBars.Vertical;

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(92, 26); btnSave.Text = "Lưu"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(txtSo, 1, 0);
        tblMain.Controls.Add(cmbLoai, 1, 1);
        tblMain.Controls.Add(cmbKeHoach, 1, 2);
        tblMain.Controls.Add(cmbDonVi, 1, 3);
        tblMain.Controls.Add(txtTen, 1, 4);
        tblMain.Controls.Add(cmbCheDo, 1, 5);
        tblMain.Controls.Add(dtpBatDau, 1, 6);
        tblMain.Controls.Add(dtpKetThuc, 1, 7);
        tblMain.Controls.Add(txtNoiDung, 1, 8);
        tblMain.Controls.Add(pnlButtons, 0, 9);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(520, 386);
        Controls.Add(tblMain);
        Name = "CongViecDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
