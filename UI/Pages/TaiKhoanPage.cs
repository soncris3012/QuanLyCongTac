using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class TaiKhoanPage : UserControl, IAppPage
{
    private Button? _btnResetPass;

    public TaiKhoanPage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã TK", 76, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Tên đăng nhập", 145),
            new GridCol("Chủ tài khoản", 210, true),
            new GridCol("Đơn vị trực thuộc", 200),
            new GridCol("Trạng thái", 115, false, DataGridViewContentAlignment.MiddleCenter));

        DataGridViewHelper.StyleReadOnlySubGrid(gridPerms,
            new GridCol("Tên chức năng", 280, true),
            new GridCol("Đơn vị phạm vi", 200),
            new GridCol("Bao gồm cấp dưới", 130, false, DataGridViewContentAlignment.MiddleCenter));

        txtSearch.KeyDown += (_, e) => { if (e.KeyCode == Keys.Enter) { e.SuppressKeyPress = true; OnFilterChanged(null, EventArgs.Empty); } };
        RefreshData();
    }

    private void ConfigureToolbarButtons()
    {
        void Setup(Button b, string icon)
        {
            b.Height = 26;
            b.AutoSize = true;
            b.AutoSizeMode = AutoSizeMode.GrowAndShrink;
            b.MinimumSize = Size.Empty;
            b.Padding = new Padding(6, 0, 8, 0);
            b.Margin = new Padding(4, 0, 0, 0);
            ActionButtonFactory.StyleToolbarButton(b, icon);
        }
        Setup(btnAdd, "add");
        Setup(btnToggleLock, "shield_key");
        if (btnToggleLock.Parent is FlowLayoutPanel flp)
        {
            _btnResetPass = new Button { Text = "Đặt lại mật khẩu" };
            Setup(_btnResetPass, "edit");
            _btnResetPass.Click += OnResetPasswordClick;
            flp.Controls.Add(_btnResetPass);
            flp.Controls.SetChildIndex(_btnResetPass, flp.Controls.GetChildIndex(btnToggleLock) + 1);
        }
        Setup(btnGrant, "check_green");
        Setup(btnRevoke, "delete");
        btnSearch.Height = 25;
        btnSearch.AutoSize = true;
        btnSearch.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        btnSearch.MinimumSize = Size.Empty;
        btnSearch.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnSearch, "search");
    }

    public void RefreshData() => RefreshGrid();

    private void OnFilterChanged(object? sender, EventArgs e)
    {
        pagination.ResetToFirstPage();
        RefreshGrid();
    }

    private void RefreshGrid()
    {
        var repo = MockRepository.Instance;
        string kw = txtSearch.Text.Trim();

        var filtered = new List<TaiKhoan>();
        foreach (var tk in repo.TaiKhoans)
        {
            if (!repo.IsTaiKhoanVisible(tk)) continue;
            string display = repo.TenNguoiDungTaiKhoan(tk.MaTaiKhoan);
            if (!string.IsNullOrEmpty(kw)
                && !tk.TenDangNhap.Contains(kw, StringComparison.OrdinalIgnoreCase)
                && !display.Contains(kw, StringComparison.OrdinalIgnoreCase))
                continue;
            filtered.Add(tk);
        }

        var pageRows = pagination.Slice(filtered);
        grid.Rows.Clear();
        foreach (var tk in pageRows)
        {
            int dvId = repo.DonViHienTaiCuaQuanNhan(tk.MaQuanNhan);
            int rIdx = DataGridViewHelper.AddRowWithTag(grid, tk.MaTaiKhoan,
                false,
                $"TK-{tk.MaTaiKhoan:D2}",
                tk.TenDangNhap,
                repo.TenNguoiDungTaiKhoan(tk.MaTaiKhoan),
                repo.TenDonViDayDu(dvId),
                tk.Khoa ? "Đã khóa" : "Hoạt động");

            grid.Rows[rIdx].Cells[5].Style.ForeColor = tk.Khoa
                ? Color.FromArgb(185, 28, 28)
                : Color.FromArgb(21, 128, 61);
        }
        OnRowSelected();
    }

    private void OnRowSelected()
    {
        int tkId = DataGridViewHelper.GetSelectedTag<int>(grid);
        var repo = MockRepository.Instance;

        gridPerms.Rows.Clear();
        if (tkId > 0)
        {
            foreach (var cq in repo.CapQuyens.Where(c => c.MaTaiKhoan == tkId))
            {
                var cn = repo.ChucNangs.FirstOrDefault(x => x.MaChucNang == cq.MaChucNang);
                var dv = repo.FindDonVi(cq.MaDonViPhamVi);
                DataGridViewHelper.AddRowWithTag(gridPerms, cq,
                    cn?.TenChucNang ?? cq.MaChucNang,
                    dv != null ? $"{dv.TenDonVi} ({dv.KyHieu})" : string.Empty,
                    cq.BaoGomCapDuoi ? "Có" : "Không");
            }
        }
        UpdateActionStates();
    }

    private void UpdateActionStates()
    {
        var repo = MockRepository.Instance;
        int tkId = DataGridViewHelper.GetSelectedTag<int>(grid);
        bool canAccounts = repo.CoQuyen(repo.CurrentTaiKhoanId, "QUAN_TRI_TAI_KHOAN", repo.CurrentDonViId);
        bool canPerms = repo.CoQuyen(repo.CurrentTaiKhoanId, "QUAN_TRI_PHAN_QUYEN", repo.CurrentDonViId);
        btnAdd.Enabled = canAccounts;
        btnToggleLock.Enabled = tkId > 0 && canAccounts;
        if (_btnResetPass != null) _btnResetPass.Enabled = tkId > 0 && canAccounts;
        btnGrant.Enabled = tkId > 0 && canPerms;
        btnRevoke.Enabled = tkId > 0 && canPerms && DataGridViewHelper.GetSelectedTag<CapQuyen>(gridPerms) != null;
    }

    private void OnResetPasswordClick(object? sender, EventArgs e)
    {
        int tkId = DataGridViewHelper.GetSelectedTag<int>(grid);
        var tk = MockRepository.Instance.FindTaiKhoan(tkId);
        if (tk == null) return;

        using var dlg = new Form
        {
            Text = $"Đặt lại mật khẩu — {tk.TenDangNhap}",
            Width = 420,
            Height = 175,
            StartPosition = FormStartPosition.CenterParent,
            FormBorderStyle = FormBorderStyle.FixedDialog,
            MaximizeBox = false,
            MinimizeBox = false,
            BackColor = Color.White,
            Font = this.Font
        };
        var lbl = new Label { Text = "Mật khẩu mới (tối thiểu 4 ký tự):", Left = 16, Top = 18, AutoSize = true };
        var txt = new TextBox { Left = 16, Top = 42, Width = 370, UseSystemPasswordChar = true };
        var btnOk = new Button { Text = "Xác nhận", Left = 200, Top = 86, Width = 90, Height = 28, DialogResult = DialogResult.OK };
        var btnCancel = new Button { Text = "Hủy bỏ", Left = 296, Top = 86, Width = 90, Height = 28, DialogResult = DialogResult.Cancel };
        ActionButtonFactory.StyleToolbarButton(btnOk, "check_green");
        ActionButtonFactory.StyleToolbarButton(btnCancel);
        dlg.Controls.AddRange([lbl, txt, btnOk, btnCancel]);
        dlg.AcceptButton = btnOk;
        dlg.CancelButton = btnCancel;

        if (dlg.ShowDialog(this) != DialogResult.OK) return;
        var res = MockRepository.Instance.DatLaiMatKhau(tkId, txt.Text);
        if (!res.Ok)
            DialogUiHelper.ShowResultError(this, res);
        else
            MessageBox.Show(this, res.Message, "Đặt lại mật khẩu", MessageBoxButtons.OK, MessageBoxIcon.Information);
    }

    private void OnAddClick(object? sender, EventArgs e)
    {
        using var dlg = new TaiKhoanDialog();
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnToggleLockClick(object? sender, EventArgs e)
    {
        int tkId = DataGridViewHelper.GetSelectedTag<int>(grid);
        if (tkId <= 0) return;
        var res = MockRepository.Instance.DaoKhoaTaiKhoan(tkId);
        if (!res.Ok) DialogUiHelper.ShowResultError(this, res);
        else RefreshGrid();
    }

    private void OnGrantClick(object? sender, EventArgs e)
    {
        int tkId = DataGridViewHelper.GetSelectedTag<int>(grid);
        using var dlg = new CapQuyenDialog(tkId);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnRevokeClick(object? sender, EventArgs e)
    {
        var cq = DataGridViewHelper.GetSelectedTag<CapQuyen>(gridPerms);
        if (cq == null) return;
        var res = MockRepository.Instance.ThuHoiQuyen(cq.MaTaiKhoan, cq.MaChucNang, cq.MaDonViPhamVi);
        if (!res.Ok) DialogUiHelper.ShowResultError(this, res);
        else RefreshGrid();
    }
}
