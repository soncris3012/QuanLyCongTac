using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Controls;
using QuanLyCongTac.UI.Dialogs;
using GridCol = QuanLyCongTac.UI.Controls.DataGridViewHelper.GridColumnSpec;

namespace QuanLyCongTac.UI.Pages;

public partial class DanhMucPage : UserControl, IAppPage
{
    public DanhMucPage()
    {
        InitializeComponent();
        btnAdd.Height = 26;
        btnAdd.AutoSize = true;
        btnAdd.MinimumSize = new Size(105, 26);
        btnAdd.Padding = new Padding(6, 0, 8, 0);
        ActionButtonFactory.StyleToolbarButton(btnAdd, "add");

        DataGridViewHelper.Configure(gridCapBac,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã cấp bậc", 110, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Tên cấp bậc quân hàm", 300, true));

        DataGridViewHelper.Configure(gridChucVu,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã chức vụ", 110, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Tên chức vụ", 300, true));

        DataGridViewHelper.Configure(gridMuc,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã mức", 110, false, DataGridViewContentAlignment.MiddleCenter),
            new GridCol("Tên mức đánh giá", 300, true));

        DataGridViewHelper.Configure(gridChucNang,
            new GridCol(string.Empty, 32, false, DataGridViewContentAlignment.MiddleCenter, true),
            new GridCol("Mã chức năng", 140),
            new GridCol("Tên chức năng hệ thống", 320, true));

        RefreshData();
    }

    public void RefreshData() => RefreshActiveTab();

    private void UpdateTabAndPagination()
    {
        pagination.ResetToFirstPage();
        RefreshActiveTab();
    }

    private void RefreshActiveTab()
    {
        var repo = MockRepository.Instance;
        btnAdd.Enabled = tabs.SelectedIndex is >= 0 and <= 2;

        switch (tabs.SelectedIndex)
        {
            case 0:
            {
                var page = pagination.Slice(repo.CapBacs);
                gridCapBac.Rows.Clear();
                foreach (var x in page)
                    DataGridViewHelper.AddRowWithTag(gridCapBac, x.MaCapBac, false, $"CB-{x.MaCapBac:D2}", x.TenCapBac);
                break;
            }
            case 1:
            {
                var page = pagination.Slice(repo.ChucVus);
                gridChucVu.Rows.Clear();
                foreach (var x in page)
                    DataGridViewHelper.AddRowWithTag(gridChucVu, x.MaChucVu, false, $"CVU-{x.MaChucVu:D2}", x.TenChucVu);
                break;
            }
            case 2:
            {
                var page = pagination.Slice(repo.MucDanhGias);
                gridMuc.Rows.Clear();
                foreach (var x in page)
                    DataGridViewHelper.AddRowWithTag(gridMuc, x.MaMuc, false, $"MDG-{x.MaMuc:D2}", x.TenMuc);
                break;
            }
            case 3:
            {
                var page = pagination.Slice(repo.ChucNangs);
                gridChucNang.Rows.Clear();
                foreach (var x in page)
                    DataGridViewHelper.AddRowWithTag(gridChucNang, x.MaChucNang, false, x.MaChucNang, x.TenChucNang);
                break;
            }
        }
    }

    private void OnAddClick(object? sender, EventArgs e)
    {
        string promptLabel = tabs.SelectedIndex switch
        {
            0 => "Nhập tên cấp bậc mới:",
            1 => "Nhập tên chức vụ mới:",
            2 => "Nhập tên mức đánh giá mới:",
            _ => string.Empty
        };
        if (string.IsNullOrEmpty(promptLabel)) return;

        string? value = ShowTextPrompt(tabs.SelectedTab?.Text ?? "Thêm danh mục", promptLabel);
        if (string.IsNullOrWhiteSpace(value)) return;

        var res = tabs.SelectedIndex switch
        {
            0 => MockRepository.Instance.ThemCapBac(value.Trim()),
            1 => MockRepository.Instance.ThemChucVu(value.Trim()),
            2 => MockRepository.Instance.ThemMucDanhGia(value.Trim()),
            _ => Models.OpResult.Fail("Không hỗ trợ thêm chức năng tại đây.")
        };

        if (!res.Ok) DialogUiHelper.ShowResultError(this, res);
        else RefreshActiveTab();
    }

    private string? ShowTextPrompt(string title, string label)
    {
        using var form = new Form();
        DialogUiHelper.StyleDialog(form, title, 400);
        form.ClientSize = new Size(390, 118);

        var lbl = new Label { Location = new Point(14, 14), Size = new Size(360, 20), Text = label };
        var txt = new TextBox { Location = new Point(14, 40), Size = new Size(360, 24) };
        var btnOk = DialogUiHelper.CreateSaveButton("Thêm");
        btnOk.Location = new Point(196, 76);
        btnOk.Size = new Size(86, 26);
        btnOk.Click += (_, _) => { form.DialogResult = DialogResult.OK; form.Close(); };

        var btnClose = DialogUiHelper.CreateCancelButton("Hủy");
        btnClose.Location = new Point(290, 76);
        btnClose.Size = new Size(84, 26);
        btnClose.DialogResult = DialogResult.Cancel;

        form.Controls.AddRange([lbl, txt, btnOk, btnClose]);
        form.AcceptButton = btnOk;
        form.CancelButton = btnClose;
        return form.ShowDialog(this) == DialogResult.OK ? txt.Text : null;
    }
}
