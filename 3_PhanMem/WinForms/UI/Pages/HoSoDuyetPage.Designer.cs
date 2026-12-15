#nullable enable
using System.ComponentModel;
using System.Drawing;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Pages;

partial class HoSoDuyetPage
{
    private IContainer? components;
    private Panel pnlHeader = null!;
    private Label lblTitle = null!;
    private FlowLayoutPanel pnlActions = null!;
    private Button btnReceive = null!;
    private Button btnForward = null!;
    private Button btnApprove = null!;
    private Button btnReject = null!;
    private FlowLayoutPanel pnlFilter = null!;
    private ComboBox cmbTrangThai = null!;
    private Button btnSearch = null!;
    private SplitContainer splitVertical = null!;
    private BufferedPanel pnlGridFrame = null!;
    private BufferedDataGridView grid = null!;
    private TabControl bottomTabs = null!;
    private BufferedDataGridView gridHistory = null!;
    private PaginationBar pagination = null!;

    protected override void Dispose(bool disposing)
    {
        if (disposing && components != null) components.Dispose();
        base.Dispose(disposing);
    }

    private void InitializeComponent()
    {
        components = new Container();
        pnlHeader = new Panel();
        lblTitle = new Label();
        pnlActions = new FlowLayoutPanel();
        btnReceive = new Button();
        btnForward = new Button();
        btnApprove = new Button();
        btnReject = new Button();
        pnlFilter = new FlowLayoutPanel();
        cmbTrangThai = new ComboBox();
        btnSearch = new Button();
        splitVertical = new SplitContainer();
        pnlGridFrame = new BufferedPanel();
        grid = new BufferedDataGridView();
        bottomTabs = new TabControl();
        gridHistory = new BufferedDataGridView();
        pagination = new PaginationBar();

        pnlHeader.SuspendLayout();
        pnlActions.SuspendLayout();
        pnlFilter.SuspendLayout();
        ((ISupportInitialize)splitVertical).BeginInit();
        splitVertical.Panel1.SuspendLayout();
        splitVertical.Panel2.SuspendLayout();
        splitVertical.SuspendLayout();
        pnlGridFrame.SuspendLayout();
        ((ISupportInitialize)grid).BeginInit();
        bottomTabs.SuspendLayout();
        ((ISupportInitialize)gridHistory).BeginInit();
        SuspendLayout();

        pnlHeader.Dock = DockStyle.Top;
        pnlHeader.Height = 38;

        lblTitle.Dock = DockStyle.Fill;
        lblTitle.Font = AppTheme.FontPageTitle;
        lblTitle.ForeColor = AppTheme.HeaderRed;
        lblTitle.Text = "HỒ SƠ ĐỀ XUẤT & PHÊ DUYỆT";
        lblTitle.TextAlign = ContentAlignment.MiddleCenter;

        pnlActions.Dock = DockStyle.Right;
        pnlActions.AutoSize = true;
        pnlActions.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        pnlActions.WrapContents = false;
        pnlActions.FlowDirection = FlowDirection.LeftToRight;
        pnlActions.Padding = new Padding(0, 4, 0, 4);
        btnReceive.Text = "Tiếp nhận"; btnReceive.Click += (_, _) => HandleAction("TIEPNHAN");
        btnForward.Text = "Chuyển cấp trên"; btnForward.Click += (_, _) => HandleAction("CHUYEN");
        btnApprove.Text = "Phê duyệt"; btnApprove.Click += (_, _) => HandleAction("DUYET");
        btnReject.Text = "Từ chối"; btnReject.Click += (_, _) => HandleAction("TUCHOI");
        pnlActions.Controls.AddRange([btnReceive, btnForward, btnApprove, btnReject]);
        pnlHeader.Controls.Add(lblTitle);
        pnlHeader.Controls.Add(pnlActions);

        pnlFilter.Dock = DockStyle.Top;
        pnlFilter.Height = 36;
        pnlFilter.FlowDirection = FlowDirection.LeftToRight;
        pnlFilter.WrapContents = false;
        pnlFilter.Padding = new Padding(0, 4, 0, 4);

        var lblTt = new Label { AutoSize = true, Text = "Trạng thái:", Margin = new Padding(0, 5, 4, 0) };
        cmbTrangThai.Width = 190; cmbTrangThai.DropDownStyle = ComboBoxStyle.DropDownList; cmbTrangThai.Margin = new Padding(0, 2, 10, 0);
        btnSearch.Text = "Tìm kiếm"; btnSearch.Margin = new Padding(0); btnSearch.Click += OnFilterChanged;
        pnlFilter.Controls.AddRange([lblTt, cmbTrangThai, btnSearch]);

        splitVertical.Dock = DockStyle.Fill;
        splitVertical.Orientation = Orientation.Horizontal;
        splitVertical.SplitterWidth = 4;
        splitVertical.SplitterDistance = 260;

        pnlGridFrame.Dock = DockStyle.Fill;
        pnlGridFrame.BackColor = AppTheme.GridBorder;
        pnlGridFrame.Padding = new Padding(1);
        grid.Dock = DockStyle.Fill;
        grid.SelectionChanged += (_, _) => OnRowSelected();
        pnlGridFrame.Controls.Add(grid);
        splitVertical.Panel1.Controls.Add(pnlGridFrame);

        bottomTabs.Dock = DockStyle.Fill;
        var tp = new TabPage("Lịch sử luân chuyển & phê duyệt") { BackColor = Color.White, Padding = new Padding(2) };
        var frame2 = new BufferedPanel { Dock = DockStyle.Fill, BackColor = AppTheme.GridBorder, Padding = new Padding(1) };
        gridHistory.Dock = DockStyle.Fill;
        frame2.Controls.Add(gridHistory);
        tp.Controls.Add(frame2);
        bottomTabs.TabPages.Add(tp);
        splitVertical.Panel2.Controls.Add(bottomTabs);

        pagination.Dock = DockStyle.Bottom;
        pagination.PageChanged += RefreshGrid;

        BackColor = Color.White;
        Padding = new Padding(12, 8, 12, 6);
        Controls.Add(splitVertical);
        Controls.Add(pagination);
        Controls.Add(pnlFilter);
        Controls.Add(pnlHeader);
        Name = "HoSoDuyetPage";

        pnlHeader.ResumeLayout(false);
        pnlHeader.PerformLayout();
        pnlActions.ResumeLayout(false);
        pnlActions.PerformLayout();
        pnlFilter.ResumeLayout(false);
        pnlFilter.PerformLayout();
        pnlGridFrame.ResumeLayout(false);
        ((ISupportInitialize)grid).EndInit();
        bottomTabs.ResumeLayout(false);
        ((ISupportInitialize)gridHistory).EndInit();
        splitVertical.Panel1.ResumeLayout(false);
        splitVertical.Panel2.ResumeLayout(false);
        ((ISupportInitialize)splitVertical).EndInit();
        splitVertical.ResumeLayout(false);
        ResumeLayout(false);
    }
}
