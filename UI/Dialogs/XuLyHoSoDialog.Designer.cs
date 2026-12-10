#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class XuLyHoSoDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private Label lblTargetValue = null!;
    private Label lblActionValue = null!;
    private ComboBox cmbDonViXuLy = null!;
    private ComboBox cmbDonViNhan = null!;
    private TextBox txtYKien = null!;
    private FlowLayoutPanel pnlButtons = null!;
    private Button btnConfirm = null!;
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
        lblActionValue = new Label();
        cmbDonViXuLy = new ComboBox();
        cmbDonViNhan = new ComboBox();
        txtYKien = new TextBox();
        pnlButtons = new FlowLayoutPanel();
        btnConfirm = new Button();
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
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 80F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        string[] labels = ["Hồ sơ:", "Hành động:", "Đơn vị xử lý:", "Đơn vị tiếp nhận:", "Ý kiến / Ghi chú:"];
        for (int i = 0; i < labels.Length; i++)
            tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = labels[i], TextAlign = i == 4 ? ContentAlignment.TopLeft : ContentAlignment.MiddleLeft, Padding = new Padding(0, i == 4 ? 6 : 0, 0, 0) }, 0, i);

        lblTargetValue.Dock = DockStyle.Fill; lblTargetValue.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Bold); lblTargetValue.TextAlign = ContentAlignment.MiddleLeft;
        lblActionValue.Dock = DockStyle.Fill; lblActionValue.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Bold); lblActionValue.TextAlign = ContentAlignment.MiddleLeft;
        cmbDonViXuLy.Dock = DockStyle.Fill; cmbDonViXuLy.Margin = new Padding(4, 3, 0, 3); cmbDonViXuLy.DropDownStyle = ComboBoxStyle.DropDownList; cmbDonViXuLy.SelectedIndexChanged += OnDonViXuLyChanged;
        cmbDonViNhan.Dock = DockStyle.Fill; cmbDonViNhan.Margin = new Padding(4, 3, 0, 3); cmbDonViNhan.DropDownStyle = ComboBoxStyle.DropDownList;
        txtYKien.Dock = DockStyle.Fill; txtYKien.Margin = new Padding(4, 3, 0, 3); txtYKien.Multiline = true; txtYKien.ScrollBars = ScrollBars.Vertical;

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnConfirm.Size = new Size(105, 26); btnConfirm.Text = "Xác nhận"; btnConfirm.Click += OnConfirmClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnConfirm);

        tblMain.Controls.Add(lblTargetValue, 1, 0);
        tblMain.Controls.Add(lblActionValue, 1, 1);
        tblMain.Controls.Add(cmbDonViXuLy, 1, 2);
        tblMain.Controls.Add(cmbDonViNhan, 1, 3);
        tblMain.Controls.Add(txtYKien, 1, 4);
        tblMain.Controls.Add(pnlButtons, 0, 5);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnConfirm;
        CancelButton = btnCancel;
        ClientSize = new Size(500, 276);
        Controls.Add(tblMain);
        Name = "XuLyHoSoDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
