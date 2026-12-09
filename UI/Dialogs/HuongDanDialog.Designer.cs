#nullable enable
using System.ComponentModel;
using System.Drawing;

namespace QuanLyCongTac.UI.Dialogs;

partial class HuongDanDialog
{
    private IContainer? components;
    private TabControl tabs = null!;
    private TabPage tabWorkflow = null!;
    private TabPage tabRules = null!;
    private TextBox txtWorkflow = null!;
    private TextBox txtRules = null!;
    private FlowLayoutPanel pnlBottom = null!;
    private Button btnClose = null!;

    protected override void Dispose(bool disposing)
    {
        if (disposing && components != null) components.Dispose();
        base.Dispose(disposing);
    }

    private void InitializeComponent()
    {
        components = new Container();
        tabs = new TabControl();
        tabWorkflow = new TabPage();
        tabRules = new TabPage();
        txtWorkflow = new TextBox();
        txtRules = new TextBox();
        pnlBottom = new FlowLayoutPanel();
        btnClose = new Button();

        tabs.SuspendLayout();
        tabWorkflow.SuspendLayout();
        tabRules.SuspendLayout();
        pnlBottom.SuspendLayout();
        SuspendLayout();

        tabs.Dock = DockStyle.Fill;
        tabs.Padding = new Point(10, 4);

        tabWorkflow.Text = "Quy trình sử dụng";
        tabWorkflow.Padding = new Padding(8);
        txtWorkflow.Dock = DockStyle.Fill;
        txtWorkflow.Multiline = true;
        txtWorkflow.ReadOnly = true;
        txtWorkflow.BackColor = Color.White;
        txtWorkflow.ScrollBars = ScrollBars.Vertical;
        tabWorkflow.Controls.Add(txtWorkflow);

        tabRules.Text = "Ràng buộc nghiệp vụ";
        tabRules.Padding = new Padding(8);
        txtRules.Dock = DockStyle.Fill;
        txtRules.Multiline = true;
        txtRules.ReadOnly = true;
        txtRules.BackColor = Color.White;
        txtRules.ScrollBars = ScrollBars.Vertical;
        tabRules.Controls.Add(txtRules);

        tabs.TabPages.Add(tabWorkflow);
        tabs.TabPages.Add(tabRules);

        pnlBottom.Dock = DockStyle.Bottom;
        pnlBottom.Height = 40;
        pnlBottom.Padding = new Padding(10, 6, 10, 6);
        pnlBottom.FlowDirection = FlowDirection.RightToLeft;
        btnClose.Size = new Size(88, 26);
        btnClose.Text = "Đóng";
        btnClose.DialogResult = DialogResult.OK;
        pnlBottom.Controls.Add(btnClose);

        AcceptButton = btnClose;
        ClientSize = new Size(600, 380);
        Controls.Add(tabs);
        Controls.Add(pnlBottom);
        Name = "HuongDanDialog";
        tabs.ResumeLayout(false);
        tabWorkflow.ResumeLayout(false);
        tabWorkflow.PerformLayout();
        tabRules.ResumeLayout(false);
        tabRules.PerformLayout();
        pnlBottom.ResumeLayout(false);
        ResumeLayout(false);
    }
}
