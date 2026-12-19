# Runs the stand-in game with and without the DLL. Each part uses its own folder, so parts can run
# at the same time: limits (timing, ~25 s), stats (the 30 s log line), unknown (fail-safe).
param([ValidateSet('limits', 'stats', 'unknown')][string]$Part = 'limits')
$ErrorActionPreference = 'Stop'
$build = Join-Path $PSScriptRoot '..\build'
$dir = Join-Path $build "test_$Part"
New-Item -ItemType Directory -Force $dir | Out-Null
Remove-Item "$dir\dinput8.dll", "$dir\SkyrimFPS.ini", "$dir\SkyrimFPS.log" -ErrorAction SilentlyContinue
Copy-Item "$build\live\SkyrimSE.exe" $dir -Force
Push-Location $dir
try {
    switch ($Part) {
        'limits' {
            "no DLL:         " + (& .\SkyrimSE.exe 3)
            Copy-Item "$build\dinput8.dll" .
            "DLL, no ini:    " + (& .\SkyrimSE.exe 3)
            foreach ($f in 60, 120, 144, 0) {
                Set-Content SkyrimFPS.ini "[SkyrimFPS]`r`nFPSLimit=$f`r`nVSync=0"
                "FPSLimit=$($f.ToString().PadRight(5))  " + (& .\SkyrimSE.exe 3)
            }
        }
        'stats' {
            Copy-Item "$build\dinput8.dll", "$build\..\dist\SkyrimFPS.ini" .
            "shipped ini:    " + (& .\SkyrimSE.exe 31)
            Get-Content SkyrimFPS.log
        }
        'unknown' {
            # Rename the setting inside this copy of the stand-in so the DLL cannot find it.
            Copy-Item "$build\dinput8.dll" .
            $b = [IO.File]::ReadAllBytes("$dir\SkyrimSE.exe")
            $b[[Text.Encoding]::GetEncoding(28591).GetString($b).IndexOf('fMaxTime:HAVOK')] = 0x78
            [IO.File]::WriteAllBytes("$dir\SkyrimSE.exe", $b)
            "unknown game:   " + (& .\SkyrimSE.exe 3)
            Get-Content SkyrimFPS.log
        }
    }
} finally { Pop-Location }
