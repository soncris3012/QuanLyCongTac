#nullable enable
using System.ComponentModel;
using System.Drawing;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Pages;

partial class BaoCaoTapThePage
{
    private IContainer? components;
    private Panel pnlHeader = null!;
    private Label lblTitle = null!;
    private FlowLayoutPanel pnlActions = null!;
    private Button btnReport = null!;
    private Button btnAttendance = null!;
    private Button btnRemark = null!;
    private FlowLayoutPanel pnlFilter = null!;
    private ComboBox cmbCongViec = null!;
    private ComboBox cmbDonVi = null!;
    private Button btnSearch = null!;
    private SplitContainer splitVertical = null!;
    private BufferedPanel pnlGridFrame = null!;
    private BufferedDataGridView grid = null!;
    private TabControl bottomTabs = null!;
    private BufferedDataGridView gridHistory = null!;
    private BufferedDataGridView gridAttendance = null!;
    private BufferedDataGridView gridRemarks = null!;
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
        btnReport = new Button();
        btnAttendance = new Button();
        btnRemark = new Button();
        pnlFilter = new FlowLayoutPanel();
        cmbCongViec = new ComboBox();
        cmbDonVi = new ComboBox();
        btnSearch = new Button();
        splitVertical = new SplitContainer();
        pnlGridFrame = new BufferedPanel();
        grid = new BufferedDataGridView();
        bottomTabs = new TabControl();
        gridHistory = new BufferedDataGridView();
        gridAttendance = new BufferedDataGridView();
        gridRemarks = new BufferedDataGridView();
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
        ((ISupportInitialize)gridAttendance).BeginInit();
        ((ISupportInitialize)gridRemarks).BeginInit();
        SuspendLayout();

        pnlHeader.Dock = DockStyle.Top;
        pnlHeader.Height = 38;

        lblTitle.Dock = DockStyle.Fill;
        lblTitle.Font = AppTheme.FontPageTitle;
        lblTitle.ForeColor = AppTheme.HeaderRed;
        lblTitle.Text = "BÁO CÁO TẬP THỂ";
        lblTitle.TextAlign = ContentAlignment.MiddleCenter;

        pnlActions.Dock = DockStyle.Right;
        pnlActions.AutoSize = true;
        pnlActions.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        pnlActions.WrapContents = false;
        pnlActions.FlowDirection = FlowDirection.LeftToRight;
        pnlActions.Padding = new Padding(0, 4, 0, 4);
        btnReport.Text = "Nộp báo cáo lần mới"; btnReport.Click += OnReportClick;
        btnAttendance.Text = "Ghi nhận tham gia"; btnAttendance.Click += OnAttendanceClick;
        btnRemark.Text = "Thêm nhận xét cá nhân"; btnRemark.Click += OnRemarkClick;
        pnlActions.Controls.AddRange([btnReport, btnAttendance, btnRemark]);
        pnlHeader.Controls.Add(lblTitle);
        pnlHeader.Controls.Add(pnlActions);

        pnlFilter.Dock = DockStyle.Top;
        pnlFilter.Height = 36;
        pnlFilter.FlowDirection = FlowDirection.LeftToRight;
        pnlFilter.WrapContents = false;
        pnlFilter.Padding = new Padding(0, 4, 0, 4);

        var lblCv = new Label { AutoSize = true, Text = "Công việc:", Margin = new Padding(0, 5, 4, 0) };
        cmbCongViec.Width = 250; cmbCongViec.DropDownStyle = ComboBoxStyle.DropDownList; cmbCongViec.Margin = new Padding(0, 2, 12, 0);
        var lblDv = new Label { AutoSize = true, Text = "Đơn vị:", Margin = new Padding(0, 5, 4, 0) };
        cmbDonVi.Width = 180; cmbDonVi.DropDownStyle = ComboBoxStyle.DropDownList; cmbDonVi.Margin = new Padding(0, 2, 10, 0);
        btnSearch.Text = "Tìm kiếm"; btnSearch.Margin = new Padding(0); btnSearch.Click += OnFilterChanged;
        pnlFilter.Controls.AddRange([lblCv, cmbCongViec, lblDv, cmbDonVi, btnSearch]);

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
        void AddSubTab(string title, BufferedDataGridView subGrid)
        {
            var tp = new TabPage(title) { BackColor = Color.White, Padding = new Padding(2) };
            var frame = new BufferedPanel { Dock = DockStyle.Fill, BackColor = AppTheme.GridBorder, Padding = new Padding(1) };
            subGrid.Dock = DockStyle.Fill;
            frame.Controls.Add(subGrid);
            tp.Controls.Add(frame);
            bottomTabs.TabPages.Add(tp);
        }
        AddSubTab("Lịch sử các lần báo cáo", gridHistory);
        AddSubTab("Tham gia thực tế", gridAttendance);
        AddSubTab("Nhận xét cá nhân", gridRemarks);
        splitVertical.Panel2.Controls.Add(bottomTabs);

        pagination.Dock = DockStyle.Bottom;
        pagination.PageChanged += RefreshGrid;

        BackColor = Color.White;
        Padding = new Padding(12, 8, 12, 6);
        Controls.Add(splitVertical);
        Controls.Add(pagination);
        Controls.Add(pnlFilter);
        Controls.Add(pnlHeader);
        Name = "BaoCaoTapThePage";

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
        ((ISupportInitialize)gridAttendance).EndInit();
        ((ISupportInitialize)gridRemarks).EndInit();
        splitVertical.Panel1.ResumeLayout(false);
        splitVertical.Panel2.ResumeLayout(false);
        ((ISupportInitialize)splitVertical).EndInit();
        splitVertical.ResumeLayout(false);
        ResumeLayout(false);
    }
}
