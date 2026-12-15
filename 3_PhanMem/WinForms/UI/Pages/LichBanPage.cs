using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.Models;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class LichBanPage : UserControl, IAppPage
{
    public LichBanPage()
    {
        InitializeComponent();
        ConfigureToolbarButtons();

        DataGridViewHelper.Configure(grid,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã LB", 82, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Quân nhân", 210),
            new GridCol("Loại bận", 110, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Bắt đầu", 125, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Kết thúc", 125, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Lý do", 260, true));

        cmbQuanNhan.SelectedIndexChanged += OnFilterChanged;
        cmbLoai.SelectedIndexChanged += OnFilterChanged;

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
        Setup(btnAdd, "clock_busy");
        Setup(btnDelete, "delete");
        btnSearch.Height = 25;
        btnSearch.AutoSize = true;
        btnSearch.AutoSizeMode = AutoSizeMode.GrowAndShrink;
        btnSearch.MinimumSize = Size.Empty;
        btnSearch.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnSearch, "search");
    }

    public void RefreshData()
    {
        int prevQn = ComboBoxHelper.GetValue(cmbQuanNhan, 0);
        string prevLoai = ComboBoxHelper.GetValue(cmbLoai, "ALL");

        RepoComboHelper.FillQuanNhan(cmbQuanNhan, includeAll: true, allLabel: "-- Tất cả quân nhân --", selectedId: prevQn);
        ComboBoxHelper.SetChoices(cmbLoai,
        [
            ("ALL", "-- Tất cả --"),
            ("CUNG", "Bận cứng"),
            ("MEM", "Bận mềm")
        ], prevLoai);

        RefreshGrid();
    }

    private void OnFilterChanged(object? sender, EventArgs e)
    {
        pagination.ResetToFirstPage();
        RefreshGrid();
    }

    private void RefreshGrid()
    {
        var repo = MockRepository.Instance;
        int qnFilter = ComboBoxHelper.GetValue(cmbQuanNhan, 0);
        string loaiFilter = ComboBoxHelper.GetValue(cmbLoai, "ALL");

        var filtered = new List<LichBan>();
        foreach (var lb in repo.LichBans)
        {
            if (!repo.IsQuanNhanVisible(lb.MaQuanNhan)) continue;
            if (qnFilter > 0 && lb.MaQuanNhan != qnFilter) continue;
            if (loaiFilter != "ALL" && lb.LoaiBan != loaiFilter) continue;
            filtered.Add(lb);
        }

        var pageRows = pagination.Slice(filtered);
        grid.Rows.Clear();
        foreach (var lb in pageRows)
        {
            var qn = repo.FindQuanNhan(lb.MaQuanNhan);
            var cb = qn != null ? repo.FindCapBac(qn.MaCapBac) : null;
            int rIdx = DataGridViewHelper.AddRowWithTag(grid, lb.MaLichBan,
                false,
                $"LB-{lb.MaLichBan:D3}",
                qn != null ? $"{cb?.TenCapBac} {qn.HoTen}".Trim() : string.Empty,
                DomainFormatters.FormatLoaiLichBan(lb.LoaiBan),
                lb.BatDau.ToString("dd/MM/yyyy HH:mm"),
                lb.KetThuc.ToString("dd/MM/yyyy HH:mm"),
                lb.LyDo);

            grid.Rows[rIdx].Cells[3].Style.ForeColor = lb.LoaiBan == "CUNG"
                ? Color.FromArgb(185, 28, 28)
                : Color.FromArgb(180, 83, 9);
        }
        UpdateActionStates();
    }

    private void UpdateActionStates()
    {
        btnDelete.Enabled = DataGridViewHelper.GetSelectedTag<long>(grid) > 0;
    }

    private void OnAddClick(object? sender, EventArgs e)
    {
        int qnId = ComboBoxHelper.GetValue(cmbQuanNhan, 0);
        using var dlg = new LichBanDialog(qnId > 0 ? qnId : null);
        if (dlg.ShowDialog(this) == DialogResult.OK) RefreshGrid();
    }

    private void OnDeleteClick(object? sender, EventArgs e)
    {
        long id = DataGridViewHelper.GetSelectedTag<long>(grid);
        if (id <= 0) return;
        if (MessageBox.Show(this, $"Xóa lịch bận LB-{id:D3}?", "Xác nhận",
                MessageBoxButtons.YesNo, MessageBoxIcon.Question) != DialogResult.Yes) return;

        var res = MockRepository.Instance.XoaLichBan(id);
        if (!res.Ok) DialogUiHelper.ShowResultError(this, res);
        else RefreshGrid();
    }
}
