#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class KeHoachDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private TextBox txtSo = null!;
    private TextBox txtTen = null!;
    private ComboBox cmbDonVi = null!;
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
        txtTen = new TextBox();
        cmbDonVi = new ComboBox();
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
        tblMain.RowCount = 7;
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 120F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        for (int i = 0; i < 5; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 84F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        string[] labels = ["Số kế hoạch:", "Tên kế hoạch:", "Đơn vị lập:", "Bắt đầu:", "Kết thúc:", "Nội dung:"];
        for (int i = 0; i < labels.Length; i++)
            tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = labels[i], TextAlign = i == 5 ? ContentAlignment.TopLeft : ContentAlignment.MiddleLeft, Padding = new Padding(0, i == 5 ? 6 : 0, 0, 0) }, 0, i);

        txtSo.Dock = DockStyle.Fill; txtSo.Margin = new Padding(4, 4, 0, 4);
        txtTen.Dock = DockStyle.Fill; txtTen.Margin = new Padding(4, 4, 0, 4);
        cmbDonVi.Dock = DockStyle.Fill; cmbDonVi.Margin = new Padding(4, 4, 0, 4); cmbDonVi.DropDownStyle = ComboBoxStyle.DropDownList;
        dtpBatDau.Dock = DockStyle.Fill; dtpBatDau.Margin = new Padding(4, 4, 0, 4); dtpBatDau.Format = DateTimePickerFormat.Custom; dtpBatDau.CustomFormat = "dd/MM/yyyy";
        dtpKetThuc.Dock = DockStyle.Fill; dtpKetThuc.Margin = new Padding(4, 4, 0, 4); dtpKetThuc.Format = DateTimePickerFormat.Custom; dtpKetThuc.CustomFormat = "dd/MM/yyyy";
        txtNoiDung.Dock = DockStyle.Fill; txtNoiDung.Margin = new Padding(4, 4, 0, 4); txtNoiDung.Multiline = true; txtNoiDung.ScrollBars = ScrollBars.Vertical;

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(92, 26); btnSave.Text = "Lưu"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(txtSo, 1, 0);
        tblMain.Controls.Add(txtTen, 1, 1);
        tblMain.Controls.Add(cmbDonVi, 1, 2);
        tblMain.Controls.Add(dtpBatDau, 1, 3);
        tblMain.Controls.Add(dtpKetThuc, 1, 4);
        tblMain.Controls.Add(txtNoiDung, 1, 5);
        tblMain.Controls.Add(pnlButtons, 0, 6);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(500, 312);
        Controls.Add(tblMain);
        Name = "KeHoachDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
