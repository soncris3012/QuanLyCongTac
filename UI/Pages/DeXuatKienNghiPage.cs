using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.Resources;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Pages;

public sealed class DeXuatKienNghiPage : UserControl, IAppPage
{
    private readonly TextBox _txtSearch = new() { Width = 220, PlaceholderText = "Nội dung đề xuất, đơn vị..." };
    private readonly ComboBox _cboStatus = new() { DropDownStyle = ComboBoxStyle.DropDownList, Width = 140 };
    private readonly Button _btnGui = new() { Text = "Đề xuất kiến nghị" };
    private readonly Button _btnXuLy = new() { Text = "Xử lý (Duyệt / Từ chối)" };
    private readonly Button _btnSearch = new() { Text = "Tìm kiếm" };
    private readonly DataGridView _gridMain = new();
    private readonly DataGridView _gridHistory = new();
    private readonly PaginationBar _pager = new();
    private List<DeXuatKienNghi> _filtered = [];

    public DeXuatKienNghiPage()
    {
        Dock = DockStyle.Fill;
        BackColor = Color.White;
        BuildUi();
    }

    private static void StyleBtn(Button b, Image? icon)
    {
        b.AutoSize = true;
        b.FlatStyle = FlatStyle.Flat;
        b.BackColor = AppTheme.ButtonBg;
        b.FlatAppearance.BorderColor = AppTheme.ButtonBorder;
        b.FlatAppearance.MouseOverBackColor = AppTheme.ButtonHoverBg;
        b.Font = AppTheme.FontDefault;
        b.Padding = new Padding(6, 2, 8, 2);
        b.Margin = new Padding(4, 2, 0, 2);
        b.Image = icon;
        b.ImageAlign = ContentAlignment.MiddleLeft;
        b.TextImageRelation = TextImageRelation.ImageBeforeText;
    }

    private static void StyleGrid(DataGridView g)
    {
        g.AllowUserToAddRows = false;
        g.AllowUserToDeleteRows = false;
        g.ReadOnly = true;
        g.MultiSelect = false;
        g.SelectionMode = DataGridViewSelectionMode.FullRowSelect;
        g.RowHeadersVisible = false;
        g.BackgroundColor = Color.White;
        g.GridColor = AppTheme.GridLine;
        g.BorderStyle = BorderStyle.FixedSingle;
        g.EnableHeadersVisualStyles = false;
        g.ColumnHeadersDefaultCellStyle.BackColor = AppTheme.GridHeaderTop;
        g.ColumnHeadersDefaultCellStyle.ForeColor = Color.White;
        g.ColumnHeadersDefaultCellStyle.Font = AppTheme.FontBold;
        g.AlternatingRowsDefaultCellStyle.BackColor = AppTheme.GridAltRow;
        g.DefaultCellStyle.SelectionBackColor = AppTheme.GridSelectedRow;
        g.DefaultCellStyle.SelectionForeColor = AppTheme.TextPrimary;
        g.DefaultCellStyle.Font = AppTheme.FontDefault;
        g.RowTemplate.Height = 26;
    }

