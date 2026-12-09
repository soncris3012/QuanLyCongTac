using System.ComponentModel;
using System.Drawing;
using System.Drawing.Drawing2D;
using QuanLyCongTac.Resources;
using QuanLyCongTac.UI.Theme;

namespace QuanLyCongTac.UI.Controls;

public sealed class BufferedPanel : Panel
{
    public BufferedPanel()
    {
        DoubleBuffered = true;
        SetStyle(ControlStyles.OptimizedDoubleBuffer | ControlStyles.AllPaintingInWmPaint | ControlStyles.ResizeRedraw, true);
    }
}

public sealed class BufferedTableLayoutPanel : TableLayoutPanel
{
    public BufferedTableLayoutPanel()
    {
        DoubleBuffered = true;
        SetStyle(ControlStyles.OptimizedDoubleBuffer | ControlStyles.AllPaintingInWmPaint | ControlStyles.ResizeRedraw, true);
    }
}

public sealed class BufferedDataGridView : DataGridView
{
    public BufferedDataGridView()
    {
        DoubleBuffered = true;
        SetStyle(ControlStyles.OptimizedDoubleBuffer | ControlStyles.AllPaintingInWmPaint, true);
    }
}

public sealed class StyledSidebarTreeView : TreeView
{
    private TreeNode? _hoveredNode;

    public StyledSidebarTreeView()
    {
        DoubleBuffered = true;
        SetStyle(ControlStyles.OptimizedDoubleBuffer | ControlStyles.AllPaintingInWmPaint, true);
        DrawMode = TreeViewDrawMode.OwnerDrawText;
        BorderStyle = BorderStyle.None;
        BackColor = AppTheme.SidebarBg;
        ForeColor = AppTheme.TextPrimary;
        Font = AppTheme.FontDefault;
        FullRowSelect = true;
        HideSelection = false;
        HotTracking = false;
        Indent = 18;
        ItemHeight = 25;
        ShowLines = true;
        ShowPlusMinus = true;
        ShowRootLines = true;
        LineColor = Color.FromArgb(182, 194, 208);
    }

    protected override void OnMouseMove(MouseEventArgs e)
    {
        base.OnMouseMove(e);
        var hit = HitTest(e.Location);
        if (hit.Node != _hoveredNode)
        {
            _hoveredNode = hit.Node;
            Cursor = hit.Node != null ? Cursors.Hand : Cursors.Default;
            Invalidate();
        }
    }

    protected override void OnMouseLeave(EventArgs e)
    {
        base.OnMouseLeave(e);
        if (_hoveredNode != null)
        {
            _hoveredNode = null;
            Cursor = Cursors.Default;
            Invalidate();
        }
    }

    protected override void OnDrawNode(DrawTreeNodeEventArgs e)
    {
        if (e.Node == null) return;

        bool isRoot = e.Node.Parent == null;
        bool isSelected = (e.State & TreeNodeStates.Selected) != 0 || e.Node == SelectedNode;
        bool isHovered = e.Node == _hoveredNode && !isSelected;

        var rowBounds = new Rectangle(Math.Max(0, e.Bounds.X - 2), e.Bounds.Y + 1,
            Math.Max(10, ClientSize.Width - Math.Max(0, e.Bounds.X - 2) - 4), e.Bounds.Height - 2);

        Color fill = AppTheme.SidebarBg;
        if (isSelected && !isRoot)
            fill = AppTheme.SidebarActiveBg;
        else if (isSelected && isRoot)
            fill = AppTheme.SidebarHoverBg;
        else if (isHovered)
            fill = AppTheme.SidebarHoverBg;

        using (var bgBrush = new SolidBrush(fill))
            e.Graphics.FillRectangle(bgBrush, rowBounds);

        if (isSelected && !isRoot)
        {
            using var borderPen = new Pen(AppTheme.SidebarActiveBorder);
            e.Graphics.DrawRectangle(borderPen, rowBounds.X, rowBounds.Y, rowBounds.Width - 1, rowBounds.Height - 1);
        }

        Color foreColor = isRoot
            ? AppTheme.SidebarParentText
            : (isSelected ? AppTheme.HeaderRed : AppTheme.TextPrimary);
        Font font = (isRoot || isSelected) ? AppTheme.FontBold : AppTheme.FontDefault;

        var textRect = new Rectangle(e.Bounds.X + 2, e.Bounds.Y, Math.Max(40, ClientSize.Width - e.Bounds.X - 6), e.Bounds.Height);
        TextRenderer.DrawText(e.Graphics, e.Node.Text, font, textRect, foreColor,
            TextFormatFlags.Left | TextFormatFlags.VerticalCenter | TextFormatFlags.EndEllipsis);
    }
}

