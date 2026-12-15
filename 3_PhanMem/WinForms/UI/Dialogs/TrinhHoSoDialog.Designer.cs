#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class TrinhHoSoDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private Label lblTargetValue = null!;
    private ComboBox cmbDonViNhan = null!;
    private FlowLayoutPanel pnlButtons = null!;
    private Button btnSubmit = null!;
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
        lblTargetValue = new Label();
        cmbDonViNhan = new ComboBox();
        pnlButtons = new FlowLayoutPanel();
        btnSubmit = new Button();
        btnCancel = new Button();

        tblMain.SuspendLayout();
        pnlButtons.SuspendLayout();
        SuspendLayout();

        tblMain.Dock = DockStyle.Fill;
        tblMain.Padding = new Padding(14);
        tblMain.ColumnCount = 2;
        tblMain.RowCount = 3;
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 125F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 36F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 34F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Đối tượng trình:", TextAlign = ContentAlignment.MiddleLeft }, 0, 0);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Đơn vị nhận hồ sơ:", TextAlign = ContentAlignment.MiddleLeft }, 0, 1);

        lblTargetValue.Dock = DockStyle.Fill; lblTargetValue.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Bold); lblTargetValue.TextAlign = ContentAlignment.MiddleLeft;
        cmbDonViNhan.Dock = DockStyle.Fill; cmbDonViNhan.Margin = new Padding(4, 5, 0, 5); cmbDonViNhan.DropDownStyle = ComboBoxStyle.DropDownList;

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSubmit.Size = new Size(105, 26); btnSubmit.Text = "Trình hồ sơ"; btnSubmit.Click += OnSubmitClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSubmit);

        tblMain.Controls.Add(lblTargetValue, 1, 0);
        tblMain.Controls.Add(cmbDonViNhan, 1, 1);
        tblMain.Controls.Add(pnlButtons, 0, 2);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSubmit;
        CancelButton = btnCancel;
        ClientSize = new Size(460, 144);
        Controls.Add(tblMain);
        Name = "TrinhHoSoDialog";
        tblMain.ResumeLayout(false);
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
