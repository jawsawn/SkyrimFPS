# Builds dist\dinput8.dll and the test programs. Usage: powershell -ExecutionPolicy Bypass -File build.ps1
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { throw 'Visual C++ build tools not found' }
New-Item -ItemType Directory -Force build, dist, build\live | Out-Null
$cl = 'cl /nologo /std:c++17 /O2 /MT /W4 /EHsc /GS /Fobuild\ /Fdbuild\'
$steps = @(
    "$cl /LD src\SkyrimFPS.cpp /Fe:build\dinput8.dll /link /DEF:src\SkyrimFPS.def /IMPLIB:build\dinput8.lib user32.lib version.lib",
    "ml64 /nologo /c /Fobuild\fakegame_asm.obj test\fakegame_asm.asm",
    "$cl test\image_test.cpp /Fe:build\image_test.exe /link user32.lib version.lib",
    "$cl test\fakegame.cpp build\fakegame_asm.obj /Fe:build\live\SkyrimSE.exe /link build\dinput8.lib d3d11.lib dxguid.lib user32.lib"
)
$bat = "@echo off`r`ncall `"$vs\VC\Auxiliary\Build\vcvars64.bat`" >nul || exit /b 1`r`n" + (($steps | ForEach-Object { "$_ || exit /b 1" }) -join "`r`n")
Set-Content build\build.bat $bat -Encoding ascii
& cmd /c build\build.bat
if ($LASTEXITCODE) { throw 'Build failed' }
Copy-Item build\dinput8.dll dist\ -Force
Write-Output 'Built dist\dinput8.dll'