    private void BuildUi()
    {
        var lblTitle = new Label
        {
            Text = "ĐỀ XUẤT KIẾN NGHỊ",
            Font = AppTheme.FontPageTitle,
            ForeColor = AppTheme.HeaderRed,
            AutoSize = true,
            Dock = DockStyle.Left,
            Padding = new Padding(8, 6, 0, 4)
        };

        var pnlHeader = new Panel { Dock = DockStyle.Top, Height = 38, Padding = new Padding(6, 4, 8, 2) };
        var flwButtons = new FlowLayoutPanel { Dock = DockStyle.Right, AutoSize = true, FlowDirection = FlowDirection.LeftToRight, WrapContents = false };
        StyleBtn(_btnGui, AppAssets.LoadIcon("add", 14));
        StyleBtn(_btnXuLy, AppAssets.LoadIcon("check_green", 14));
        _btnGui.Click += OnGuiClick;
        _btnXuLy.Click += OnXuLyClick;
        flwButtons.Controls.Add(_btnGui);
        flwButtons.Controls.Add(_btnXuLy);
        pnlHeader.Controls.Add(lblTitle);
        pnlHeader.Controls.Add(flwButtons);

        var pnlFilter = new FlowLayoutPanel { Dock = DockStyle.Top, Height = 36, Padding = new Padding(8, 4, 8, 4), BackColor = Color.FromArgb(248, 250, 252) };
        _cboStatus.Items.AddRange(["-- Tất cả --", "Đang chờ", "Đã phê duyệt", "Từ chối"]);
        _cboStatus.SelectedIndex = 0;
        _cboStatus.SelectedIndexChanged += (_, _) => { _pager.ResetToFirstPage(); RefreshData(); };
        StyleBtn(_btnSearch, AppAssets.LoadIcon("search", 14));
        _btnSearch.Click += (_, _) => { _pager.ResetToFirstPage(); RefreshData(); };
        pnlFilter.Controls.Add(new Label { Text = "Từ khóa:", AutoSize = true, Padding = new Padding(0, 6, 4, 0) });
        pnlFilter.Controls.Add(_txtSearch);
        pnlFilter.Controls.Add(new Label { Text = "Trạng thái:", AutoSize = true, Padding = new Padding(8, 6, 4, 0) });
        pnlFilter.Controls.Add(_cboStatus);
        pnlFilter.Controls.Add(_btnSearch);

        var split = new SplitContainer { Dock = DockStyle.Fill, Orientation = Orientation.Horizontal, SplitterDistance = 280 };
        var pnlTop = new Panel { Dock = DockStyle.Fill };
        StyleGrid(_gridMain);
        _gridMain.Dock = DockStyle.Fill;
        _gridMain.SelectionChanged += (_, _) => UpdateActionButtons();
        _gridMain.Columns.Add("MaDX", "Mã ĐX");
        _gridMain.Columns.Add("DonVi", "Đơn vị đề xuất");
        _gridMain.Columns.Add("NoiDung", "Ý kiến đề xuất");
        _gridMain.Columns.Add("ThoiDiem", "Thời điểm đề xuất");
        _gridMain.Columns.Add("NguoiNhan", "Người tiếp nhận");
        _gridMain.Columns.Add("TrangThai", "Trạng thái");
        _gridMain.Columns.Add("YKien", "Ý kiến xử lý");
        _gridMain.Columns["MaDX"]!.Width = 70;
        _gridMain.Columns["DonVi"]!.Width = 115;
        _gridMain.Columns["NoiDung"]!.AutoSizeMode = DataGridViewAutoSizeColumnMode.Fill;
        _gridMain.Columns["ThoiDiem"]!.Width = 125;
        _gridMain.Columns["NguoiNhan"]!.Width = 175;
        _gridMain.Columns["TrangThai"]!.Width = 105;
        _gridMain.Columns["YKien"]!.Width = 200;

        _pager.Dock = DockStyle.Bottom;
        _pager.PageChanged += BindCurrentPage;
        pnlTop.Controls.Add(_gridMain);
        pnlTop.Controls.Add(_pager);
        split.Panel1.Controls.Add(pnlTop);

        var pnlBottom = new Panel { Dock = DockStyle.Fill };
        var lblHist = new Label
        {
            Text = "LỊCH SỬ XỬ LÝ ĐỀ XUẤT",
            Font = AppTheme.FontBold,
            ForeColor = AppTheme.HeaderNavy,
            Dock = DockStyle.Top,
            Height = 26,
            Padding = new Padding(8, 4, 0, 2),
            BackColor = Color.FromArgb(241, 245, 249)
        };
        StyleGrid(_gridHistory);
        _gridHistory.Dock = DockStyle.Fill;
        _gridHistory.Columns.Add("Buoc", "Bước");
        _gridHistory.Columns.Add("DonVi", "Đơn vị đề xuất");
        _gridHistory.Columns.Add("NguoiXL", "Người xử lý");
        _gridHistory.Columns.Add("NoiDung", "Ý kiến đề xuất");
        _gridHistory.Columns.Add("HanhDong", "Trạng thái");
        _gridHistory.Columns.Add("ThoiDiem", "Thời điểm xử lý");
        _gridHistory.Columns.Add("YKien", "Ý kiến xử lý");
        _gridHistory.Columns["Buoc"]!.Width = 65;
        _gridHistory.Columns["DonVi"]!.Width = 110;
        _gridHistory.Columns["NguoiXL"]!.Width = 175;
        _gridHistory.Columns["NoiDung"]!.AutoSizeMode = DataGridViewAutoSizeColumnMode.Fill;
        _gridHistory.Columns["HanhDong"]!.Width = 105;
        _gridHistory.Columns["ThoiDiem"]!.Width = 125;
        _gridHistory.Columns["YKien"]!.Width = 200;
        pnlBottom.Controls.Add(_gridHistory);
        pnlBottom.Controls.Add(lblHist);
        split.Panel2.Controls.Add(pnlBottom);

        Controls.Add(split);
        Controls.Add(pnlFilter);
        Controls.Add(pnlHeader);
    }

