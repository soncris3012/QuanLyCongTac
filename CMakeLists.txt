cmake_minimum_required(VERSION 3.16)

project(QLYCONGTAC VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Tu dong ho tro ca Qt 6 va Qt 5, chi su dung module Widgets
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
    src/main.cpp
    src/models/DomainModels.h
    src/data/MockRepository.h
    src/data/MockRepository.cpp
    src/data/SeedPersonnel.cpp
    src/ui/Theme.h
    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
    src/ui/widgets/BannerHeader.h
    src/ui/widgets/BannerHeader.cpp
    src/ui/widgets/PaginationBar.h
    src/ui/widgets/PaginationBar.cpp
    src/ui/widgets/TableHelpers.h
    src/ui/widgets/TableHelpers.cpp
    src/ui/dialogs/KeHoachDialogs.h
    src/ui/dialogs/KeHoachDialogs.cpp
    src/ui/dialogs/NghiepVuDialogs.h
    src/ui/dialogs/NghiepVuDialogs.cpp
    src/ui/dialogs/HeThongDialogs.h
    src/ui/dialogs/HeThongDialogs.cpp
    src/ui/pages/KeHoachPages.h
    src/ui/pages/KeHoachPages.cpp
    src/ui/pages/PhanCongPages.h
    src/ui/pages/PhanCongPages.cpp
    src/ui/pages/HoSoDuyetPage.h
    src/ui/pages/HoSoDuyetPage.cpp
    src/ui/pages/BaoCaoPages.h
    src/ui/pages/BaoCaoPages.cpp
    src/ui/pages/DanhGiaPages.h
    src/ui/pages/DanhGiaPages.cpp
    src/ui/pages/ToChucPages.h
    src/ui/pages/ToChucPages.cpp
    src/ui/pages/QuanTriPages.h
    src/ui/pages/QuanTriPages.cpp
    resources/app.qrc
)

if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_add_executable(QLYCONGTAC
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    add_executable(QLYCONGTAC
        ${PROJECT_SOURCES}
    )
endif()

target_include_directories(QLYCONGTAC PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(QLYCONGTAC PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
)

if(MSVC)
    target_compile_options(QLYCONGTAC PRIVATE /utf-8 /W3)
else()
    target_compile_options(QLYCONGTAC PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(WIN32)
    set_target_properties(QLYCONGTAC PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_finalize_executable(QLYCONGTAC)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(TestRepository
        tests/TestRepository.cpp
        src/models/DomainModels.h
        src/data/MockRepository.h
        src/data/MockRepository.cpp
        src/data/SeedPersonnel.cpp
    )
    target_include_directories(TestRepository PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(TestRepository PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
    if(MSVC)
        target_compile_options(TestRepository PRIVATE /utf-8 /W3)
    else()
        target_compile_options(TestRepository PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME RepositoryInvariants COMMAND TestRepository)
endif()
