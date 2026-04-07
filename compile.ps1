$PROJECT      = "application"
$SRC_FOLDER   = "src"
$EXE_FOLDER   = "app"
$BUILD_FOLDER = "build"
$TURBO_PATH   = "C:/libjpeg-turbo64"
$OUTPUT = "$EXE_FOLDER/$PROJECT.exe"

$WINDOWS_KIT = "C:/Program Files (x86)/Windows Kits/10"
$WINDOWS_KIT_VERSION = "10.0.26100.0"
$WINDOWS_KIT_INCLUDE = "$WINDOWS_KIT/Include/$WINDOWS_KIT_VERSION"

$INCLUDE_FOLDERS = @(
    "$WINDOWS_KIT_INCLUDE/ucrt",
    "$WINDOWS_KIT_INCLUDE/um",
    "$TURBO_PATH/include",
    "./include"
)

$LIB_FOLDERS = @(
    "$WINDOWS_KIT/Lib/$WINDOWS_KIT_VERSION/um/x64",
    "$TURBO_PATH/lib"
)
$LIBS = @("ws2_32.lib", "user32.lib", "dxgi.lib", "d3d11.lib", "turbojpeg.lib")
$SOURCES = (Get-ChildItem -Path "$SRC_FOLDER" -Filter *.c -Recurse | Select-Object -ExpandProperty FullName)

New-Item -ItemType Directory -Force $EXE_FOLDER   | Out-Null
New-Item -ItemType Directory -Force $BUILD_FOLDER | Out-Null

$clArgs = @("/nologo", "/Zi", "/std:clatest") `
    + $SOURCES `
    + @("/Fo$BUILD_FOLDER/", "/Fd$BUILD_FOLDER/") `
    + $INCLUDE_FOLDERS.ForEach({ "/I"; "$_" }) `
    + @("/link", "/INCREMENTAL:NO") `
    + $LIB_FOLDERS.ForEach({ "/LIBPATH:$_" }) `
    + $LIBS `
    + @("/out:$OUTPUT")

Write-Host @clArgs
& cl.exe @clArgs
return
