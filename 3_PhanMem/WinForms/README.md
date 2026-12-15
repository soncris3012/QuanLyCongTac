# QUẢN LÝ CÔNG TÁC — TIỂU ĐOÀN 1, HỌC VIỆN KỸ THUẬT QUÂN SỰ (WinForms C#)

Phiên bản **Windows Forms (.NET 8 C#)** trên nhánh `winform`, đồng bộ 100% giao diện, bố cục, màu sắc, dữ liệu mẫu và ràng buộc nghiệp vụ từ lược đồ `DB QLYCONGTAC.sql`.

## Yêu cầu môi trường
- **Windows:** Visual Studio 2022 (hoặc .NET 8 SDK Desktop Runtime).
- **Kiểm tra biên dịch đa nền tảng:** hỗ trợ build qua `<EnableWindowsTargeting>true</EnableWindowsTargeting>` bằng `.NET 8 SDK`.

## Biên dịch & chạy ứng dụng
```bash
dotnet build QuanLyCongTac.sln -c Release
dotnet run --project QuanLyCongTac.csproj
```

Mở trực tiếp [QuanLyCongTac.sln](QuanLyCongTac.sln) bằng **Visual Studio 2022** trên Windows để chỉnh sửa từng Form/UserControl/Dialog (`*.Designer.cs` + `*.cs`) trực quan trong WinForms Designer.

## Cấu trúc mã nguồn
- [Models/DomainModels.cs](Models/DomainModels.cs): Toàn bộ lớp thực thể ánh xạ 1-1 với các bảng CSDL.
- [Data/SeedPersonnel.cs](Data/SeedPersonnel.cs) & [Data/MockRepository.cs](Data/MockRepository.cs): Dữ liệu mẫu Tiểu đoàn 1 (37 đơn vị 3 cấp, 408 quân nhân) và toàn bộ quy tắc nghiệp vụ/Stored Procedures.
- [UI/Theme/AppTheme.cs](UI/Theme/AppTheme.cs) & [UI/Controls/BufferedControls.cs](UI/Controls/BufferedControls.cs): Bảng màu, font chữ, `ToolStripRenderer` cho thanh menu/trạng thái, `StyledSidebarTreeView`, `DataGridViewHelper` và [PaginationBar](UI/Controls/PaginationBar.cs).
- `UI/Forms/` ([MainForm.cs](UI/Forms/MainForm.cs)): Khung banner 64px, menu xanh cobalt, cây điều hướng 7 nhóm / 18 màn hình, thanh trạng thái đỏ thẫm.
- `UI/Pages/`: Đầy đủ 18 màn hình (`*.Designer.cs` + `*.cs`) cho 7 phân hệ: Kế hoạch, Phân công, Hồ sơ duyệt, Báo cáo, Đánh giá, Tổ chức, Quản trị.
- `UI/Dialogs/`: Đầy đủ 26 hộp thoại nghiệp vụ (`*.Designer.cs` + `*.cs`) gồm Đăng nhập, Lập kế hoạch, Công việc, Mẫu, Sinh lịch định kỳ, Phân công đơn vị/cá nhân kiểm tra xung đột lịch bận, Xử lý hồ sơ 4 bước, Báo cáo/Đánh giá bổ sung theo lần, Quản lý tổ chức & phân quyền.
