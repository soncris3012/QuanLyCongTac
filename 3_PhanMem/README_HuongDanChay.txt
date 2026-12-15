================================================================================
HƯỚNG DẪN CÀI ĐẶT & CHẠY PHẦN MỀM QUẢN LÝ CÔNG TÁC - TIỂU ĐOÀN 1, HVKTQS
================================================================================

Thư mục 3_PhanMem đã đóng gói đầy đủ toàn bộ mã nguồn của cả 2 phiên bản:
  - 3_PhanMem/WinForms/ : Toàn bộ mã nguồn C# .NET 8 WinForms (kết nối SQL Server)
  - 3_PhanMem/Web/      : Toàn bộ mã nguồn Web ReactJS + SQL API + Firebase Firestore
  - GioiThieu_CongCu_Va_UngDungAI.docx / .pdf : Tài liệu giới thiệu công cụ & ứng dụng AI

--------------------------------------------------------------------------------
1. PHIÊN BẢN WEB (TRỰC TUYẾN & CHẠY CỤC BỘ)
--------------------------------------------------------------------------------
- Truy cập trực tiếp bản đang vận hành (đã kết nối Firebase Cloud Firestore):
    https://quanlycongtac.vercel.app

- Chạy cục bộ từ mã nguồn (3_PhanMem/Web/):
    cd 3_PhanMem/Web
    npm install
    cd web && npm install && cd ..
    npm run dev
  (Mở trình duyệt tại http://localhost:5173)

--------------------------------------------------------------------------------
2. PHIÊN BẢN DESKTOP C# WINFORMS (3_PhanMem/WinForms/)
--------------------------------------------------------------------------------
- Yêu cầu: Windows 10/11, .NET 8 SDK (hoặc Visual Studio 2022), MS SQL Server.
- Bước 1: Chạy file 2_FileSQL/QLKeHoachCongTac_Full.sql trên SSMS để khởi tạo
          CSDL QLKeHoachCongTac (28 bảng, 9 View, 8 Function, 22 Trigger, 55 SP).
- Bước 2: Mở 3_PhanMem/WinForms/QuanLyCongTac.sln bằng Visual Studio 2022
          và nhấn F5 (hoặc chạy lệnh: dotnet run --project QuanLyCongTac.csproj).

--------------------------------------------------------------------------------
3. TÀI KHOẢN ĐĂNG NHẬP MẪU (MẬT KHẨU MẶC ĐỊNH: 123456)
--------------------------------------------------------------------------------
  - Tiểu đoàn trưởng (toàn quyền Tiểu đoàn 1): tieudoan1
  - Phó Tiểu đoàn trưởng / Cán bộ kế hoạch   : canbo.d1
  - Đại đội trưởng các Đại đội               : daidoi157, daidoi158, daidoi159,
                                               daidoi160, daidoiclc

--------------------------------------------------------------------------------
4. KHO MÃ NGUỒN GITHUB
--------------------------------------------------------------------------------
  - Repository : https://github.com/soncris3012/QuanLyCongTac
  - Nhánh main : Gói nộp bài đầy đủ (1_BaoCao, 2_FileSQL, 3_PhanMem)
  - Nhánh winform : Mã nguồn phát triển phiên bản C# WinForms
  - Nhánh web     : Mã nguồn phát triển phiên bản Web ReactJS
