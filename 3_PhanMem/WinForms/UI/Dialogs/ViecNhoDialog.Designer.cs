#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class ViecNhoDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private Label lblCongViecValue = null!;
    private ComboBox cmbDonVi = null!;
    private ComboBox cmbViecCha = null!;
    private TextBox txtTen = null!;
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
        lblCongViecValue = new Label();
        cmbDonVi = new ComboBox();
        cmbViecCha = new ComboBox();
        txtTen = new TextBox();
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
        tblMain.RowCount = 8;
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 130F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        for (int i = 0; i < 6; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 30F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 76F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        string[] labels = ["Thuộc công việc:", "Đơn vị thực hiện:", "Việc nhỏ cha:", "Tên việc nhỏ:", "Bắt đầu:", "Kết thúc:", "Nội dung chi tiết:"];
        for (int i = 0; i < labels.Length; i++)
            tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = labels[i], TextAlign = i == 6 ? ContentAlignment.TopLeft : ContentAlignment.MiddleLeft, Padding = new Padding(0, i == 6 ? 6 : 0, 0, 0) }, 0, i);

        lblCongViecValue.Dock = DockStyle.Fill; lblCongViecValue.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Bold); lblCongViecValue.TextAlign = ContentAlignment.MiddleLeft;
        cmbDonVi.Dock = DockStyle.Fill; cmbDonVi.Margin = new Padding(4, 3, 0, 3); cmbDonVi.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbViecCha.Dock = DockStyle.Fill; cmbViecCha.Margin = new Padding(4, 3, 0, 3); cmbViecCha.DropDownStyle = ComboBoxStyle.DropDownList;
        txtTen.Dock = DockStyle.Fill; txtTen.Margin = new Padding(4, 3, 0, 3);
        dtpBatDau.Dock = DockStyle.Fill; dtpBatDau.Margin = new Padding(4, 3, 0, 3); dtpBatDau.Format = DateTimePickerFormat.Custom; dtpBatDau.CustomFormat = "dd/MM/yyyy HH:mm";
        dtpKetThuc.Dock = DockStyle.Fill; dtpKetThuc.Margin = new Padding(4, 3, 0, 3); dtpKetThuc.Format = DateTimePickerFormat.Custom; dtpKetThuc.CustomFormat = "dd/MM/yyyy HH:mm";
        txtNoiDung.Dock = DockStyle.Fill; txtNoiDung.Margin = new Padding(4, 3, 0, 3); txtNoiDung.Multiline = true; txtNoiDung.ScrollBars = ScrollBars.Vertical;

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(105, 26); btnSave.Text = "Tạo việc nhỏ"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(lblCongViecValue, 1, 0);
        tblMain.Controls.Add(cmbDonVi, 1, 1);
        tblMain.Controls.Add(cmbViecCha, 1, 2);
        tblMain.Controls.Add(txtTen, 1, 3);
        tblMain.Controls.Add(dtpBatDau, 1, 4);
        tblMain.Controls.Add(dtpKetThuc, 1, 5);
        tblMain.Controls.Add(txtNoiDung, 1, 6);
        tblMain.Controls.Add(pnlButtons, 0, 7);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(510, 326);
        Controls.Add(tblMain);
        Name = "ViecNhoDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
