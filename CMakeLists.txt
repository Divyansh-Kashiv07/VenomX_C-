# =============================================================================
# VenomX Snake Game — CMake Build Configuration
# =============================================================================
# This file tells CMake HOW to build our project. Think of it as a recipe:
#   1. It downloads raylib automatically (no manual install needed!)
#   2. It compiles all our .cpp files into one executable
#   3. It copies assets (sounds, fonts) next to the .exe so the game finds them
#   4. For Release builds, it optimizes and statically links everything
#
# HOW TO BUILD:
#   Debug:   cmake -S . -B build && cmake --build build
#   Release: cmake -S . -B build_release -DCMAKE_BUILD_TYPE=Release && cmake --build build_release
# =============================================================================

# We need CMake 3.14+ because that's when FetchContent was introduced
cmake_minimum_required(VERSION 3.14)

# FIX for CMake 4.x: raylib 5.0 uses an old cmake_minimum_required version
# that CMake 4.x rejects. This override tells CMake to allow it.
# Without this line, you'll get: "Compatibility with CMake < 3.5 has been removed"
if(CMAKE_VERSION VERSION_GREATER_EQUAL "4.0")
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
endif()

# Project name and version — this becomes the name of our .exe
project(VenomX VERSION 1.0 LANGUAGES CXX)

# We use C++17 for features like std::optional, structured bindings, etc.
# STANDARD_REQUIRED means the build FAILS if the compiler doesn't support C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# =============================================================================
# FETCH RAYLIB — Download and build raylib automatically
# =============================================================================
# FetchContent is a CMake module that downloads source code at configure time.
# This means the student doesn't need to install raylib manually — CMake
# downloads it, compiles it, and links it all in one go!
include(FetchContent)

# Tell raylib we don't want to build its examples or tests (saves compile time)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_TESTS OFF CACHE BOOL "" FORCE)

# IMPORTANT: Build raylib as a STATIC library (.a file, not .dll)
# This means raylib code gets baked INTO our .exe — no separate DLL needed!
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

# Declare where to get raylib from and which version
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        5.0       # Stable release — change to "master" for latest
    GIT_SHALLOW    TRUE       # Only download the latest commit (faster!)
)

# Actually download and make raylib available to our project
FetchContent_MakeAvailable(raylib)

# =============================================================================
# FIX for old MinGW (GCC 6.3.0): Auto-patch raudio.c at configure time
# =============================================================================
# PROBLEM: raylib's raudio.c includes <windows.h> which pulls in winuser.h.
#   winuser.h declares CloseWindow(HWND) and ShowCursor(BOOL), but raylib.h
#   already declared CloseWindow(void) and ShowCursor(void). In C (no overloads),
#   this causes a "conflicting types" compilation error.
#
# FIX: Use #define to rename the Windows versions before they're declared,
#   then #undef after so raylib's own names remain intact.
#
# WHY NOT just upgrade MinGW? This is a college project — students may not
#   have admin access or know how to change their compiler toolchain.
# =============================================================================
if(WIN32)
    set(_RAUDIO_FILE "${raylib_SOURCE_DIR}/src/raudio.c")
    file(READ "${_RAUDIO_FILE}" _RAUDIO_CONTENT)

    # Only patch if not already patched (idempotent — safe to reconfigure)
    string(FIND "${_RAUDIO_CONTENT}" "_win32_CloseWindow" _PATCH_APPLIED)
    if(_PATCH_APPLIED EQUAL -1)
        # Replace the bare #include <windows.h> with a rename-guarded version
        string(REPLACE
            "#include <windows.h>"
            "// [AUTO-PATCHED] Rename conflicting Windows API functions\n#define CloseWindow _win32_CloseWindow\n#define ShowCursor _win32_ShowCursor\n#include <windows.h>\n#undef CloseWindow\n#undef ShowCursor"
            _RAUDIO_CONTENT "${_RAUDIO_CONTENT}")
        file(WRITE "${_RAUDIO_FILE}" "${_RAUDIO_CONTENT}")
        message(STATUS "Patched raudio.c to fix CloseWindow/ShowCursor conflict with old MinGW")
    else()
        message(STATUS "raudio.c already patched — skipping")
    endif()
