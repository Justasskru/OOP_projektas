cmake_minimum_required(VERSION 3.14...4.0)
project(ShopOOP CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)   # šaltiniai UTF-8
    # /RTC1 (Debug numatytasis) nesuderinamas su /clr, kurio reikia WinForms langui
    string(REPLACE "/RTC1" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
endif()

# ===== Bendra logika (prekės, užsakymai, nuolaidos, mokėjimai, SQLite) =====
file(GLOB_RECURSE CORE_SOURCES "src/*.cpp")
list(FILTER CORE_SOURCES EXCLUDE REGEX "/src/(main\\.cpp|Gui/)")
add_library(shop_core STATIC ${CORE_SOURCES})
target_include_directories(shop_core PUBLIC src)

if(WIN32)
    # Windows 10/11 turi SQLite (winsqlite3), nieko papildomai diegti nereikia
    target_link_libraries(shop_core PUBLIC winsqlite3)
else()
    find_package(SQLite3 REQUIRED)
    # Naujesnis CMake vadina taikinį SQLite3::SQLite3, senesnis - SQLite::SQLite3
    if(TARGET SQLite3::SQLite3)
        target_link_libraries(shop_core PUBLIC SQLite3::SQLite3)
    else()
        target_link_libraries(shop_core PUBLIC SQLite::SQLite3)
    endif()
endif()

# ===== Konsolinė programa =====
add_executable(shop src/main.cpp)
target_link_libraries(shop PRIVATE shop_core)

# ===== WinForms langas (C++/CLI, tik Windows + Visual Studio) =====
if(MSVC AND CMAKE_GENERATOR MATCHES "Visual Studio")
    add_executable(shop_gui WIN32 src/Gui/GuiMain.cpp src/Gui/MainForm.h)
    target_link_libraries(shop_gui PRIVATE shop_core)
    set_target_properties(shop_gui PROPERTIES
        COMMON_LANGUAGE_RUNTIME ""                      # /clr
        CXX_STANDARD 14                                 # /clr + .NET Framework
        VS_DOTNET_TARGET_FRAMEWORK_VERSION "v4.7.2"
        VS_DOTNET_REFERENCES "System;System.Drawing;System.Windows.Forms"
        VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")
    target_link_options(shop_gui PRIVATE /ENTRY:main)
endif()
