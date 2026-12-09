#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Controls;

partial class PaginationBar
{
    private IContainer? components;
    private Label lblSummary = null!;
    private FlowLayoutPanel pnlPageButtons = null!;
    private Label lblPageSize = null!;
    private ComboBox cmbPageSize = null!;

    protected override void Dispose(bool disposing)
    {
        if (disposing && components != null)
            components.Dispose();
        base.Dispose(disposing);
    }

    private void InitializeComponent()
    {
        components = new Container();
        lblSummary = new Label();
        pnlPageButtons = new FlowLayoutPanel();
        lblPageSize = new Label();
        cmbPageSize = new ComboBox();
        SuspendLayout();

        lblSummary.AutoSize = true;
        lblSummary.Dock = DockStyle.Left;
        lblSummary.Font = new Font("Segoe UI", 8.5F, FontStyle.Regular);
        lblSummary.ForeColor = Color.FromArgb(55, 65, 81);
        lblSummary.Padding = new Padding(2, 0, 8, 0);
        lblSummary.Text = "Trang 1 trên 1 (0 bản ghi)";
        lblSummary.TextAlign = ContentAlignment.MiddleLeft;

        pnlPageButtons.AutoSize = false;
        pnlPageButtons.Dock = DockStyle.Fill;
        pnlPageButtons.FlowDirection = FlowDirection.LeftToRight;
        pnlPageButtons.Padding = new Padding(8, 2, 8, 2);
        pnlPageButtons.WrapContents = false;

        lblPageSize.AutoSize = true;
        lblPageSize.Dock = DockStyle.Right;
        lblPageSize.Font = new Font("Segoe UI", 8.5F, FontStyle.Regular);
        lblPageSize.ForeColor = Color.FromArgb(55, 65, 81);
        lblPageSize.Padding = new Padding(8, 0, 6, 0);
        lblPageSize.Text = "Số bản ghi trên một trang:";
        lblPageSize.TextAlign = ContentAlignment.MiddleRight;

        cmbPageSize.Dock = DockStyle.Right;
        cmbPageSize.DropDownStyle = ComboBoxStyle.DropDownList;
        cmbPageSize.Font = new Font("Segoe UI", 8.5F, FontStyle.Regular);
        cmbPageSize.FormattingEnabled = true;
        cmbPageSize.Items.AddRange(["20", "50", "100", "500"]);
        cmbPageSize.Margin = new Padding(0, 3, 0, 3);
        cmbPageSize.Name = "cmbPageSize";
        cmbPageSize.Size = new Size(58, 22);
        cmbPageSize.SelectedIndexChanged += OnPageSizeChanged;

        BackColor = Color.White;
        Controls.Add(pnlPageButtons);
        Controls.Add(lblPageSize);
        Controls.Add(cmbPageSize);
        Controls.Add(lblSummary);
        Height = 28;
        Margin = new Padding(0);
        Padding = new Padding(0, 2, 0, 0);
        Name = "PaginationBar";
        ResumeLayout(false);
        PerformLayout();
    }
}
