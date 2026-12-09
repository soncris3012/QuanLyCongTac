#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class LichBanDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private ComboBox cmbQuanNhan = null!;
    private ComboBox cmbLoaiBan = null!;
    private DateTimePicker dtpBatDau = null!;
    private DateTimePicker dtpKetThuc = null!;
    private TextBox txtLyDo = null!;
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
        cmbQuanNhan = new ComboBox();
        cmbLoaiBan = new ComboBox();
        dtpBatDau = new DateTimePicker();
        dtpKetThuc = new DateTimePicker();
        txtLyDo = new TextBox();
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
        for (int i = 0; i < 4; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 76F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        string[] labels = ["Quân nhân:", "Mức độ bận:", "Bắt đầu bận:", "Kết thúc bận:", "Lý do:"];
        for (int i = 0; i < labels.Length; i++)
            tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = labels[i], TextAlign = i == 4 ? ContentAlignment.TopLeft : ContentAlignment.MiddleLeft, Padding = new Padding(0, i == 4 ? 6 : 0, 0, 0) }, 0, i);

        cmbQuanNhan.Dock = DockStyle.Fill; cmbQuanNhan.Margin = new Padding(4, 4, 0, 4); cmbQuanNhan.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbLoaiBan.Dock = DockStyle.Fill; cmbLoaiBan.Margin = new Padding(4, 4, 0, 4); cmbLoaiBan.DropDownStyle = ComboBoxStyle.DropDownList;
        dtpBatDau.Dock = DockStyle.Fill; dtpBatDau.Margin = new Padding(4, 4, 0, 4); dtpBatDau.Format = DateTimePickerFormat.Custom; dtpBatDau.CustomFormat = "dd/MM/yyyy HH:mm";
        dtpKetThuc.Dock = DockStyle.Fill; dtpKetThuc.Margin = new Padding(4, 4, 0, 4); dtpKetThuc.Format = DateTimePickerFormat.Custom; dtpKetThuc.CustomFormat = "dd/MM/yyyy HH:mm";
        txtLyDo.Dock = DockStyle.Fill; txtLyDo.Margin = new Padding(4, 4, 0, 4); txtLyDo.Multiline = true; txtLyDo.ScrollBars = ScrollBars.Vertical;

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(105, 26); btnSave.Text = "Lưu lịch bận"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(cmbQuanNhan, 1, 0);
        tblMain.Controls.Add(cmbLoaiBan, 1, 1);
        tblMain.Controls.Add(dtpBatDau, 1, 2);
        tblMain.Controls.Add(dtpKetThuc, 1, 3);
        tblMain.Controls.Add(txtLyDo, 1, 4);
        tblMain.Controls.Add(pnlButtons, 0, 5);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(490, 272);
        Controls.Add(tblMain);
        Name = "LichBanDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