    public void RefreshData()
    {
        var repo = MockRepository.Instance;
        string q = _txtSearch.Text.Trim().ToLowerInvariant();
        string? st = _cboStatus.SelectedIndex switch { 1 => "MOI", 2 => "DUYET", 3 => "TUCHOI", _ => null };

        _filtered = repo.DeXuatKienNghis
            .OrderByDescending(d => d.ThoiDiemDeXuat)
            .ThenByDescending(d => d.MaDeXuat)
            .Where(d => st == null || d.TrangThai == st)
            .Where(d => string.IsNullOrEmpty(q)
                || d.NoiDungDeXuat.ToLowerInvariant().Contains(q)
                || d.YKienXuLy.ToLowerInvariant().Contains(q)
                || (repo.FindDonVi(d.MaDonViDeXuat)?.KyHieu.ToLowerInvariant().Contains(q) ?? false))
            .ToList();

        _pager.SetTotalRecords(_filtered.Count);
        BindCurrentPage();
        BindHistory();
        UpdateActionButtons();
    }

    private void BindCurrentPage()
    {
        var repo = MockRepository.Instance;
        _gridMain.Rows.Clear();
        int skip = (_pager.CurrentPage - 1) * _pager.PageSize;
        foreach (var d in _filtered.Skip(skip).Take(_pager.PageSize))
        {
            var dv = repo.FindDonVi(d.MaDonViDeXuat);
            string nhan = repo.FindDonVi(d.MaDonViNhan)?.TenDonVi ?? "";
            string st = d.TrangThai switch { "DUYET" => "Đã phê duyệt", "TUCHOI" => "Từ chối", _ => "Đang chờ" };
            int idx = _gridMain.Rows.Add($"ĐX-{d.MaDeXuat}", dv?.KyHieu ?? "", d.NoiDungDeXuat, d.ThoiDiemDeXuat.ToString("dd/MM/yyyy HH:mm"), nhan, st, d.YKienXuLy);
            _gridMain.Rows[idx].Tag = d;
        }
        UpdateActionButtons();
    }

    private void BindHistory()
    {
        var repo = MockRepository.Instance;
        _gridHistory.Rows.Clear();
        foreach (var l in repo.LichSuXuLyDeXuats.OrderByDescending(x => x.ThoiDiem).ThenByDescending(x => x.MaLichSu))
        {
            var dx = repo.DeXuatKienNghis.FirstOrDefault(d => d.MaDeXuat == l.MaDeXuat);
            string dv = dx != null ? (repo.FindDonVi(dx.MaDonViDeXuat)?.KyHieu ?? "") : "";
            string st = l.HanhDong == "DUYET" ? "Đã phê duyệt" : "Từ chối";
            _gridHistory.Rows.Add($"Lần {l.SoBuoc}", dv, repo.TenNguoiDungTaiKhoan(l.MaNguoiXuLy), dx?.NoiDungDeXuat ?? "", st, l.ThoiDiem.ToString("dd/MM/yyyy HH:mm"), l.YKien);
        }
    }

    private DeXuatKienNghi? SelectedDeXuat => _gridMain.CurrentRow?.Tag as DeXuatKienNghi;

    private void UpdateActionButtons()
    {
        var repo = MockRepository.Instance;
        var dv = repo.FindDonVi(repo.CurrentDonViId);
        _btnGui.Enabled = dv != null && dv.CapDonVi != "TIEUDOAN" && dv.MaDonViCha != null;
        _btnXuLy.Enabled = repo.CoQuyenXuLyDeXuat(SelectedDeXuat);
    }

