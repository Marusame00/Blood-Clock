@echo off
setlocal
cd /d "%~dp0"
if not defined WV2 set "WV2=%CD%\out\sdk\build\native"
if not exist "%WV2%\include\WebView2.h" (
    if not exist out mkdir out
    curl.exe -fsSL https://api.nuget.org/v3-flatcontainer/microsoft.web.webview2/1.0.2903.40/microsoft.web.webview2.1.0.2903.40.nupkg -o out\sdk.zip || exit /b 1
    powershell -NoProfile -Command "Expand-Archive out\sdk.zip out\sdk -Force" || exit /b 1
)
call npm ci --no-audit --no-fund || exit /b 1
node build.mjs || exit /b 1
rc /nologo /fo out\assets.res assets.rc || exit /b 1
cl /nologo /EHsc /std:c++17 /O2 /MT /DUNICODE /D_UNICODE /I"%WV2%\include" host.cpp /Foout\host.obj /Fe..\clock3d.exe out\assets.res "%WV2%\x64\WebView2LoaderStatic.lib" user32.lib ole32.lib shell32.lib gdi32.lib shlwapi.lib advapi32.lib version.lib oleaut32.lib /link /SUBSYSTEM:WINDOWS
