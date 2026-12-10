#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class PhanCongCaNhanDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private Label lblViecNhoValue = null!;
    private Label lblKhungGioValue = null!;
    private ComboBox cmbDonViFilter = null!;
    private ComboBox cmbQuanNhan = null!;
    private Label lblXungDotValue = null!;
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
        lblViecNhoValue = new Label();
        lblKhungGioValue = new Label();
        cmbDonViFilter = new ComboBox();
        cmbQuanNhan = new ComboBox();
        lblXungDotValue = new Label();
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
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 130F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        for (int i = 0; i < 4; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 30F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 48F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        string[] labels = ["Việc nhỏ:", "Khung thời gian:", "Lọc theo đơn vị:", "Chọn quân nhân:", "Kiểm tra lịch bận:"];
        for (int i = 0; i < labels.Length; i++)
            tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = labels[i], TextAlign = i == 4 ? ContentAlignment.TopLeft : ContentAlignment.MiddleLeft, Padding = new Padding(0, i == 4 ? 6 : 0, 0, 0) }, 0, i);

        lblViecNhoValue.Dock = DockStyle.Fill; lblViecNhoValue.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Bold); lblViecNhoValue.TextAlign = ContentAlignment.MiddleLeft;
        lblKhungGioValue.Dock = DockStyle.Fill; lblKhungGioValue.TextAlign = ContentAlignment.MiddleLeft;
        cmbDonViFilter.Dock = DockStyle.Fill; cmbDonViFilter.Margin = new Padding(4, 3, 0, 3); cmbDonViFilter.DropDownStyle = ComboBoxStyle.DropDownList; cmbDonViFilter.SelectedIndexChanged += OnUnitFilterChanged;
        cmbQuanNhan.Dock = DockStyle.Fill; cmbQuanNhan.Margin = new Padding(4, 3, 0, 3); cmbQuanNhan.DropDownStyle = ComboBoxStyle.DropDownList; cmbQuanNhan.SelectedIndexChanged += OnPersonChanged;

        lblXungDotValue.Dock = DockStyle.Fill;
        lblXungDotValue.Margin = new Padding(4, 4, 0, 4);
        lblXungDotValue.Padding = new Padding(6, 4, 6, 4);
        lblXungDotValue.BorderStyle = BorderStyle.FixedSingle;
        lblXungDotValue.BackColor = Color.FromArgb(248, 250, 252);
        lblXungDotValue.TextAlign = ContentAlignment.MiddleLeft;

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(105, 26); btnSave.Text = "Phân công"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(lblViecNhoValue, 1, 0);
        tblMain.Controls.Add(lblKhungGioValue, 1, 1);
        tblMain.Controls.Add(cmbDonViFilter, 1, 2);
        tblMain.Controls.Add(cmbQuanNhan, 1, 3);
        tblMain.Controls.Add(lblXungDotValue, 1, 4);
        tblMain.Controls.Add(pnlButtons, 0, 5);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(520, 240);
        Controls.Add(tblMain);
        Name = "PhanCongCaNhanDialog";
        tblMain.ResumeLayout(false);
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
