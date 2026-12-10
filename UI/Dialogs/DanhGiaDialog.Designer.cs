#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class DanhGiaDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private Label lblTargetValue = null!;
    private Label lblCheDoValue = null!;
    private ComboBox cmbDonViDanhGia = null!;
    private CheckBox chkHoanThanh = null!;
    private ComboBox cmbMucDanhGia = null!;
    private TextBox txtLyDo = null!;
    private TextBox txtNhanXet = null!;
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
        lblTargetValue = new Label();
        lblCheDoValue = new Label();
        cmbDonViDanhGia = new ComboBox();
        chkHoanThanh = new CheckBox();
        cmbMucDanhGia = new ComboBox();
        txtLyDo = new TextBox();
        txtNhanXet = new TextBox();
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
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 78F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        string[] labels = ["Báo cáo được đánh giá:", "Chế độ đánh giá:", "Đơn vị đánh giá:", "Kết quả thực hiện:", "Mức đánh giá:", "Lý do (Chưa HT):", "Nhận xét chi tiết:"];
        for (int i = 0; i < labels.Length; i++)
            tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = labels[i], TextAlign = i == 6 ? ContentAlignment.TopLeft : ContentAlignment.MiddleLeft, Padding = new Padding(0, i == 6 ? 6 : 0, 0, 0) }, 0, i);

        lblTargetValue.Dock = DockStyle.Fill; lblTargetValue.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Bold); lblTargetValue.TextAlign = ContentAlignment.MiddleLeft;
        lblCheDoValue.Dock = DockStyle.Fill; lblCheDoValue.Font = QuanLyCongTac.UI.Theme.AppTheme.CreateFont(9F, FontStyle.Bold); lblCheDoValue.ForeColor = Color.FromArgb(30, 78, 121); lblCheDoValue.TextAlign = ContentAlignment.MiddleLeft;
        cmbDonViDanhGia.Dock = DockStyle.Fill; cmbDonViDanhGia.Margin = new Padding(4, 3, 0, 3); cmbDonViDanhGia.DropDownStyle = ComboBoxStyle.DropDownList;
        chkHoanThanh.Dock = DockStyle.Fill; chkHoanThanh.Text = "Hoàn thành nhiệm vụ được giao"; chkHoanThanh.Checked = true; chkHoanThanh.Margin = new Padding(4, 3, 0, 3);
        chkHoanThanh.CheckedChanged += OnHoanThanhChanged;
        cmbMucDanhGia.Dock = DockStyle.Fill; cmbMucDanhGia.Margin = new Padding(4, 3, 0, 3); cmbMucDanhGia.DropDownStyle = ComboBoxStyle.DropDownList;
        txtLyDo.Dock = DockStyle.Fill; txtLyDo.Margin = new Padding(4, 3, 0, 3);
        txtNhanXet.Dock = DockStyle.Fill; txtNhanXet.Margin = new Padding(4, 3, 0, 3); txtNhanXet.Multiline = true; txtNhanXet.ScrollBars = ScrollBars.Vertical;

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(112, 26); btnSave.Text = "Lưu đánh giá"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(lblTargetValue, 1, 0);
        tblMain.Controls.Add(lblCheDoValue, 1, 1);
        tblMain.Controls.Add(cmbDonViDanhGia, 1, 2);
        tblMain.Controls.Add(chkHoanThanh, 1, 3);
        tblMain.Controls.Add(cmbMucDanhGia, 1, 4);
        tblMain.Controls.Add(txtLyDo, 1, 5);
        tblMain.Controls.Add(txtNhanXet, 1, 6);
        tblMain.Controls.Add(pnlButtons, 0, 7);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(520, 328);
        Controls.Add(tblMain);
        Name = "DanhGiaDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
