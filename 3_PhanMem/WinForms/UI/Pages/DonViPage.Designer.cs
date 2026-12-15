#nullable enable
using System.ComponentModel;
using System.Drawing;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Pages;

partial class DonViPage
{
    private IContainer? components;
    private Panel pnlHeader = null!;
    private Label lblTitle = null!;
    private FlowLayoutPanel pnlActions = null!;
    private Button btnAdd = null!;
    private Button btnEdit = null!;
    private Button btnToggle = null!;
    private FlowLayoutPanel pnlFilter = null!;
    private TextBox txtSearch = null!;
    private ComboBox cmbCap = null!;
    private Button btnSearch = null!;
    private BufferedPanel pnlGridFrame = null!;
    private BufferedDataGridView grid = null!;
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
        btnEdit = new Button();
        btnToggle = new Button();
        pnlFilter = new FlowLayoutPanel();
        txtSearch = new TextBox();
        cmbCap = new ComboBox();
        btnSearch = new Button();
        pnlGridFrame = new BufferedPanel();
        grid = new BufferedDataGridView();
        pagination = new PaginationBar();

        pnlHeader.SuspendLayout();
        pnlActions.SuspendLayout();
        pnlFilter.SuspendLayout();
        pnlGridFrame.SuspendLayout();
        ((ISupportInitialize)grid).BeginInit();
        SuspendLayout();

        pnlHeader.Dock = DockStyle.Top;
        pnlHeader.Height = 38;

        lblTitle.Dock = DockStyle.Fill;
        lblTitle.Font = AppTheme.FontPageTitle;
        lblTitle.ForeColor = AppTheme.HeaderRed;
        lblTitle.Text = "CƠ CẤU TỔ CHỨC ĐƠN VỊ";
        lblTitle.TextAlign = ContentAlignment.MiddleCenter;

        pnlActions.Dock = DockStyle.Right;
        pnlActions.AutoSize = true;
        pnlActions.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        pnlActions.WrapContents = false;
        pnlActions.FlowDirection = FlowDirection.LeftToRight;
        pnlActions.Padding = new Padding(0, 4, 0, 4);
        btnAdd.Text = "Thêm đơn vị"; btnAdd.Click += OnAddClick;
        btnEdit.Text = "Sửa"; btnEdit.Click += OnEditClick;
        btnToggle.Text = "Kích hoạt / Ngừng"; btnToggle.Click += OnToggleClick;
        pnlActions.Controls.AddRange([btnAdd, btnEdit, btnToggle]);
        pnlHeader.Controls.Add(lblTitle);
        pnlHeader.Controls.Add(pnlActions);

        pnlFilter.Dock = DockStyle.Top;
        pnlFilter.Height = 36;
        pnlFilter.FlowDirection = FlowDirection.LeftToRight;
        pnlFilter.WrapContents = false;
        pnlFilter.Padding = new Padding(0, 4, 0, 4);

        var lblSearch = new Label { AutoSize = true, Text = "Ký hiệu / Tên:", Margin = new Padding(0, 5, 4, 0) };
        txtSearch.Width = 200; txtSearch.Margin = new Padding(0, 2, 12, 0);
        var lblCap = new Label { AutoSize = true, Text = "Cấp đơn vị:", Margin = new Padding(0, 5, 4, 0) };
        cmbCap.Width = 170; cmbCap.DropDownStyle = ComboBoxStyle.DropDownList; cmbCap.Margin = new Padding(0, 2, 10, 0);
        btnSearch.Text = "Tìm kiếm"; btnSearch.Margin = new Padding(0); btnSearch.Click += OnFilterChanged;
        pnlFilter.Controls.AddRange([lblSearch, txtSearch, lblCap, cmbCap, btnSearch]);

        pnlGridFrame.Dock = DockStyle.Fill;
        pnlGridFrame.BackColor = AppTheme.GridBorder;
        pnlGridFrame.Padding = new Padding(1);
        grid.Dock = DockStyle.Fill;
        grid.SelectionChanged += (_, _) => UpdateActionStates();
        grid.CellDoubleClick += (_, e) => { if (e.RowIndex >= 0 && btnEdit.Enabled) OnEditClick(null, EventArgs.Empty); };
        pnlGridFrame.Controls.Add(grid);

        pagination.Dock = DockStyle.Bottom;
        pagination.PageChanged += RefreshGrid;

        BackColor = Color.White;
        Padding = new Padding(12, 8, 12, 6);
        Controls.Add(pnlGridFrame);
        Controls.Add(pagination);
        Controls.Add(pnlFilter);
        Controls.Add(pnlHeader);
        Name = "DonViPage";

        pnlHeader.ResumeLayout(false);
        pnlHeader.PerformLayout();
        pnlActions.ResumeLayout(false);
        pnlActions.PerformLayout();
        pnlFilter.ResumeLayout(false);
        pnlFilter.PerformLayout();
        pnlGridFrame.ResumeLayout(false);
        ((ISupportInitialize)grid).EndInit();
        ResumeLayout(false);
    }
}
