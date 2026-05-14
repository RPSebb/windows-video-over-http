. .\compile_config.ps1

if(-not $env:PATH.Contains($MSYS_PATH)) {
    $env:PATH = "$MSYS_PATH;" + $env:PATH
}
Write-Host "Environnement MSYS2 UCRT64 chargé." -ForegroundColor Cyan

$EXE_FOLDER   = "$EXE_FOLDER/msys2"
$OUTPUT       = "$EXE_FOLDER/$PROJECT.exe"

$CC = "$MSYS_PATH/gcc.exe"

$SOURCES = (Get-ChildItem -Path "$SRC_FOLDER" -Filter *.c -Recurse | Select-Object -ExpandProperty FullName)

New-Item -ItemType Directory -Force $EXE_FOLDER | Out-Null

$gccArgs = $MSYS_FLAGS + $SOURCES + $MSYS_INCLUDE_FOLDERS.ForEach({"-I$_"}) + $MSYS_LIB_FOLDERS.ForEach({"-L$_"}) + $LIBS.ForEach({"-l$_"}) + @("-o", $OUTPUT)

Write-Host "Compiling with MSYS2 GCC..."
Write-Host @gccArgs

& $CC @gccArgs

if($LASTEXITCODE -eq 0) {
    Write-Host "`n[OK] Exécutable généré avec succès !" -ForegroundColor Green
}
else {
    Write-Host "`n[ERREUR] Le compilateur a rencontré des problèmes." -ForegroundColor Red
    exit $LASTEXITCODE
}
