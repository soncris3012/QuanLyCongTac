using System.Drawing;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Controls;

public partial class PaginationBar : UserControl
{
    public event Action? PageChanged;

    private int _currentPage = 1;
    private int _pageSize = 20;
    private int _totalRecords;
    private bool _updating;

    public int CurrentPage => _currentPage;
    public int PageSize => _pageSize;
    public int TotalRecords => _totalRecords;
    public int TotalPages => Math.Max(1, (_totalRecords + _pageSize - 1) / _pageSize);

    public PaginationBar()
    {
        InitializeComponent();
        _updating = true;
        cmbPageSize.SelectedIndex = 0;
        _updating = false;
        RebuildButtons();
    }

    public void SetTotalRecords(int total)
    {
        _totalRecords = Math.Max(0, total);
        if (_currentPage > TotalPages)
            _currentPage = TotalPages;
        if (_currentPage < 1)
            _currentPage = 1;
        RebuildButtons();
    }

    public void ResetToFirstPage()
    {
        _currentPage = 1;
        RebuildButtons();
    }

    public List<T> Slice<T>(IReadOnlyList<T> items)
    {
        SetTotalRecords(items.Count);
        int start = (_currentPage - 1) * _pageSize;
        if (start >= items.Count) return [];
        int count = Math.Min(_pageSize, items.Count - start);
        var result = new List<T>(count);
        for (int i = 0; i < count; i++)
            result.Add(items[start + i]);
        return result;
    }

    private void GoToPage(int page)
    {
        int clamped = Math.Clamp(page, 1, TotalPages);
        if (clamped == _currentPage) return;
        _currentPage = clamped;
        RebuildButtons();
        PageChanged?.Invoke();
    }

    private void OnPageSizeChanged(object? sender, EventArgs e)
    {
        if (_updating) return;
        if (int.TryParse(cmbPageSize.SelectedItem?.ToString(), out int size) && size > 0)
        {
            _pageSize = size;
            _currentPage = 1;
            RebuildButtons();
            PageChanged?.Invoke();
        }
    }

    private void RebuildButtons()
    {
        lblSummary.Text = $"Trang {_currentPage} trên {TotalPages} ({_totalRecords} bản ghi)";

        pnlPageButtons.SuspendLayout();
        foreach (Control c in pnlPageButtons.Controls)
            c.Dispose();
        pnlPageButtons.Controls.Clear();

        var btnPrev = CreatePageButton("« Trước", active: false, enabled: _currentPage > 1, 56);
        btnPrev.Click += (_, _) => GoToPage(_currentPage - 1);
        pnlPageButtons.Controls.Add(btnPrev);

        int start = Math.Max(1, _currentPage - 2);
        int end = Math.Min(TotalPages, start + 4);
        if (end - start < 4)
            start = Math.Max(1, end - 4);

        for (int p = start; p <= end; p++)
        {
            int target = p;
            var btn = CreatePageButton(p.ToString(), active: p == _currentPage, enabled: true, 24);
            btn.Click += (_, _) => GoToPage(target);
            pnlPageButtons.Controls.Add(btn);
        }

        var btnNext = CreatePageButton("Sau »", active: false, enabled: _currentPage < TotalPages, 50);
        btnNext.Click += (_, _) => GoToPage(_currentPage + 1);
        pnlPageButtons.Controls.Add(btnNext);

        pnlPageButtons.ResumeLayout();
    }

    private static Button CreatePageButton(string text, bool active, bool enabled, int minWidth)
    {
        var btn = new Button
        {
            Text = text,
            AutoSize = true,
            MinimumSize = new Size(minWidth, 21),
            Height = 21,
            Padding = new Padding(5, 0, 5, 0),
            Margin = new Padding(2, 0, 2, 0),
            FlatStyle = FlatStyle.Flat,
            Enabled = enabled,
            Cursor = enabled ? Cursors.Hand : Cursors.Default,
            Font = active ? AppTheme.FontBold : AppTheme.FontSmall,
            BackColor = active ? AppTheme.HeaderRed : Color.FromArgb(241, 245, 249),
            ForeColor = active ? Color.White : (enabled ? AppTheme.TextPrimary : Color.FromArgb(148, 163, 184))
        };
        btn.FlatAppearance.BorderSize = 1;
        btn.FlatAppearance.BorderColor = active ? AppTheme.HeaderRed : AppTheme.GridBorder;
        btn.FlatAppearance.MouseOverBackColor = active ? AppTheme.HeaderRed : AppTheme.ButtonHoverBg;
        return btn;
    }
}