public sealed class MilitaryMenuRenderer : ToolStripProfessionalRenderer
{
    protected override void OnRenderToolStripBackground(ToolStripRenderEventArgs e)
    {
        if (e.ToolStrip is ToolStripDropDown)
        {
            base.OnRenderToolStripBackground(e);
            return;
        }

        var rect = e.AffectedBounds;
        if (rect.Width <= 0 || rect.Height <= 0) return;

        using var brush = new LinearGradientBrush(rect, AppTheme.MenuTop, AppTheme.MenuBottom, LinearGradientMode.Vertical);
        e.Graphics.FillRectangle(brush, rect);

        using var bottomPen = new Pen(AppTheme.MenuBorder);
        e.Graphics.DrawLine(bottomPen, 0, rect.Bottom - 1, rect.Right, rect.Bottom - 1);
    }

    protected override void OnRenderToolStripBorder(ToolStripRenderEventArgs e)
    {
        if (e.ToolStrip is ToolStripDropDown)
            base.OnRenderToolStripBorder(e);
    }

    protected override void OnRenderMenuItemBackground(ToolStripItemRenderEventArgs e)
    {
        var rect = new Rectangle(Point.Empty, e.Item.Size);
        if (e.Item.IsOnDropDown)
        {
            if (e.Item.Selected && e.Item.Enabled)
            {
                using var brush = new SolidBrush(AppTheme.SidebarActiveBg);
                using var pen = new Pen(AppTheme.SidebarActiveBorder);
                e.Graphics.FillRectangle(brush, rect);
                e.Graphics.DrawRectangle(pen, 0, 0, rect.Width - 1, rect.Height - 1);
            }
            return;
        }

        if ((e.Item.Selected || e.Item.Pressed) && e.Item.Enabled)
        {
            using var hoverBrush = new SolidBrush(AppTheme.MenuHover);
            e.Graphics.FillRectangle(hoverBrush, 1, 1, rect.Width - 2, rect.Height - 3);
        }
    }

    protected override void OnRenderItemText(ToolStripItemTextRenderEventArgs e)
    {
        if (!e.Item.IsOnDropDown)
            e.TextColor = Color.White;
        else
            e.TextColor = e.Item.Enabled ? AppTheme.TextPrimary : AppTheme.TextMuted;
        base.OnRenderItemText(e);
    }

    protected override void OnRenderSeparator(ToolStripSeparatorRenderEventArgs e)
    {
        if (!e.Item.IsOnDropDown)
        {
            int x = e.Item.Width / 2;
            using var pen = new Pen(Color.FromArgb(66, 255, 255, 255));
            e.Graphics.DrawLine(pen, x, 4, x, e.Item.Height - 6);
            return;
        }

        base.OnRenderSeparator(e);
    }
}

public sealed class MilitaryStatusRenderer : ToolStripProfessionalRenderer
{
    protected override void OnRenderToolStripBackground(ToolStripRenderEventArgs e)
    {
        var rect = e.AffectedBounds;
        if (rect.Width <= 0 || rect.Height <= 0) return;

        using var brush = new LinearGradientBrush(rect, AppTheme.StatusTop, AppTheme.StatusBottom, LinearGradientMode.Vertical);
        e.Graphics.FillRectangle(brush, rect);
        using var topPen = new Pen(AppTheme.StatusBottom);
        e.Graphics.DrawLine(topPen, 0, 0, rect.Right, 0);
    }

    protected override void OnRenderToolStripBorder(ToolStripRenderEventArgs e)
    {
    }
}

public sealed class ComboChoice<T>
{
    public T Value { get; }
    public string Display { get; }

    public ComboChoice(T value, string display)
    {
        Value = value;
        Display = display;
    }

    public override string ToString() => Display;
}

public static class ComboBoxHelper
{
    public static void SetChoices<T>(ComboBox combo, IEnumerable<(T Value, string Display)> items, T? selected = default)
    {
        combo.DisplayMember = nameof(ComboChoice<T>.Display);
        combo.ValueMember = nameof(ComboChoice<T>.Value);
        combo.BeginUpdate();
        combo.Items.Clear();
        int idx = 0;
        int match = 0;
        bool hasTarget = selected != null;
        foreach (var (val, disp) in items)
        {
            combo.Items.Add(new ComboChoice<T>(val, disp));
            if (hasTarget && EqualityComparer<T>.Default.Equals(val, selected))
                match = idx;
            idx++;
        }
        combo.EndUpdate();
        if (combo.Items.Count > 0)
            combo.SelectedIndex = match;
    }

