#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class PhanCongDonViDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private Label lblCongViecValue = null!;
    private ComboBox cmbDonVi = null!;
    private ComboBox cmbVaiTro = null!;
    private ComboBox cmbNguoiPhuTrach = null!;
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
        cmbVaiTro = new ComboBox();
        cmbNguoiPhuTrach = new ComboBox();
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
        tblMain.RowCount = 6;
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 130F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        for (int i = 0; i < 4; i++) tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 84F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        string[] labels = ["Công việc:", "Đơn vị thực hiện:", "Vai trò:", "Người phụ trách:", "Nội dung phân việc:"];
        for (int i = 0; i < labels.Length; i++)
            tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = labels[i], TextAlign = i == 4 ? ContentAlignment.TopLeft : ContentAlignment.MiddleLeft, Padding = new Padding(0, i == 4 ? 6 : 0, 0, 0) }, 0, i);

        lblCongViecValue.Dock = DockStyle.Fill; lblCongViecValue.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Bold); lblCongViecValue.TextAlign = ContentAlignment.MiddleLeft;
        cmbDonVi.Dock = DockStyle.Fill; cmbDonVi.Margin = new Padding(4, 4, 0, 4); cmbDonVi.DropDownStyle = ComboBoxStyle.DropDownList; cmbDonVi.SelectedIndexChanged += OnDonViChanged;
        cmbVaiTro.Dock = DockStyle.Fill; cmbVaiTro.Margin = new Padding(4, 4, 0, 4); cmbVaiTro.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbNguoiPhuTrach.Dock = DockStyle.Fill; cmbNguoiPhuTrach.Margin = new Padding(4, 4, 0, 4); cmbNguoiPhuTrach.DropDownStyle = ComboBoxStyle.DropDownList;
        txtNoiDung.Dock = DockStyle.Fill; txtNoiDung.Margin = new Padding(4, 4, 0, 4); txtNoiDung.Multiline = true; txtNoiDung.ScrollBars = ScrollBars.Vertical;

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(105, 26); btnSave.Text = "Lưu phân công"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(lblCongViecValue, 1, 0);
        tblMain.Controls.Add(cmbDonVi, 1, 1);
        tblMain.Controls.Add(cmbVaiTro, 1, 2);
        tblMain.Controls.Add(cmbNguoiPhuTrach, 1, 3);
        tblMain.Controls.Add(txtNoiDung, 1, 4);
        tblMain.Controls.Add(pnlButtons, 0, 5);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(510, 282);
        Controls.Add(tblMain);
        Name = "PhanCongDonViDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
