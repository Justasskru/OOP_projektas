cmake_minimum_required(VERSION 3.14...4.0)
project(ShopOOP CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Statinė biblioteka įdedama į DLL, todėl jos kodas turi būti PIC
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
# Iš DLL eksportuojamos tik shop_* funkcijos (SHOP_API)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)
# MSVC: C++ runtime įkompiliuojamas, kad DLL neprireiktų VC++ Redistributable
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

if(MSVC)
    add_compile_options(/utf-8)   # šaltiniai UTF-8
endif()

# ===== Bendra logika (prekės, užsakymai, nuolaidos, mokėjimai, SQLite) =====
file(GLOB_RECURSE CORE_SOURCES "src/*.cpp")
list(FILTER CORE_SOURCES EXCLUDE REGEX "/src/(main\\.cpp|CApi/)")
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

# ===== DLL C# WinForms programai (gui/ShopGui) =====
add_library(shop_native SHARED src/CApi/shop_api.cpp)
target_link_libraries(shop_native PRIVATE shop_core)
set_target_properties(shop_native PROPERTIES
    # Visada build/native/ (be Debug/Release poaplankio) - iš ten ją pasiima C# projektas
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/native$<0:>"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/native$<0:>")