    public static T GetValue<T>(ComboBox combo, T fallback = default!)
    {
        if (combo.SelectedItem is ComboChoice<T> choice)
            return choice.Value;
        return fallback;
    }

    public static void SelectValue<T>(ComboBox combo, T value)
    {
        for (int i = 0; i < combo.Items.Count; i++)
        {
            if (combo.Items[i] is ComboChoice<T> choice && EqualityComparer<T>.Default.Equals(choice.Value, value))
            {
                combo.SelectedIndex = i;
                return;
            }
        }
    }
}

public static class ActionButtonFactory
{
    public static Button CreateToolbarButton(string text, string? iconName = null, int height = 26)
    {
        var btn = new Button
        {
            Text = text,
            AutoSize = true,
            MinimumSize = new Size(80, height),
            Height = height,
            Padding = new Padding(8, 0, 8, 0),
            Margin = new Padding(4, 0, 0, 0),
            FlatStyle = FlatStyle.Flat,
            BackColor = AppTheme.ButtonBg,
            ForeColor = Color.FromArgb(20, 48, 86),
            Font = AppTheme.FontBold,
            Cursor = Cursors.Hand,
            TextImageRelation = TextImageRelation.ImageBeforeText,
            ImageAlign = ContentAlignment.MiddleLeft,
            TextAlign = ContentAlignment.MiddleCenter
        };
        btn.FlatAppearance.BorderColor = AppTheme.ButtonBorder;
        btn.FlatAppearance.BorderSize = 1;
        btn.FlatAppearance.MouseOverBackColor = AppTheme.ButtonHoverBg;
        btn.FlatAppearance.MouseDownBackColor = Color.FromArgb(212, 228, 248);

        if (!string.IsNullOrWhiteSpace(iconName))
        {
            btn.Image = AppAssets.LoadIcon(iconName, 15);
            if (btn.Image != null)
                btn.Padding = new Padding(6, 0, 8, 0);
        }
        return btn;
    }

    public static void StyleToolbarButton(Button btn, string? iconName = null)
    {
        btn.FlatStyle = FlatStyle.Flat;
        btn.FlatAppearance.BorderColor = AppTheme.ButtonBorder;
        btn.FlatAppearance.BorderSize = 1;
        btn.FlatAppearance.MouseOverBackColor = AppTheme.ButtonHoverBg;
        btn.FlatAppearance.MouseDownBackColor = Color.FromArgb(212, 228, 248);
        btn.BackColor = AppTheme.ButtonBg;
        btn.ForeColor = Color.FromArgb(20, 48, 86);
        btn.Font = AppTheme.FontBold;
        btn.Cursor = Cursors.Hand;
        if (!string.IsNullOrWhiteSpace(iconName))
        {
            btn.Image = AppAssets.LoadIcon(iconName, 15);
            btn.TextImageRelation = TextImageRelation.ImageBeforeText;
            btn.ImageAlign = ContentAlignment.MiddleLeft;
        }
    }
}

public static class DataGridViewHelper
{
    public sealed record GridColumnSpec(
        string HeaderText,
        int Width = 120,
        bool AutoFill = false,
        DataGridViewContentAlignment Alignment = DataGridViewContentAlignment.MiddleLeft,
        bool IsCheckColumn = false);

