#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class BaoCaoCaNhanDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private ComboBox cmbViecNho = null!;
    private ComboBox cmbQuanNhan = null!;
    private Label lblNextLanValue = null!;
    private DateTimePicker dtpThucTeLuc = null!;
    private ComboBox cmbKetQua = null!;
    private TextBox txtLyDo = null!;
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
        cmbViecNho = new ComboBox();
        cmbQuanNhan = new ComboBox();
        lblNextLanValue = new Label();
        dtpThucTeLuc = new DateTimePicker();
        cmbKetQua = new ComboBox();
        txtLyDo = new TextBox();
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
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 80F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        string[] labels = ["Việc nhỏ:", "Quân nhân báo cáo:", "Lần báo cáo:", "Thời điểm thực tế:", "Kết quả:", "Lý do (nếu không HT):", "Nội dung báo cáo:"];
        for (int i = 0; i < labels.Length; i++)
            tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = labels[i], TextAlign = i == 6 ? ContentAlignment.TopLeft : ContentAlignment.MiddleLeft, Padding = new Padding(0, i == 6 ? 6 : 0, 0, 0) }, 0, i);

        cmbViecNho.Dock = DockStyle.Fill; cmbViecNho.Margin = new Padding(4, 3, 0, 3); cmbViecNho.DropDownStyle = ComboBoxStyle.DropDownList; cmbViecNho.SelectedIndexChanged += OnViecNhoChanged;
        cmbQuanNhan.Dock = DockStyle.Fill; cmbQuanNhan.Margin = new Padding(4, 3, 0, 3); cmbQuanNhan.DropDownStyle = ComboBoxStyle.DropDownList; cmbQuanNhan.SelectedIndexChanged += OnPersonChanged;
        lblNextLanValue.Dock = DockStyle.Fill; lblNextLanValue.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Bold); lblNextLanValue.ForeColor = Color.FromArgb(30, 78, 121); lblNextLanValue.TextAlign = ContentAlignment.MiddleLeft;
        dtpThucTeLuc.Dock = DockStyle.Fill; dtpThucTeLuc.Margin = new Padding(4, 3, 0, 3); dtpThucTeLuc.Format = DateTimePickerFormat.Custom; dtpThucTeLuc.CustomFormat = "dd/MM/yyyy HH:mm";
        cmbKetQua.Dock = DockStyle.Fill; cmbKetQua.Margin = new Padding(4, 3, 0, 3); cmbKetQua.DropDownStyle = ComboBoxStyle.DropDownList; cmbKetQua.SelectedIndexChanged += OnKetQuaChanged;
        txtLyDo.Dock = DockStyle.Fill; txtLyDo.Margin = new Padding(4, 3, 0, 3);
        txtNoiDung.Dock = DockStyle.Fill; txtNoiDung.Margin = new Padding(4, 3, 0, 3); txtNoiDung.Multiline = true; txtNoiDung.ScrollBars = ScrollBars.Vertical;

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(112, 26); btnSave.Text = "Nộp báo cáo"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(cmbViecNho, 1, 0);
        tblMain.Controls.Add(cmbQuanNhan, 1, 1);
        tblMain.Controls.Add(lblNextLanValue, 1, 2);
        tblMain.Controls.Add(dtpThucTeLuc, 1, 3);
        tblMain.Controls.Add(cmbKetQua, 1, 4);
        tblMain.Controls.Add(txtLyDo, 1, 5);
        tblMain.Controls.Add(txtNoiDung, 1, 6);
        tblMain.Controls.Add(pnlButtons, 0, 7);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(520, 330);
        Controls.Add(tblMain);
        Name = "BaoCaoCaNhanDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
