#nullable enable
using System.ComponentModel;
using System.Drawing;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Pages;

partial class TaiKhoanPage
{
    private IContainer? components;
    private Panel pnlHeader = null!;
    private Label lblTitle = null!;
    private FlowLayoutPanel pnlActions = null!;
    private Button btnAdd = null!;
    private Button btnToggleLock = null!;
    private Button btnGrant = null!;
    private Button btnRevoke = null!;
    private FlowLayoutPanel pnlFilter = null!;
    private TextBox txtSearch = null!;
    private Button btnSearch = null!;
    private SplitContainer splitVertical = null!;
    private BufferedPanel pnlGridFrame = null!;
    private BufferedDataGridView grid = null!;
    private TabControl bottomTabs = null!;
    private BufferedDataGridView gridPerms = null!;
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
        btnAdd = new Button();
        btnToggleLock = new Button();
        btnGrant = new Button();
        btnRevoke = new Button();
        pnlFilter = new FlowLayoutPanel();
        txtSearch = new TextBox();
        btnSearch = new Button();
        splitVertical = new SplitContainer();
        pnlGridFrame = new BufferedPanel();
        grid = new BufferedDataGridView();
        bottomTabs = new TabControl();
        gridPerms = new BufferedDataGridView();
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
        ((ISupportInitialize)gridPerms).BeginInit();
        SuspendLayout();

        pnlHeader.Dock = DockStyle.Top;
        pnlHeader.Height = 38;

        lblTitle.Dock = DockStyle.Fill;
        lblTitle.Font = AppTheme.FontPageTitle;
        lblTitle.ForeColor = AppTheme.HeaderRed;
        lblTitle.Text = "TÀI KHOẢN & PHÂN QUYỀN";
        lblTitle.TextAlign = ContentAlignment.MiddleCenter;

        pnlActions.Dock = DockStyle.Right;
        pnlActions.AutoSize = true;
        pnlActions.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        pnlActions.WrapContents = false;
        pnlActions.FlowDirection = FlowDirection.LeftToRight;
        pnlActions.Padding = new Padding(0, 4, 0, 4);
        btnAdd.Text = "Thêm tài khoản"; btnAdd.Click += OnAddClick;
        btnToggleLock.Text = "Khóa / Mở khóa"; btnToggleLock.Click += OnToggleLockClick;
        btnGrant.Text = "Cấp quyền"; btnGrant.Click += OnGrantClick;
        btnRevoke.Text = "Thu hồi quyền"; btnRevoke.Click += OnRevokeClick;
        pnlActions.Controls.AddRange([btnAdd, btnToggleLock, btnGrant, btnRevoke]);
        pnlHeader.Controls.Add(lblTitle);
        pnlHeader.Controls.Add(pnlActions);

        pnlFilter.Dock = DockStyle.Top;
        pnlFilter.Height = 36;
        pnlFilter.FlowDirection = FlowDirection.LeftToRight;
        pnlFilter.WrapContents = false;
        pnlFilter.Padding = new Padding(0, 4, 0, 4);

        var lblSearch = new Label { AutoSize = true, Text = "Tài khoản / Quân nhân:", Margin = new Padding(0, 5, 4, 0) };
        txtSearch.Width = 230; txtSearch.Margin = new Padding(0, 2, 10, 0);
        btnSearch.Text = "Tìm kiếm"; btnSearch.Margin = new Padding(0); btnSearch.Click += OnFilterChanged;
        pnlFilter.Controls.AddRange([lblSearch, txtSearch, btnSearch]);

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
        var tp = new TabPage("Phân quyền chức năng theo phạm vi đơn vị") { BackColor = Color.White, Padding = new Padding(2) };
        var frame2 = new BufferedPanel { Dock = DockStyle.Fill, BackColor = AppTheme.GridBorder, Padding = new Padding(1) };
        gridPerms.Dock = DockStyle.Fill;
        gridPerms.SelectionChanged += (_, _) => UpdateActionStates();
        frame2.Controls.Add(gridPerms);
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
        Name = "TaiKhoanPage";

        pnlHeader.ResumeLayout(false);
        pnlHeader.PerformLayout();
        pnlActions.ResumeLayout(false);
        pnlActions.PerformLayout();
        pnlFilter.ResumeLayout(false);
        pnlFilter.PerformLayout();
        pnlGridFrame.ResumeLayout(false);
        ((ISupportInitialize)grid).EndInit();
        bottomTabs.ResumeLayout(false);
        ((ISupportInitialize)gridPerms).EndInit();
        splitVertical.Panel1.ResumeLayout(false);
        splitVertical.Panel2.ResumeLayout(false);
        ((ISupportInitialize)splitVertical).EndInit();
        splitVertical.ResumeLayout(false);
        ResumeLayout(false);
    }
}
