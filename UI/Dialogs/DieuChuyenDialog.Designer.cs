#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class DieuChuyenDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private Label lblPersonValue = null!;
    private Label lblCurrentUnitValue = null!;
    private ComboBox cmbNewUnit = null!;
    private DateTimePicker dtpThoiDiem = null!;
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
        lblPersonValue = new Label();
        lblCurrentUnitValue = new Label();
        cmbNewUnit = new ComboBox();
        dtpThoiDiem = new DateTimePicker();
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
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 130F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        for (int i = 0; i < 4; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        string[] labels = ["Quân nhân:", "Đơn vị hiện tại:", "Đơn vị điều chuyển:", "Thời điểm hiệu lực:"];
        for (int i = 0; i < labels.Length; i++)
            tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = labels[i], TextAlign = ContentAlignment.MiddleLeft }, 0, i);

        lblPersonValue.Dock = DockStyle.Fill; lblPersonValue.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Bold); lblPersonValue.TextAlign = ContentAlignment.MiddleLeft;
        lblCurrentUnitValue.Dock = DockStyle.Fill; lblCurrentUnitValue.TextAlign = ContentAlignment.MiddleLeft;
        cmbNewUnit.Dock = DockStyle.Fill; cmbNewUnit.Margin = new Padding(4, 4, 0, 4); cmbNewUnit.DropDownStyle = ComboBoxStyle.DropDownList;
        dtpThoiDiem.Dock = DockStyle.Fill; dtpThoiDiem.Margin = new Padding(4, 4, 0, 4); dtpThoiDiem.Format = DateTimePickerFormat.Custom; dtpThoiDiem.CustomFormat = "dd/MM/yyyy HH:mm";

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(108, 26); btnSave.Text = "Điều chuyển"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(lblPersonValue, 1, 0);
        tblMain.Controls.Add(lblCurrentUnitValue, 1, 1);
        tblMain.Controls.Add(cmbNewUnit, 1, 2);
        tblMain.Controls.Add(dtpThoiDiem, 1, 3);
        tblMain.Controls.Add(pnlButtons, 0, 4);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(460, 196);
        Controls.Add(tblMain);
        Name = "DieuChuyenDialog";
        tblMain.ResumeLayout(false);
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
