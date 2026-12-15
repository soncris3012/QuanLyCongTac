using System.Drawing;
using QuanLyCongTac.Resources;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Controls;

public sealed class SidebarNavControl : Panel
{
    public sealed class NavGroup
    {
        public string Title { get; }
        public string IconKey { get; }
        public bool Expanded { get; set; } = true;
        public List<NavLeaf> Children { get; } = [];

        public NavGroup(string title, string iconKey)
        {
            Title = title;
            IconKey = iconKey;
        }
    }

    public sealed class NavLeaf
    {
        public string Key { get; }
        public string Title { get; }
        public string IconKey { get; }

        public NavLeaf(string key, string title, string iconKey)
        {
            Key = key;
            Title = title;
            IconKey = iconKey;
        }
    }

    private sealed record RowHit(Rectangle Bounds, NavGroup? Group, NavLeaf? Leaf);

    private const int GroupHeight = 27;
    private const int LeafHeight = 25;

    private readonly List<NavGroup> _groups = [];
    private readonly List<RowHit> _rows = [];
    private string _selectedKey = string.Empty;
    private int _hoverIndex = -1;

    public event Action<string>? PageSelected;

    public string SelectedKey => _selectedKey;

    public SidebarNavControl()
    {
        DoubleBuffered = true;
        SetStyle(ControlStyles.OptimizedDoubleBuffer | ControlStyles.AllPaintingInWmPaint | ControlStyles.ResizeRedraw | ControlStyles.UserPaint, true);
        BackColor = AppTheme.SidebarBg;
        AutoScroll = true;
    }

    public void SetGroups(IEnumerable<NavGroup> groups)
    {
        _groups.Clear();
        _groups.AddRange(groups);
        RebuildLayout();
        Invalidate();
    }

    public void SelectPage(string key, bool raiseEvent = true)
    {
        if (string.IsNullOrEmpty(key)) return;
        foreach (var g in _groups)
        {
            foreach (var leaf in g.Children)
            {
                if (leaf.Key == key)
                {
                    if (!g.Expanded)
                        g.Expanded = true;
                    _selectedKey = key;
                    RebuildLayout();
                    Invalidate();
                    if (raiseEvent)
                        PageSelected?.Invoke(key);
                    return;
                }
            }
        }
    }

    protected override void OnSizeChanged(EventArgs e)
    {
        base.OnSizeChanged(e);
        RebuildLayout();
        Invalidate();
    }

    private void RebuildLayout()
    {
        _rows.Clear();
        int rowWidth = Math.Max(180, ClientSize.Width - 6);
        int y = 4;

        foreach (var g in _groups)
        {
            _rows.Add(new RowHit(new Rectangle(3, y, rowWidth, GroupHeight), g, null));
            y += GroupHeight;

            if (g.Expanded)
            {
                foreach (var leaf in g.Children)
                {
                    _rows.Add(new RowHit(new Rectangle(3, y, rowWidth, LeafHeight), g, leaf));
                    y += LeafHeight;
                }
            }
            y += 2;
        }

        // Only vertical scrolling when window is short; width 0 disables horizontal scrollbar completely.
        AutoScrollMinSize = new Size(0, y + 6);
    }

    protected override void OnMouseMove(MouseEventArgs e)
    {
        base.OnMouseMove(e);
        int hit = HitTestIndex(e.Location);
        if (hit != _hoverIndex)
        {
            _hoverIndex = hit;
            Cursor = hit >= 0 ? Cursors.Hand : Cursors.Default;
            Invalidate();
        }
    }

    protected override void OnMouseLeave(EventArgs e)
    {
        base.OnMouseLeave(e);
        if (_hoverIndex != -1)
        {
            _hoverIndex = -1;
            Cursor = Cursors.Default;
            Invalidate();
        }
    }

    protected override void OnMouseDown(MouseEventArgs e)
    {
        base.OnMouseDown(e);
        if (e.Button != MouseButtons.Left) return;

        int idx = HitTestIndex(e.Location);
        if (idx < 0 || idx >= _rows.Count) return;

        var row = _rows[idx];
        if (row.Leaf == null && row.Group != null)
        {
            row.Group.Expanded = !row.Group.Expanded;
            RebuildLayout();
            Invalidate();
        }
        else if (row.Leaf != null)
        {
            _selectedKey = row.Leaf.Key;
            Invalidate();
            PageSelected?.Invoke(row.Leaf.Key);
        }
    }