    public static void Configure(DataGridView grid, params GridColumnSpec[] columns)
    {
        grid.SuspendLayout();
        grid.AllowUserToAddRows = false;
        grid.AllowUserToDeleteRows = false;
        grid.AllowUserToResizeRows = false;
        grid.AllowUserToOrderColumns = false;
        grid.BackgroundColor = Color.White;
        grid.BorderStyle = BorderStyle.None;
        grid.CellBorderStyle = DataGridViewCellBorderStyle.Single;
        grid.ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle.None;
        grid.ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode.DisableResizing;
        grid.ColumnHeadersHeight = 28;
        grid.EnableHeadersVisualStyles = false;
        grid.GridColor = AppTheme.GridLine;
        grid.MultiSelect = false;
        grid.ReadOnly = true;
        grid.RowHeadersVisible = false;
        grid.RowTemplate.Height = 24;
        grid.SelectionMode = DataGridViewSelectionMode.FullRowSelect;
        grid.ShowCellToolTips = true;

        grid.DefaultCellStyle = new DataGridViewCellStyle
        {
            BackColor = Color.White,
            ForeColor = AppTheme.TextPrimary,
            Font = AppTheme.FontDefault,
            SelectionBackColor = AppTheme.GridSelectedRow,
            SelectionForeColor = AppTheme.TextPrimary,
            Padding = new Padding(4, 1, 4, 1)
        };
        grid.AlternatingRowsDefaultCellStyle = new DataGridViewCellStyle
        {
            BackColor = AppTheme.GridAltRow,
            ForeColor = AppTheme.TextPrimary,
            Font = AppTheme.FontDefault,
            SelectionBackColor = AppTheme.GridSelectedRow,
            SelectionForeColor = AppTheme.TextPrimary,
            Padding = new Padding(4, 1, 4, 1)
        };

        grid.Columns.Clear();
        for (int i = 0; i < columns.Length; i++)
        {
            var spec = columns[i];
            DataGridViewColumn col = spec.IsCheckColumn
                ? new DataGridViewCheckBoxColumn
                {
                    HeaderText = spec.HeaderText,
                    Width = spec.Width,
                    Resizable = DataGridViewTriState.False,
                    SortMode = DataGridViewColumnSortMode.NotSortable,
                    ThreeState = false
                }
                : new DataGridViewTextBoxColumn
                {
                    HeaderText = spec.HeaderText,
                    Width = spec.Width,
                    SortMode = DataGridViewColumnSortMode.NotSortable,
                    AutoSizeMode = spec.AutoFill ? DataGridViewAutoSizeColumnMode.Fill : DataGridViewAutoSizeColumnMode.None,
                    DefaultCellStyle = new DataGridViewCellStyle { Alignment = spec.Alignment }
                };

            if (spec.AutoFill && col is DataGridViewTextBoxColumn)
                col.MinimumWidth = Math.Max(80, spec.Width);
            grid.Columns.Add(col);
        }

        if (grid.Tag is not bool hooked || !hooked)
        {
            grid.Tag = true;
            grid.CellPainting += OnGridCellPainting;
            grid.CellClick += OnGridCellClick;
        }
        grid.ResumeLayout();
    }

    public static void EnableGroupedHeader(DataGridView grid, int firstCol, int secondCol, string groupTitle)
    {
        grid.ColumnHeadersHeight = 46;
        grid.CellPainting += (_, e) =>
        {
            if (e.RowIndex != -1 || e.Graphics == null) return;
            if (e.ColumnIndex != firstCol && e.ColumnIndex != secondCol) return;

            e.Handled = true;
            var g = e.Graphics;
            int topH = e.CellBounds.Height / 2;

            Rectangle firstBounds = e.ColumnIndex == firstCol
                ? e.CellBounds
                : new Rectangle(e.CellBounds.Left - grid.Columns[firstCol].Width, e.CellBounds.Top,
                    grid.Columns[firstCol].Width, e.CellBounds.Height);
            int totalW = grid.Columns[firstCol].Width + grid.Columns[secondCol].Width;
            var groupRect = new Rectangle(firstBounds.Left, e.CellBounds.Top, totalW, topH);

            using (var topBrush = new LinearGradientBrush(groupRect, AppTheme.GridHeaderTop, AppTheme.GridHeaderBottom, LinearGradientMode.Vertical))
                g.FillRectangle(topBrush, groupRect);
            using (var sepPen = new Pen(AppTheme.GridHeaderSep))
            {
                g.DrawLine(sepPen, groupRect.Left, groupRect.Bottom - 1, groupRect.Right - 1, groupRect.Bottom - 1);
                g.DrawLine(sepPen, groupRect.Right - 1, groupRect.Top, groupRect.Right - 1, groupRect.Bottom);
            }
            TextRenderer.DrawText(g, groupTitle, AppTheme.FontBold, groupRect, Color.White,
                TextFormatFlags.HorizontalCenter | TextFormatFlags.VerticalCenter | TextFormatFlags.EndEllipsis);

            var subRect = new Rectangle(e.CellBounds.Left, e.CellBounds.Top + topH, e.CellBounds.Width, e.CellBounds.Height - topH);
            using (var subBrush = new LinearGradientBrush(subRect, AppTheme.GridHeaderTop, AppTheme.GridHeaderBottom, LinearGradientMode.Vertical))
                g.FillRectangle(subBrush, subRect);
            using (var subSep = new Pen(AppTheme.GridHeaderSep))
                g.DrawLine(subSep, subRect.Right - 1, subRect.Top, subRect.Right - 1, subRect.Bottom - 1);
            using (var btmPen = new Pen(AppTheme.GridHeaderBottomLine))
                g.DrawLine(btmPen, subRect.Left, subRect.Bottom - 1, subRect.Right, subRect.Bottom - 1);

            string subText = grid.Columns[e.ColumnIndex].HeaderText ?? string.Empty;
            TextRenderer.DrawText(g, subText, AppTheme.FontBold, subRect, Color.White,
                TextFormatFlags.HorizontalCenter | TextFormatFlags.VerticalCenter | TextFormatFlags.EndEllipsis);
        };
    }

