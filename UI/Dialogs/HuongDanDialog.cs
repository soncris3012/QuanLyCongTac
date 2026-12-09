using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class HuongDanDialog : Form
{
    public HuongDanDialog()
    {
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Hướng dẫn nghiệp vụ", 600);
        ActionButtonFactory.StyleToolbarButton(btnClose);

        txtWorkflow.Text = string.Join(Environment.NewLine, [
            "QUY TRÌNH XỬ LÝ CÔNG TÁC TIỂU ĐOÀN 1",
            string.Empty,
            "Bước 1 — Lập kế hoạch & Công việc:",
            "  • Vào Kế hoạch -> Kế hoạch công tác để tạo kế hoạch hoặc trình hồ sơ lên cấp trên.",
            "  • Tạo Công việc thuộc kế hoạch (hoặc Công việc đột xuất / Sinh tự động từ Lịch định kỳ).",
            string.Empty,
            "Bước 2 — Phân công đơn vị & cá nhân:",
            "  • Chọn công việc -> Phân công đơn vị (giao 1 đơn vị Chủ trì trước, sau đó giao đơn vị Phối hợp).",
            "  • Tại Việc nhỏ & phân công cá nhân: chia nhỏ đầu việc theo đơn vị và gán quân nhân thực hiện.",
            string.Empty,
            "Bước 3 — Hồ sơ phê duyệt:",
            "  • Thực hiện các tác vụ Tiếp nhận, Chuyển cấp trên, Phê duyệt hoặc Từ chối theo tuyến đơn vị cha.",
            string.Empty,
            "Bước 4 — Báo cáo & Đánh giá:",
            "  • Báo cáo tập thể / cá nhân ghi nhận theo lần (bổ sung lần mới, giữ nguyên lịch sử các lần trước).",
            "  • Đánh giá kết quả theo chế độ Xác nhận hoặc Chất lượng (Xuất sắc, Giỏi, Khá, Đạt yêu cầu)."
        ]);

        txtRules.Text = string.Join(Environment.NewLine, [
            "CÁC RÀNG BUỘC KIỂM TRA HỆ THỐNG",
            string.Empty,
            "1. Thời gian hợp lệ: Bắt đầu phải nhỏ hơn Kết thúc cho Kế hoạch, Công việc, Việc nhỏ, Lịch bận và Lịch định kỳ.",
            "2. Đóng băng hồ sơ: Kế hoạch hoặc công việc đã lập hồ sơ đề xuất không cho phép chỉnh sửa hoặc xóa.",
            "3. Công việc đột xuất: Chỉ công việc loại Đột xuất mới được phép trình hồ sơ độc lập.",
            "4. Phân công đơn vị: Bắt buộc có 1 đơn vị Chủ trì trước khi thêm đơn vị Phối hợp và phải có nội dung phân việc.",
            "5. Xung đột lịch bận cá nhân:",
            "   • Trùng lịch bận Cứng: Chặn không cho phân công.",
            "   • Trùng lịch bận Mềm hoặc việc nhỏ khác: Hiện cảnh báo xác nhận trước khi lưu.",
            "6. Báo cáo & Đánh giá bổ sung:",
            "   • Không sửa hoặc xóa bản ghi lần cũ.",
            "   • Nếu Không hoàn thành / Vắng / Miễn phải nhập Lý do; chế độ Chất lượng khi hoàn thành phải chọn Mức đánh giá."
        ]);
    }
}
