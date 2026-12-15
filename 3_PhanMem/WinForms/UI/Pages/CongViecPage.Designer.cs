#nullable enable
using System.ComponentModel;
using System.Drawing;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Pages;

partial class CongViecPage
{
    private IContainer? components;
    private Panel pnlHeader = null!;
    private Label lblTitle = null!;
    private FlowLayoutPanel pnlActions = null!;
    private Button btnAdd = null!;
    private Button btnEdit = null!;
    private Button btnDelete = null!;
    private Button btnAssign = null!;
    private Button btnSubmit = null!;
    private Button btnExport = null!;
    private FlowLayoutPanel pnlFilter = null!;
    private ComboBox cmbKeHoach = null!;
    private RadioButton rdoAll = null!;
    private RadioButton rdoKeHoach = null!;
    private RadioButton rdoThuongXuyen = null!;
    private RadioButton rdoDotXuat = null!;
    private Button btnSearch = null!;
    private SplitContainer splitVertical = null!;
    private BufferedPanel pnlGridFrame = null!;
    private BufferedDataGridView grid = null!;
    private TabControl detailTabs = null!;
    private BufferedDataGridView gridAssign = null!;
    private BufferedDataGridView gridSmall = null!;
    private BufferedDataGridView gridReport = null!;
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
        btnAdd = new Button();
        btnEdit = new Button();
        btnDelete = new Button();
        btnAssign = new Button();
        btnSubmit = new Button();
        btnExport = new Button();
        pnlFilter = new FlowLayoutPanel();
        cmbKeHoach = new ComboBox();
        rdoAll = new RadioButton();
        rdoKeHoach = new RadioButton();
        rdoThuongXuyen = new RadioButton();
        rdoDotXuat = new RadioButton();
        btnSearch = new Button();
        splitVertical = new SplitContainer();
        pnlGridFrame = new BufferedPanel();
        grid = new BufferedDataGridView();
        detailTabs = new TabControl();
        gridAssign = new BufferedDataGridView();
        gridSmall = new BufferedDataGridView();
        gridReport = new BufferedDataGridView();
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
        detailTabs.SuspendLayout();
        ((ISupportInitialize)gridAssign).BeginInit();
        ((ISupportInitialize)gridSmall).BeginInit();
        ((ISupportInitialize)gridReport).BeginInit();
        ((ISupportInitialize)gridHistory).BeginInit();
        SuspendLayout();

        pnlHeader.Dock = DockStyle.Top;
        pnlHeader.Height = 38;

        lblTitle.Dock = DockStyle.Fill;
        lblTitle.Font = AppTheme.FontPageTitle;
        lblTitle.ForeColor = AppTheme.HeaderRed;
        lblTitle.Text = "CÔNG VIỆC";
        lblTitle.TextAlign = ContentAlignment.MiddleCenter;

        pnlActions.Dock = DockStyle.Right;
        pnlActions.AutoSize = true;
        pnlActions.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        pnlActions.WrapContents = false;
        pnlActions.FlowDirection = FlowDirection.LeftToRight;
        pnlActions.Padding = new Padding(0, 4, 0, 4);
        btnAdd.Text = "Thêm công việc"; btnAdd.Click += OnAddClick;
        btnEdit.Text = "Sửa"; btnEdit.Click += OnEditClick;
        btnDelete.Text = "Xóa"; btnDelete.Click += OnDeleteClick;
        btnAssign.Text = "Phân công"; btnAssign.Click += OnAssignClick;
        btnSubmit.Text = "Trình hồ sơ"; btnSubmit.Click += OnSubmitClick;
        btnExport.Text = "Xuất CSV"; btnExport.Click += OnExportClick;
        pnlActions.Controls.AddRange([btnAdd, btnEdit, btnDelete, btnAssign, btnSubmit, btnExport]);
        pnlHeader.Controls.Add(lblTitle);
        pnlHeader.Controls.Add(pnlActions);

        pnlFilter.Dock = DockStyle.Top;
        pnlFilter.Height = 36;
        pnlFilter.FlowDirection = FlowDirection.LeftToRight;
        pnlFilter.WrapContents = false;
        pnlFilter.Padding = new Padding(0, 4, 0, 4);

