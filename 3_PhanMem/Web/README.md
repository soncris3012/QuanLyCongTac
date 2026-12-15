# Quản lý Công tác - Tiểu đoàn 1, Học viện Kỹ thuật Quân sự

Ứng dụng Desktop viết bằng **C++17 + Qt Widgets** (hỗ trợ tự động cả **Qt 6** và **Qt 5** qua CMake) phục vụ nghiệp vụ lập kế hoạch, điều phối công việc, phân công đơn vị/cá nhân, trình duyệt hồ sơ, báo cáo, đánh giá và quản trị nhân sự cho Tiểu đoàn 1.

## Kiến trúc mã nguồn

```text
├── CMakeLists.txt
├── resources/
│   ├── app.qrc
│   └── logo.png
├── src/
│   ├── main.cpp
│   ├── models/DomainModels.h       # Ánh xạ 1-1 cấu trúc 28 bảng dữ liệu
│   ├── data/
│   │   ├── MockRepository.h/.cpp   # Tầng dữ liệu & kiểm tra quy tắc nghiệp vụ
│   │   └── SeedPersonnel.cpp       # Cây đơn vị 3 tầng (37 đơn vị) & 401 học viên
│   └── ui/
│       ├── Theme.h                 # Bảng màu Fusion sáng & QSS tập trung
│       ├── MainWindow.h/.cpp       # Banner, MenuBar, Sidebar 7 nhóm, StatusBar
│       ├── widgets/                # BannerHeader, PaginationBar, TableHelpers
│       ├── dialogs/                # Hộp thoại nghiệp vụ theo từng phân hệ
│       └── pages/                  # Các màn hình độc lập theo 7 nhóm chức năng
└── tests/
    └── TestRepository.cpp          # Kiểm thử ràng buộc nghiệp vụ & lưu trữ
```

## Biên dịch & Chạy

### macOS (Apple Silicon / Intel)

```bash
cmake -B build -DCMAKE_PREFIX_PATH=/opt/homebrew/opt/qt
cmake --build build -j8
ctest --test-dir build --output-on-failure
./build/QLYCONGTAC
```

### Windows (Qt 5 / Qt 6 + CMake)

```powershell
cmake -B build -DCMAKE_PREFIX_PATH="C:\Qt\6.x.x\msvc2019_64"
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\QLYCONGTAC.exe
```