endif()

# =============================================================================
# COLLECT SOURCE FILES — Gather all .cpp files from /src
# =============================================================================
# GLOB_RECURSE finds all .cpp files in the src/ directory automatically.
# This way, when you add a new .cpp file, you don't need to edit CMakeLists.txt
file(GLOB_RECURSE SOURCES "${CMAKE_SOURCE_DIR}/src/*.cpp")

# =============================================================================
# CREATE THE EXECUTABLE
# =============================================================================
# This tells CMake: "compile all these source files into a program called VenomX"
add_executable(${PROJECT_NAME} ${SOURCES})

# Tell the compiler where to find our header files (.h files in /include)
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_SOURCE_DIR}/include")

# Link our program against raylib (connects raylib's functions to our code)
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# =============================================================================
# PLATFORM-SPECIFIC SETTINGS
# =============================================================================
# Different operating systems need different system libraries linked in.
# raylib handles most of this, but we add a few extras for safety.
if(WIN32)
    # On Windows, raylib needs these system libraries for graphics and audio
    target_link_libraries(${PROJECT_NAME} PRIVATE winmm)   # Windows multimedia (audio)

    # For Release builds on Windows with MinGW: hide the console window
    # The game is a graphical app — we don't want a black terminal popping up!
    if(CMAKE_BUILD_TYPE STREQUAL "Release" AND MINGW)
        target_link_options(${PROJECT_NAME} PRIVATE -mwindows)
    endif()
elseif(APPLE)
    # macOS needs these frameworks for windowing and graphics
    target_link_libraries(${PROJECT_NAME} PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
    )
elseif(UNIX)
    # Linux needs X11, OpenGL, and other system libraries
    target_link_libraries(${PROJECT_NAME} PRIVATE m pthread dl rt X11)
endif()

# =============================================================================
# MINGW STATIC LINKING (Fixes missing DLL errors on other PCs)
# =============================================================================
if(MINGW)
    # Static link the C++ runtime — this bakes libstdc++, libgcc, and others INTO
    # our .exe, so the user doesn't need MinGW installed to run the game!
    target_link_options(${PROJECT_NAME} PRIVATE
        -static
        -static-libgcc
        -static-libstdc++
    )
endif()

# =============================================================================
# RELEASE BUILD OPTIMIZATIONS
# =============================================================================
# When building for release (to share with others), we want:
#   - Fast code (compiler optimizations)
#   - Small exe (strip debug symbols)
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    # -O2 = Optimize for speed (good balance of speed vs compile time)
    target_compile_options(${PROJECT_NAME} PRIVATE -O2)

    if(MINGW)
        target_link_options(${PROJECT_NAME} PRIVATE
            -s                    # Strip symbols from the final .exe
        )
    endif()
endif()

# =============================================================================
# COPY ASSETS — Make sure sounds/fonts/images are next to the .exe
# =============================================================================
# After building, we copy the entire assets/ folder next to the .exe.
# This uses a POST_BUILD command — it runs automatically after compilation.
# The game looks for assets/ in the same directory as the .exe, so this is
# essential for the game to find its sounds, fonts, etc.
add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
    COMMENT "Copying assets folder next to the executable..."
)

# =============================================================================
# INSTALL STEP — Create a portable distribution folder
# =============================================================================
# Running `cmake --install build_release --prefix VenomX_Release` will create
# a neat folder with everything needed to run the game on any Windows PC.
install(TARGETS ${PROJECT_NAME} DESTINATION .)
install(DIRECTORY "${CMAKE_SOURCE_DIR}/assets" DESTINATION .)

# Install a simple README for the release folder
install(FILES "${CMAKE_SOURCE_DIR}/README.md" DESTINATION . OPTIONAL)
