#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class MauCongViecDialog
{
    private IContainer? components;
    private TableLayoutPanel tblMain = null!;
    private TextBox txtTen = null!;
    private FlowLayoutPanel pnlCheDo = null!;
    private RadioButton rdoXacNhan = null!;
    private RadioButton rdoChatLuong = null!;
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
        txtTen = new TextBox();
        pnlCheDo = new FlowLayoutPanel();
        rdoXacNhan = new RadioButton();
        rdoChatLuong = new RadioButton();
        txtNoiDung = new TextBox();
        pnlButtons = new FlowLayoutPanel();
        btnSave = new Button();
        btnCancel = new Button();

        tblMain.SuspendLayout();
        pnlCheDo.SuspendLayout();
        pnlButtons.SuspendLayout();
        SuspendLayout();

        tblMain.Dock = DockStyle.Fill;
        tblMain.Padding = new Padding(14);
        tblMain.ColumnCount = 2;
        tblMain.RowCount = 4;
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 125F));
        tblMain.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 32F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 96F));
        tblMain.RowStyles.Add(new RowStyle(SizeType.Absolute, 40F));

        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Tên mẫu công việc:", TextAlign = ContentAlignment.MiddleLeft }, 0, 0);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Chế độ đánh giá:", TextAlign = ContentAlignment.MiddleLeft }, 0, 1);
        tblMain.Controls.Add(new Label { Dock = DockStyle.Fill, Text = "Nội dung mẫu:", TextAlign = ContentAlignment.TopLeft, Padding = new Padding(0, 6, 0, 0) }, 0, 2);

        txtTen.Dock = DockStyle.Fill; txtTen.Margin = new Padding(4, 4, 0, 4);
        pnlCheDo.Dock = DockStyle.Fill;
        pnlCheDo.FlowDirection = FlowDirection.LeftToRight;
        pnlCheDo.Padding = new Padding(4, 4, 0, 0);
        rdoXacNhan.AutoSize = true; rdoXacNhan.Text = "Xác nhận (Đạt / Không đạt)"; rdoXacNhan.Checked = true;
        rdoChatLuong.AutoSize = true; rdoChatLuong.Text = "Chất lượng (Xuất sắc / Giỏi / Khá / Đạt yêu cầu)"; rdoChatLuong.Margin = new Padding(12, 0, 0, 0);
        pnlCheDo.Controls.Add(rdoXacNhan);
        pnlCheDo.Controls.Add(rdoChatLuong);

        txtNoiDung.Dock = DockStyle.Fill; txtNoiDung.Margin = new Padding(4, 4, 0, 4); txtNoiDung.Multiline = true; txtNoiDung.ScrollBars = ScrollBars.Vertical;

        pnlButtons.Dock = DockStyle.Fill;
        pnlButtons.FlowDirection = FlowDirection.RightToLeft;
        pnlButtons.Padding = new Padding(0, 6, 0, 0);
        btnCancel.Size = new Size(80, 26); btnCancel.Text = "Đóng"; btnCancel.DialogResult = DialogResult.Cancel;
        btnSave.Size = new Size(92, 26); btnSave.Text = "Lưu"; btnSave.Click += OnSaveClick;
        pnlButtons.Controls.Add(btnCancel);
        pnlButtons.Controls.Add(btnSave);

        tblMain.Controls.Add(txtTen, 1, 0);
        tblMain.Controls.Add(pnlCheDo, 1, 1);
        tblMain.Controls.Add(txtNoiDung, 1, 2);
        tblMain.Controls.Add(pnlButtons, 0, 3);
        tblMain.SetColumnSpan(pnlButtons, 2);

        AcceptButton = btnSave;
        CancelButton = btnCancel;
        ClientSize = new Size(560, 228);
        Controls.Add(tblMain);
        Name = "MauCongViecDialog";
        tblMain.ResumeLayout(false);
        tblMain.PerformLayout();
        pnlCheDo.ResumeLayout(false);
        pnlCheDo.PerformLayout();
        pnlButtons.ResumeLayout(false);
        ResumeLayout(false);
    }
}
