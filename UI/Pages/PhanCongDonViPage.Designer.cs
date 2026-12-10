#nullable enable
using System.ComponentModel;
using System.Drawing;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Pages;

partial class PhanCongDonViPage
{
    private IContainer? components;
    private Panel pnlHeader = null!;
    private Label lblTitle = null!;
    private FlowLayoutPanel pnlActions = null!;
    private Button btnAssign = null!;
    private Button btnEdit = null!;
    private Button btnDelete = null!;
    private Button btnDeploy = null!;
    private FlowLayoutPanel pnlFilter = null!;
    private ComboBox cmbCongViec = null!;
    private ComboBox cmbDonVi = null!;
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
        btnAssign = new Button();
        btnEdit = new Button();
        btnDelete = new Button();
        btnDeploy = new Button();
        pnlFilter = new FlowLayoutPanel();
        cmbCongViec = new ComboBox();
        cmbDonVi = new ComboBox();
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
        lblTitle.Text = "PHÂN CÔNG ĐƠN VỊ";
        lblTitle.TextAlign = ContentAlignment.MiddleCenter;

        pnlActions.Dock = DockStyle.Right;
        pnlActions.AutoSize = true;
        pnlActions.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        pnlActions.WrapContents = false;
        pnlActions.FlowDirection = FlowDirection.LeftToRight;
        pnlActions.Padding = new Padding(0, 4, 0, 4);
        btnAssign.Text = "Giao đơn vị"; btnAssign.Click += OnAssignClick;
        btnEdit.Text = "Sửa"; btnEdit.Click += OnEditClick;
        btnDelete.Text = "Hủy giao"; btnDelete.Click += OnDeleteClick;
        btnDeploy.Text = "Triển khai KH cấp dưới"; btnDeploy.Click += OnDeployClick;
        pnlActions.Controls.AddRange([btnAssign, btnEdit, btnDelete, btnDeploy]);
        pnlHeader.Controls.Add(lblTitle);
        pnlHeader.Controls.Add(pnlActions);

        pnlFilter.Dock = DockStyle.Top;
        pnlFilter.Height = 36;
        pnlFilter.FlowDirection = FlowDirection.LeftToRight;
        pnlFilter.WrapContents = false;
        pnlFilter.Padding = new Padding(0, 4, 0, 4);

        var lblCv = new Label { AutoSize = true, Text = "Công việc:", Margin = new Padding(0, 5, 4, 0) };
        cmbCongViec.Width = 250; cmbCongViec.DropDownStyle = ComboBoxStyle.DropDownList; cmbCongViec.Margin = new Padding(0, 2, 12, 0);
        var lblDv = new Label { AutoSize = true, Text = "Đơn vị nhận:", Margin = new Padding(0, 5, 4, 0) };
        cmbDonVi.Width = 180; cmbDonVi.DropDownStyle = ComboBoxStyle.DropDownList; cmbDonVi.Margin = new Padding(0, 2, 10, 0);
        btnSearch.Text = "Tìm kiếm"; btnSearch.Margin = new Padding(0); btnSearch.Click += OnFilterChanged;
        pnlFilter.Controls.AddRange([lblCv, cmbCongViec, lblDv, cmbDonVi, btnSearch]);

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
        Name = "PhanCongDonViPage";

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