        var lblKh = new Label { AutoSize = true, Text = "Kế hoạch:", Margin = new Padding(0, 5, 4, 0) };
        cmbKeHoach.Width = 240; cmbKeHoach.DropDownStyle = ComboBoxStyle.DropDownList; cmbKeHoach.Margin = new Padding(0, 2, 12, 0);
        var lblLoai = new Label { AutoSize = true, Text = "Loại công việc:", Margin = new Padding(0, 5, 6, 0) };
        rdoAll.AutoSize = true; rdoAll.Text = "Tất cả"; rdoAll.Checked = true; rdoAll.Margin = new Padding(0, 4, 8, 0);
        rdoKeHoach.AutoSize = true; rdoKeHoach.Text = "Kế hoạch"; rdoKeHoach.Margin = new Padding(0, 4, 8, 0);
        rdoThuongXuyen.AutoSize = true; rdoThuongXuyen.Text = "Thường xuyên"; rdoThuongXuyen.Margin = new Padding(0, 4, 8, 0);
        rdoDotXuat.AutoSize = true; rdoDotXuat.Text = "Đột xuất"; rdoDotXuat.Margin = new Padding(0, 4, 10, 0);
        btnSearch.Text = "Tìm kiếm"; btnSearch.Margin = new Padding(0); btnSearch.Click += OnFilterChanged;

        pnlFilter.Controls.AddRange([lblKh, cmbKeHoach, lblLoai, rdoAll, rdoKeHoach, rdoThuongXuyen, rdoDotXuat, btnSearch]);

        splitVertical.Dock = DockStyle.Fill;
        splitVertical.Orientation = Orientation.Horizontal;
        splitVertical.SplitterWidth = 4;
        splitVertical.SplitterDistance = 280;

        pnlGridFrame.Dock = DockStyle.Fill;
        pnlGridFrame.BackColor = AppTheme.GridBorder;
        pnlGridFrame.Padding = new Padding(1);
        grid.Dock = DockStyle.Fill;
        grid.SelectionChanged += (_, _) => OnRowSelected();
        grid.CellDoubleClick += (_, e) => { if (e.RowIndex >= 0 && btnEdit.Enabled) OnEditClick(null, EventArgs.Empty); };
        pnlGridFrame.Controls.Add(grid);
        splitVertical.Panel1.Controls.Add(pnlGridFrame);

        detailTabs.Dock = DockStyle.Fill;
        detailTabs.Padding = new Point(8, 3);
        void AddSubTab(string title, BufferedDataGridView subGrid)
        {
            var tp = new TabPage(title) { BackColor = Color.White, Padding = new Padding(2) };
            var frame = new BufferedPanel { Dock = DockStyle.Fill, BackColor = AppTheme.GridBorder, Padding = new Padding(1) };
            subGrid.Dock = DockStyle.Fill;
            frame.Controls.Add(subGrid);
            tp.Controls.Add(frame);
            detailTabs.TabPages.Add(tp);
        }
        AddSubTab("Phân công đơn vị", gridAssign);
        AddSubTab("Việc nhỏ", gridSmall);
        AddSubTab("Báo cáo tập thể", gridReport);
        AddSubTab("Lịch sử duyệt", gridHistory);
        splitVertical.Panel2.Controls.Add(detailTabs);

        pagination.Dock = DockStyle.Bottom;
        pagination.PageChanged += RefreshGrid;

        BackColor = Color.White;
        Padding = new Padding(12, 8, 12, 6);
        Controls.Add(splitVertical);
        Controls.Add(pagination);
        Controls.Add(pnlFilter);
        Controls.Add(pnlHeader);
        Name = "CongViecPage";

        pnlHeader.ResumeLayout(false);
        pnlHeader.PerformLayout();
        pnlActions.ResumeLayout(false);
        pnlActions.PerformLayout();
        pnlFilter.ResumeLayout(false);
        pnlFilter.PerformLayout();
        pnlGridFrame.ResumeLayout(false);
        ((ISupportInitialize)grid).EndInit();
        detailTabs.ResumeLayout(false);
        ((ISupportInitialize)gridAssign).EndInit();
        ((ISupportInitialize)gridSmall).EndInit();
        ((ISupportInitialize)gridReport).EndInit();
        ((ISupportInitialize)gridHistory).EndInit();
        splitVertical.Panel1.ResumeLayout(false);
        splitVertical.Panel2.ResumeLayout(false);
        ((ISupportInitialize)splitVertical).EndInit();
        splitVertical.ResumeLayout(false);
        ResumeLayout(false);
    }
}
