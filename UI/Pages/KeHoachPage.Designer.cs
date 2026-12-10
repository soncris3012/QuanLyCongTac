#nullable enable
using System.ComponentModel;
using System.Drawing;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Pages;

partial class KeHoachPage
{
    private IContainer? components;
    private Panel pnlHeader = null!;
    private Label lblTitle = null!;
    private FlowLayoutPanel pnlActions = null!;
    private Button btnAdd = null!;
    private Button btnEdit = null!;
    private Button btnDelete = null!;
    private Button btnSubmit = null!;
    private FlowLayoutPanel pnlFilter = null!;
    private TextBox txtTen = null!;
    private ComboBox cmbDonVi = null!;
    private ComboBox cmbTrangThai = null!;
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
        btnDelete = new Button();
        btnSubmit = new Button();
        pnlFilter = new FlowLayoutPanel();
        txtTen = new TextBox();
        cmbDonVi = new ComboBox();
        cmbTrangThai = new ComboBox();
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
        lblTitle.Text = "KẾ HOẠCH CÔNG TÁC";
        lblTitle.TextAlign = ContentAlignment.MiddleCenter;

        pnlActions.Dock = DockStyle.Right;
        pnlActions.AutoSize = true;
        pnlActions.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        pnlActions.WrapContents = false;
        pnlActions.FlowDirection = FlowDirection.LeftToRight;
        pnlActions.Padding = new Padding(0, 4, 0, 4);
        btnAdd.Text = "Lập kế hoạch"; btnAdd.Click += OnAddClick;
        btnEdit.Text = "Sửa"; btnEdit.Click += OnEditClick;
        btnDelete.Text = "Xóa"; btnDelete.Click += OnDeleteClick;
        btnSubmit.Text = "Trình hồ sơ"; btnSubmit.Click += OnSubmitClick;
        pnlActions.Controls.AddRange([btnAdd, btnEdit, btnDelete, btnSubmit]);
        pnlHeader.Controls.Add(lblTitle);
        pnlHeader.Controls.Add(pnlActions);

        pnlFilter.Dock = DockStyle.Top;
        pnlFilter.Height = 36;
        pnlFilter.FlowDirection = FlowDirection.LeftToRight;
        pnlFilter.WrapContents = false;
        pnlFilter.Padding = new Padding(0, 4, 0, 4);

        var lblTen = new Label { AutoSize = true, Text = "Tên kế hoạch:", Margin = new Padding(0, 5, 4, 0) };
        txtTen.Width = 200; txtTen.Margin = new Padding(0, 2, 12, 0);
        var lblDv = new Label { AutoSize = true, Text = "Đơn vị lập:", Margin = new Padding(0, 5, 4, 0) };
        cmbDonVi.Width = 170; cmbDonVi.DropDownStyle = ComboBoxStyle.DropDownList; cmbDonVi.Margin = new Padding(0, 2, 12, 0);
        var lblTt = new Label { AutoSize = true, Text = "Trạng thái:", Margin = new Padding(0, 5, 4, 0) };
        cmbTrangThai.Width = 140; cmbTrangThai.DropDownStyle = ComboBoxStyle.DropDownList; cmbTrangThai.Margin = new Padding(0, 2, 10, 0);
        btnSearch.Text = "Tìm kiếm"; btnSearch.Margin = new Padding(0, 0, 0, 0); btnSearch.Click += OnFilterChanged;

        pnlFilter.Controls.AddRange([lblTen, txtTen, lblDv, cmbDonVi, lblTt, cmbTrangThai, btnSearch]);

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
        Name = "KeHoachPage";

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
