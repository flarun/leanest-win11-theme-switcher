$ErrorActionPreference = "Stop"
$exe = Resolve-Path (Join-Path $PSScriptRoot "..\themetray.exe")
$path = "HKCU:\Software\Microsoft\Windows\CurrentVersion\Themes\Personalize"

$originalApps = (Get-ItemProperty -LiteralPath $path -Name AppsUseLightTheme -ErrorAction SilentlyContinue).AppsUseLightTheme
$originalSystem = (Get-ItemProperty -LiteralPath $path -Name SystemUsesLightTheme -ErrorAction SilentlyContinue).SystemUsesLightTheme
$tray = $null

function AssertTheme([int]$expected) {
    $apps = (Get-ItemProperty -LiteralPath $path -Name AppsUseLightTheme).AppsUseLightTheme
    $system = (Get-ItemProperty -LiteralPath $path -Name SystemUsesLightTheme).SystemUsesLightTheme
    if ($apps -ne $expected -or $system -ne $expected) {
        throw "Theme values are $apps/$system; expected $expected/$expected"
    }
}

try {
    (Start-Process -FilePath $exe -ArgumentList "/d" -Wait -PassThru).ExitCode | Out-Null
    Start-Sleep -Milliseconds 300
    if (-not (Test-Path $path)) { throw "Theme registry key was not created" }
    AssertTheme 0

    (Start-Process -FilePath $exe -ArgumentList "/l" -Wait -PassThru).ExitCode | Out-Null
    Start-Sleep -Milliseconds 300
    AssertTheme 1

    (Start-Process -FilePath $exe -ArgumentList "/t" -Wait -PassThru).ExitCode | Out-Null
    Start-Sleep -Milliseconds 300
    AssertTheme 0

    $tray = Start-Process -FilePath $exe -PassThru
    Start-Sleep -Seconds 3
    if ($tray.HasExited) { throw "Tray process exited" }

    $second = Start-Process -FilePath $exe -PassThru -Wait
    if ($second.ExitCode -ne 0) { throw "Second launch did not exit normally" }

    $process = Get-Process -Id $tray.Id
    $workingSet = [math]::Round($process.WorkingSet64 / 1MB, 2)
    $cpu = [math]::Round($process.TotalProcessorTime.TotalMilliseconds, 2)
    if ($process.WorkingSet64 -gt 2MB) { throw "Working set is $workingSet MB" }

    "Tray smoke: alive=yes, working set=$workingSet MB, CPU=$cpu ms"
}
finally {
    if ($null -ne $tray -and (Get-Process -Id $tray.Id -ErrorAction SilentlyContinue)) {
        Stop-Process -Id $tray.Id -Force
    }
    if ($null -ne $originalApps) {
        Set-ItemProperty -LiteralPath $path -Name AppsUseLightTheme -Value $originalApps -Type DWord
    }
    if ($null -ne $originalSystem) {
        Set-ItemProperty -LiteralPath $path -Name SystemUsesLightTheme -Value $originalSystem -Type DWord
    }
}
