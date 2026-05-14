. .\compile_config.ps1

$vswhere = "$MVS_LOCATION/Installer/vswhere.exe"

$vsPath = & $vswhere -latest -products * `
    -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
    -property installationPath

if(-not $vsPath) {
    throw "MSVC introuvable"
}

switch($TARGET) {
    "x64"   { $Arch = "amd64" }
    "x86"   { $Arch = "x86" }
    "arm64" { $Arch = "arm64" }
}

Import-Module "$vsPath\Common7\Tools\Microsoft.VisualStudio.DevShell.dll"

Enter-VsDevShell -VsInstallPath $vsPath -Arch $Arch -SkipAutomaticLocation

$EXE_FOLDER   = "$EXE_FOLDER/msvc/$TARGET"
$BUILD_FOLDER = "$BUILD_FOLDER/msvc/$TARGET"
$OUTPUT = "$EXE_FOLDER/$PROJECT.exe"

$SOURCES = (Get-ChildItem -Path "$SRC_FOLDER" -Filter *.c -Recurse | Select-Object -ExpandProperty FullName)

New-Item -ItemType Directory -Force $EXE_FOLDER   | Out-Null
New-Item -ItemType Directory -Force $BUILD_FOLDER | Out-Null

$clArgs = $MSVC_FLAGS `
    + $SOURCES `
    + @("/Fo$BUILD_FOLDER/", "/Fd$BUILD_FOLDER/") `
    + $MSVC_INCLUDE_FOLDERS.ForEach({ "/I$_" }) `
    + @("/link", "/INCREMENTAL:NO") `
    + $MSVC_LIB_FOLDERS.ForEach({ "/LIBPATH:$_" }) `
    + $LIBS.ForEach({"$_.lib"}) `
    + @("/out:$OUTPUT")

Write-Host @clArgs
& cl.exe @clArgs
return
