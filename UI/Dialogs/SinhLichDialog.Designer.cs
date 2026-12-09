#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class SinhLichDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private DateTimePicker dtpTuNgay = null!;
    private DateTimePicker dtpDenNgay = null!;
    private ComboBox cmbDonVi = null!;
    private CheckBox chkTuDongGiao = null!;
    private FlowLayoutPanel pnlButtons = null!;
    private Button btnGenerate = null!;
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
        dtpTuNgay = new DateTimePicker();
        dtpDenNgay = new DateTimePicker();
        cmbDonVi = new ComboBox();
        chkTuDongGiao = new CheckBox();
        pnlButtons = new FlowLayoutPanel();
        btnGenerate = new Button();
        btnCancel = new Button();

        tblMain.SuspendLayout();
        pnlButtons.SuspendLayout();
        SuspendLayout();

        tblMain.Dock = DockStyle.Fill;
        tblMain.Padding = new Padding(14);
        tblMain.ColumnCount = 2;
        tblMain.RowCount = 5;
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 120F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        for (int i = 0; i < 4; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Từ ngày:", TextAlign = ContentAlignment.MiddleLeft }, 0, 0);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Đến ngày:", TextAlign = ContentAlignment.MiddleLeft }, 0, 1);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Đơn vị áp dụng:", TextAlign = ContentAlignment.MiddleLeft }, 0, 2);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Phân công:", TextAlign = ContentAlignment.MiddleLeft }, 0, 3);

        dtpTuNgay.Dock = DockStyle.Fill; dtpTuNgay.Margin = new Padding(4, 4, 0, 4); dtpTuNgay.Format = DateTimePickerFormat.Custom; dtpTuNgay.CustomFormat = "dd/MM/yyyy";
        dtpDenNgay.Dock = DockStyle.Fill; dtpDenNgay.Margin = new Padding(4, 4, 0, 4); dtpDenNgay.Format = DateTimePickerFormat.Custom; dtpDenNgay.CustomFormat = "dd/MM/yyyy";
        cmbDonVi.Dock = DockStyle.Fill; cmbDonVi.Margin = new Padding(4, 4, 0, 4); cmbDonVi.DropDownStyle = ComboBoxStyle.DropDownList;
        chkTuDongGiao.Dock = DockStyle.Fill; chkTuDongGiao.Text = "Tự động giao đơn vị Chủ trì theo lịch"; chkTuDongGiao.Checked = true; chkTuDongGiao.Margin = new Padding(4, 4, 0, 4);

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnGenerate.Size = new Size(118, 26); btnGenerate.Text = "Sinh công việc"; btnGenerate.Click += OnGenerateClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnGenerate);

        tblMain.Controls.Add(dtpTuNgay, 1, 0);
        tblMain.Controls.Add(dtpDenNgay, 1, 1);
        tblMain.Controls.Add(cmbDonVi, 1, 2);
        tblMain.Controls.Add(chkTuDongGiao, 1, 3);
        tblMain.Controls.Add(pnlButtons, 0, 4);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnGenerate;
        CancelButton = btnCancel;
        ClientSize = new Size(460, 198);
        Controls.Add(tblMain);
        Name = "SinhLichDialog";
        tblMain.ResumeLayout(false);
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