    private int HitTestIndex(Point pt)
    {
        int vy = pt.Y - AutoScrollPosition.Y;
        for (int i = 0; i < _rows.Count; i++)
        {
            var r = _rows[i].Bounds;
            if (vy >= r.Top && vy < r.Bottom && pt.X >= 0 && pt.X <= ClientSize.Width)
                return i;
        }
        return -1;
    }

    protected override void OnPaint(PaintEventArgs e)
    {
        var g = e.Graphics;
        g.Clear(AppTheme.SidebarBg);

        int scrollY = AutoScrollPosition.Y;
        int w = Math.Max(180, ClientSize.Width - 6);

        for (int i = 0; i < _rows.Count; i++)
        {
            var row = _rows[i];
            var rect = new Rectangle(3, row.Bounds.Y + scrollY, w, row.Bounds.Height);
            if (rect.Bottom < 0 || rect.Top > ClientSize.Height) continue;

            if (row.Leaf == null && row.Group != null)
            {
                if (i == _hoverIndex)
                {
                    using var hoverBrush = new SolidBrush(AppTheme.SidebarHoverBg);
                    g.FillRectangle(hoverBrush, rect);
                }

                string chevron = row.Group.Expanded ? "▾" : "▸";
                var chevRect = new Rectangle(rect.Left + 4, rect.Top, 14, rect.Height);
                TextRenderer.DrawText(g, chevron, AppTheme.FontSmall, chevRect, AppTheme.TextMuted,
                    TextFormatFlags.HorizontalCenter | TextFormatFlags.VerticalCenter);

                var icon = AppAssets.LoadIcon(row.Group.IconKey, 16);
                if (icon != null)
                    g.DrawImage(icon, rect.Left + 20, rect.Top + (rect.Height - 16) / 2, 16, 16);

                var textRect = new Rectangle(rect.Left + 41, rect.Top, Math.Max(40, rect.Width - 44), rect.Height);
                TextRenderer.DrawText(g, row.Group.Title, AppTheme.FontBold, textRect, AppTheme.SidebarParentText,
                    TextFormatFlags.Left | TextFormatFlags.VerticalCenter | TextFormatFlags.EndEllipsis | TextFormatFlags.NoPrefix);
            }
            else if (row.Leaf != null)
            {
                bool isSelected = row.Leaf.Key == _selectedKey;
                bool isHover = !isSelected && i == _hoverIndex;

                var boxRect = new Rectangle(rect.Left + 10, rect.Top + 1, rect.Width - 12, rect.Height - 2);
                if (isSelected)
                {
                    using var fillBrush = new SolidBrush(AppTheme.SidebarActiveBg);
                    using var borderPen = new Pen(AppTheme.SidebarActiveBorder);
                    g.FillRectangle(fillBrush, boxRect);
                    g.DrawRectangle(borderPen, boxRect.X, boxRect.Y, boxRect.Width - 1, boxRect.Height - 1);
                }
                else if (isHover)
                {
                    using var hoverBrush = new SolidBrush(AppTheme.SidebarHoverBg);
                    g.FillRectangle(hoverBrush, boxRect);
                }

                var icon = AppAssets.LoadIcon(row.Leaf.IconKey, 15);
                if (icon != null)
                    g.DrawImage(icon, boxRect.Left + 12, rect.Top + (rect.Height - 15) / 2, 15, 15);

                var textRect = new Rectangle(boxRect.Left + 32, rect.Top, Math.Max(40, boxRect.Width - 36), rect.Height);
                TextRenderer.DrawText(g, row.Leaf.Title,
                    isSelected ? AppTheme.FontBold : AppTheme.FontDefault,
                    textRect,
                    isSelected ? AppTheme.HeaderRed : AppTheme.TextPrimary,
                    TextFormatFlags.Left | TextFormatFlags.VerticalCenter | TextFormatFlags.EndEllipsis | TextFormatFlags.NoPrefix);
            }
        }
    }
}
