#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class NhanXetCaNhanDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private Label lblBaoCaoValue = null!;
    private ComboBox cmbQuanNhan = null!;
    private ComboBox cmbLoai = null!;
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
        lblBaoCaoValue = new Label();
        cmbQuanNhan = new ComboBox();
        cmbLoai = new ComboBox();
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
        tblMain.RowCount = 5;
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 125F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        for (int i = 0; i < 3; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 84F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Thuộc báo cáo:", TextAlign = ContentAlignment.MiddleLeft }, 0, 0);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Quân nhân:", TextAlign = ContentAlignment.MiddleLeft }, 0, 1);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Loại nhận xét:", TextAlign = ContentAlignment.MiddleLeft }, 0, 2);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Nội dung nhận xét:", TextAlign = ContentAlignment.TopLeft, Padding = new Padding(0, 6, 0, 0) }, 0, 3);

        lblBaoCaoValue.Dock = DockStyle.Fill; lblBaoCaoValue.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Bold); lblBaoCaoValue.TextAlign = ContentAlignment.MiddleLeft;
        cmbQuanNhan.Dock = DockStyle.Fill; cmbQuanNhan.Margin = new Padding(4, 4, 0, 4); cmbQuanNhan.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbLoai.Dock = DockStyle.Fill; cmbLoai.Margin = new Padding(4, 4, 0, 4); cmbLoai.DropDownStyle = ComboBoxStyle.DropDownList;
        txtNoiDung.Dock = DockStyle.Fill; txtNoiDung.Margin = new Padding(4, 4, 0, 4); txtNoiDung.Multiline = true; txtNoiDung.ScrollBars = ScrollBars.Vertical;

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(105, 26); btnSave.Text = "Lưu nhận xét"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(lblBaoCaoValue, 1, 0);
        tblMain.Controls.Add(cmbQuanNhan, 1, 1);
        tblMain.Controls.Add(cmbLoai, 1, 2);
        tblMain.Controls.Add(txtNoiDung, 1, 3);
        tblMain.Controls.Add(pnlButtons, 0, 4);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(490, 250);
        Controls.Add(tblMain);
        Name = "NhanXetCaNhanDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
