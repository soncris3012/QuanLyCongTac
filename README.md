# HỆ THỐNG QUẢN LÝ CÔNG TÁC — TIỂU ĐOÀN 1, HỌC VIỆN KỸ THUẬT QUÂN SỰ

Kho lưu trữ sản phẩm nộp bài học phần **Thực tập Cơ sở dữ liệu** (Viện CNTT&TT — Bộ môn HTTT).

## Cấu trúc 03 sản phẩm nộp bài

1. **Báo cáo (`1_BaoCao/`)**
   - 6 báo cáo thực hành riêng từng tuần (`Tuan1` → `Tuan6`, `.docx`) theo đúng mẫu Viện CNTT&TT — Bộ môn HTTT.
   - Bản tổng hợp cả 6 tuần: `TongHop_BaoCao_6Tuan_ThucTapCSDL.docx` và `.pdf`.
   - Tài liệu mô tả chức năng phần mềm: `MoTaChucNang_QuanLyCongTac_TieuDoan1.docx` và `.pdf`.

2. **File `*.sql` (`2_FileSQL/`)**
   - `QLKeHoachCongTac_Full.sql`: File gộp 1-click chạy trên SSMS (khởi tạo CSDL `QLKeHoachCongTac`, 28 bảng, 5 View, 1 Function, 19 Trigger, 13 Stored Procedures và dữ liệu mẫu).
   - `DB_QLYCONGTAC.sql` & `SeedWorkflow.sql`: 2 tệp tách riêng lược đồ và dữ liệu nghiệp vụ mẫu.

3. **Phần mềm, giới thiệu công cụ & ứng dụng AI (`3_PhanMem/`)**
   - `GioiThieu_CongCu_Va_UngDungAI.docx` & `.pdf`: Giới thiệu các công cụ, công nghệ và trình bày minh bạch phạm vi/cách sử dụng AI.
   - `README_HuongDanChay.txt`: Hướng dẫn chạy nhanh và danh sách tài khoản kiểm thử.
   - **Phiên bản Web trực tuyến (ReactJS + Firebase Firestore):** https://quanlycongtac.vercel.app (mã nguồn tại nhánh [`web`](https://github.com/soncris3012/QuanLyCongTac/tree/web)).
   - **Phiên bản Desktop (C# WinForms .NET 8 + MS SQL Server):** mã nguồn tại nhánh [`winform`](https://github.com/soncris3012/QuanLyCongTac/tree/winform).

## Tài khoản kiểm thử (Mật khẩu chung: `123456`)
- **Tiểu đoàn trưởng (toàn quyền Tiểu đoàn + duyệt hồ sơ):** `tieudoan1`
- **Phó Tiểu đoàn trưởng / Cán bộ kế hoạch:** `canbo.d1`
- **Chỉ huy Đại đội (phạm vi từng Đại đội + các Lớp):** `daidoi157`, `daidoi158`, `daidoi159`, `daidoi160`, `daidoiclc`