    private void OnGuiClick(object? sender, EventArgs e)
    {
        var repo = MockRepository.Instance;
        var dv = repo.FindDonVi(repo.CurrentDonViId);
        var dvCha = dv?.MaDonViCha != null ? repo.FindDonVi(dv.MaDonViCha.Value) : null;
        using var dlg = new Form { Text = "Gửi đề xuất kiến nghị", Size = new Size(480, 270), StartPosition = FormStartPosition.CenterParent, FormBorderStyle = FormBorderStyle.FixedDialog, MaximizeBox = false, MinimizeBox = false };
        var txtND = new TextBox { Multiline = true, Left = 130, Top = 74, Width = 315, Height = 100 };
        var btnOk = new Button { Text = "Gửi đề xuất", Left = 265, Top = 188, Width = 95, DialogResult = DialogResult.OK };
        var btnCancel = new Button { Text = "Đóng", Left = 368, Top = 188, Width = 77, DialogResult = DialogResult.Cancel };
        dlg.Controls.AddRange([
            new Label { Text = "Đơn vị đề xuất:", Left = 16, Top = 18, AutoSize = true },
            new TextBox { Left = 130, Top = 14, Width = 315, ReadOnly = true, Text = dv?.TenDonVi ?? "" },
            new Label { Text = "Đơn vị tiếp nhận:", Left = 16, Top = 46, AutoSize = true },
            new TextBox { Left = 130, Top = 42, Width = 315, ReadOnly = true, Text = dvCha?.TenDonVi ?? "" },
            new Label { Text = "Nội dung (*):", Left = 16, Top = 76, AutoSize = true },
            txtND, btnOk, btnCancel
        ]);
        dlg.AcceptButton = btnOk;
        dlg.CancelButton = btnCancel;
        if (dlg.ShowDialog(this) != DialogResult.OK) return;
        var res = repo.GuiDeXuatKienNghi(txtND.Text);
        MessageBox.Show(this, res.Message, res.Ok ? "Thành công" : "Thông báo", MessageBoxButtons.OK, res.Ok ? MessageBoxIcon.Information : MessageBoxIcon.Warning);
        if (res.Ok) RefreshData();
    }

    private void OnXuLyClick(object? sender, EventArgs e)
    {
        var dx = SelectedDeXuat;
        if (dx == null) return;
        var repo = MockRepository.Instance;
        using var dlg = new Form { Text = $"Xử lý đề xuất ĐX-{dx.MaDeXuat}", Size = new Size(480, 260), StartPosition = FormStartPosition.CenterParent, FormBorderStyle = FormBorderStyle.FixedDialog, MaximizeBox = false, MinimizeBox = false };
        var cboHD = new ComboBox { Left = 130, Top = 16, Width = 315, DropDownStyle = ComboBoxStyle.DropDownList };
        cboHD.Items.AddRange(["Phê duyệt (DUYET)", "Từ chối (TUCHOI)"]);
        cboHD.SelectedIndex = dx.TrangThai == "TUCHOI" ? 1 : 0;
        var txtYK = new TextBox { Multiline = true, Left = 130, Top = 52, Width = 315, Height = 115, Text = dx.YKienXuLy };
        var btnOk = new Button { Text = "Lưu quyết định", Left = 245, Top = 180, Width = 115, DialogResult = DialogResult.OK };
        var btnCancel = new Button { Text = "Đóng", Left = 368, Top = 180, Width = 77, DialogResult = DialogResult.Cancel };
        dlg.Controls.AddRange([
            new Label { Text = "Quyết định:", Left = 16, Top = 20, AutoSize = true }, cboHD,
            new Label { Text = "Ý kiến xử lý:", Left = 16, Top = 54, AutoSize = true }, txtYK,
            btnOk, btnCancel
        ]);
        dlg.AcceptButton = btnOk;
        dlg.CancelButton = btnCancel;
        if (dlg.ShowDialog(this) != DialogResult.OK) return;
        string hd = cboHD.SelectedIndex == 1 ? "TUCHOI" : "DUYET";
        var res = repo.XuLyDeXuatKienNghi(dx.MaDeXuat, hd, txtYK.Text);
        MessageBox.Show(this, res.Message, res.Ok ? "Thành công" : "Thông báo", MessageBoxButtons.OK, res.Ok ? MessageBoxIcon.Information : MessageBoxIcon.Warning);
        if (res.Ok) RefreshData();
    }
}
