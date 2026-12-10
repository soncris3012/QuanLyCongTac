#nullable enable
using System.ComponentModel;
using System.Drawing;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Pages;

partial class DanhMucPage
{
    private IContainer? components;
    private Panel pnlHeader = null!;
    private Label lblTitle = null!;
    private FlowLayoutPanel pnlActions = null!;
    private Button btnAdd = null!;
    private TabControl tabs = null!;
    private BufferedDataGridView gridCapBac = null!;
    private BufferedDataGridView gridChucVu = null!;
    private BufferedDataGridView gridMuc = null!;
    private BufferedDataGridView gridChucNang = null!;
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
        tabs = new TabControl();
        gridCapBac = new BufferedDataGridView();
        gridChucVu = new BufferedDataGridView();
        gridMuc = new BufferedDataGridView();
        gridChucNang = new BufferedDataGridView();
        pagination = new PaginationBar();

        pnlHeader.SuspendLayout();
        pnlActions.SuspendLayout();
        tabs.SuspendLayout();
        ((ISupportInitialize)gridCapBac).BeginInit();
        ((ISupportInitialize)gridChucVu).BeginInit();
        ((ISupportInitialize)gridMuc).BeginInit();
        ((ISupportInitialize)gridChucNang).BeginInit();
        SuspendLayout();

        pnlHeader.Dock = DockStyle.Top;
        pnlHeader.Height = 38;

        lblTitle.Dock = DockStyle.Fill;
        lblTitle.Font = AppTheme.FontPageTitle;
        lblTitle.ForeColor = AppTheme.HeaderRed;
        lblTitle.Text = "DANH MỤC HỆ THỐNG";
        lblTitle.TextAlign = ContentAlignment.MiddleCenter;

        pnlActions.Dock = DockStyle.Right;
        pnlActions.AutoSize = true;
        pnlActions.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        pnlActions.WrapContents = false;
        pnlActions.FlowDirection = FlowDirection.LeftToRight;
        pnlActions.Padding = new Padding(0, 4, 0, 4);
        btnAdd.Text = "Thêm danh mục"; btnAdd.Click += OnAddClick;
        pnlActions.Controls.Add(btnAdd);
        pnlHeader.Controls.Add(lblTitle);
        pnlHeader.Controls.Add(pnlActions);

        tabs.Dock = DockStyle.Fill;
        tabs.SelectedIndexChanged += (_, _) => UpdateTabAndPagination();
        void AddTab(string text, BufferedDataGridView g)
        {
            var tp = new TabPage(text) { BackColor = Color.White, Padding = new Padding(4) };
            var frame = new BufferedPanel { Dock = DockStyle.Fill, BackColor = AppTheme.GridBorder, Padding = new Padding(1) };
            g.Dock = DockStyle.Fill;
            frame.Controls.Add(g);
            tp.Controls.Add(frame);
            tabs.TabPages.Add(tp);
        }
        AddTab("Cấp bậc quân hàm", gridCapBac);
        AddTab("Chức vụ", gridChucVu);
        AddTab("Mức đánh giá", gridMuc);
        AddTab("Chức năng hệ thống", gridChucNang);

        pagination.Dock = DockStyle.Bottom;
        pagination.PageChanged += RefreshActiveTab;

        BackColor = Color.White;
        Padding = new Padding(12, 8, 12, 6);
        Controls.Add(tabs);
        Controls.Add(pagination);
        Controls.Add(pnlHeader);
        Name = "DanhMucPage";

        pnlHeader.ResumeLayout(false);
        pnlHeader.PerformLayout();
        pnlActions.ResumeLayout(false);
        pnlActions.PerformLayout();
        tabs.ResumeLayout(false);
        ((ISupportInitialize)gridCapBac).EndInit();
        ((ISupportInitialize)gridChucVu).EndInit();
        ((ISupportInitialize)gridMuc).EndInit();
        ((ISupportInitialize)gridChucNang).EndInit();
        ResumeLayout(false);
    }
}
