#common
$PROJECT = "Application"
$SRC_FOLDER = "src"
$BUILD_FOLDER = "build"
$EXE_FOLDER = "app"
$TARGET = "x64"
$TURBO_PATH   = "C:/libjpeg-turbo64"
$LIBS = @("ws2_32", "user32", "dxgi", "d3d11", "turbojpeg")

#msvc
$MSVC_FLAGS = @("/nologo", "/Zi", "/std:clatest")
$MVS_LOCATION = "C:/Program Files (x86)/Microsoft Visual Studio"
$WINDOWS_KIT = "C:/Program Files (x86)/Windows Kits/10"
$WINDOWS_KIT_VERSION = "10.0.26100.0"
$MSVC_INCLUDE_FOLDERS = @(
    "$WINDOWS_KIT_INCLUDE/ucrt",
    "$WINDOWS_KIT_INCLUDE/um",
    "$TURBO_PATH/include",
    "./include"
)
$MSVC_LIB_FOLDERS = @(
    "$WINDOWS_KIT/Lib/$WINDOWS_KIT_VERSION/um/x64",
    "$TURBO_PATH/lib"
)

#msys2
$MSYS_PATH = "C:/msys64/ucrt64/bin"
$MSYS_FLAGS = @("-std=c17", "-O2", "-g", "-Wall", "-Wextra")
$MSYS_INCLUDE_FOLDERS = @(
    "$TURBO_PATH/include",
    "./include"
)

$MSYS_LIB_FOLDERS = @("$TURBO_PATH/lib")
