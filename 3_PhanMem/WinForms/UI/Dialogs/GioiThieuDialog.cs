using QuanLyCongTac.Resources;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class GioiThieuDialog : Form
{
    public GioiThieuDialog()
    {
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Giới thiệu phần mềm", 470);
        picLogo.Image = AppAssets.LoadLogo(52);
        ActionButtonFactory.StyleToolbarButton(btnClose);
        txtBody.Text = string.Join(Environment.NewLine, [
            "Phần mềm: Quản lý công tác - Tiểu đoàn 1, Học viện Kỹ thuật Quân sự",
            "Phân hệ giao diện: Windows Forms (.NET 8 C#)",
            string.Empty,
            "Các nhóm chức năng chính:",
            "1. Kế hoạch: Lập kế hoạch công tác, quản lý công việc, mẫu công việc và lịch định kỳ.",
            "2. Phân công: Phân công đơn vị (Chủ trì / Phối hợp), chia việc nhỏ cá nhân và kiểm tra xung đột lịch bận.",
            "3. Hồ sơ duyệt: Trình, tiếp nhận, chuyển cấp trên, phê duyệt hoặc từ chối hồ sơ đề xuất.",
            "4. Báo cáo & Đánh giá: Nộp báo cáo tập thể/cá nhân, ghi nhận quân số thực tế, đánh giá theo chế độ Xác nhận hoặc Chất lượng.",
            "5. Tổ chức & Quản trị: Quản lý cây đơn vị 3 cấp, quân nhân, phân quyền phạm vi đơn vị, nhật ký thao tác và sao lưu."
        ]);
    }
}