    public static void StyleReadOnlySubGrid(DataGridView grid, params GridColumnSpec[] columns)
    {
        Configure(grid, columns);
        grid.ColumnHeadersHeight = 25;
        grid.RowTemplate.Height = 22;
    }

    public static int AddRowWithTag(DataGridView grid, object? rowTag, params object?[] values)
    {
        int rowIdx = grid.Rows.Add(values);
        grid.Rows[rowIdx].Tag = rowTag;
        return rowIdx;
    }

    public static T? GetSelectedTag<T>(DataGridView grid)
    {
        foreach (DataGridViewRow row in grid.Rows)
        {
            if (grid.Columns.Count > 0 && grid.Columns[0] is DataGridViewCheckBoxColumn && row.Cells[0].Value is true)
            {
                if (row.Tag is T checkedTag)
                    return checkedTag;
            }
        }
        if (grid.CurrentRow?.Tag is T currentTag)
            return currentTag;
        if (grid.SelectedRows.Count > 0 && grid.SelectedRows[0].Tag is T selTag)
            return selTag;
        return default;
    }

    public static List<T> GetCheckedOrSelectedTags<T>(DataGridView grid)
    {
        var result = new List<T>();
        if (grid.Columns.Count > 0 && grid.Columns[0] is DataGridViewCheckBoxColumn)
        {
            foreach (DataGridViewRow row in grid.Rows)
            {
                if (row.Cells[0].Value is true && row.Tag is T tag)
                    result.Add(tag);
            }
        }
        if (result.Count == 0 && grid.CurrentRow?.Tag is T currentTag)
            result.Add(currentTag);
        return result;
    }

    private static void OnGridCellPainting(object? sender, DataGridViewCellPaintingEventArgs e)
    {
        if (sender is not DataGridView grid || e.Graphics == null) return;
        if (e.RowIndex != -1) return;

        e.Handled = true;
        var rect = e.CellBounds;
        if (rect.Width <= 0 || rect.Height <= 0) return;

        using (var brush = new LinearGradientBrush(rect, AppTheme.GridHeaderTop, AppTheme.GridHeaderBottom, LinearGradientMode.Vertical))
            e.Graphics.FillRectangle(brush, rect);

        using (var sepPen = new Pen(AppTheme.GridHeaderSep))
            e.Graphics.DrawLine(sepPen, rect.Right - 1, rect.Top + 1, rect.Right - 1, rect.Bottom - 2);

        using (var bottomPen = new Pen(AppTheme.GridHeaderBottomLine))
            e.Graphics.DrawLine(bottomPen, rect.Left, rect.Bottom - 1, rect.Right, rect.Bottom - 1);

        string headerText = e.ColumnIndex >= 0 ? (grid.Columns[e.ColumnIndex].HeaderText ?? string.Empty) : string.Empty;
        if (!string.IsNullOrEmpty(headerText))
        {
            TextRenderer.DrawText(e.Graphics, headerText, AppTheme.FontBold, rect, Color.White,
                TextFormatFlags.HorizontalCenter | TextFormatFlags.VerticalCenter | TextFormatFlags.EndEllipsis);
        }
    }

    private static void OnGridCellClick(object? sender, DataGridViewCellEventArgs e)
    {
        if (sender is not DataGridView grid) return;
        if (e.RowIndex < 0 || e.ColumnIndex != 0) return;
        if (grid.Columns[0] is not DataGridViewCheckBoxColumn) return;

        var cell = grid.Rows[e.RowIndex].Cells[0];
        bool current = cell.Value is true;
        cell.Value = !current;
        grid.InvalidateCell(cell);
    }
}
