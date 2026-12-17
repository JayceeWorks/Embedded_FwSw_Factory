<#
.SYNOPSIS
  Configures, builds and tests one preset, or all of them.
.EXAMPLE
  .\tools\build.ps1
  .\tools\build.ps1 -Preset msvc-debug -Clean
  .\tools\build.ps1 -Preset all
#>
param(
    [ValidateSet('gcc-debug', 'gcc-release', 'clang-debug', 'msvc-debug', 'msvc-asan', 'all')]
    [string]$Preset = 'gcc-debug',
    [switch]$Clean,
    [switch]$NoTest
)
. "$PSScriptRoot\_env.ps1"

$skipped = @()
$presets = @($Preset)
if ($Preset -eq 'all') {
    # gcc first: importing the MSVC environment changes PATH for the rest of the run.
    $presets = 'gcc-debug', 'gcc-release', 'clang-debug', 'msvc-debug', 'msvc-asan'
}

Push-Location $CsfRoot
try {
    foreach ($name in $presets) {
        Write-Host "== $name ==" -ForegroundColor Cyan
        if ($name -match '^(clang|msvc)') {
            try {
                Import-CsfMsvcEnvironment
            } catch {
                if ($Preset -ne 'all') { throw }
                Write-Warning "Skipped ${name}: $_"
                $skipped += $name
                continue
            }
        }
        if ($Clean -and (Test-Path "build\$name")) { Remove-Item -Recurse -Force "build\$name" }
        Invoke-CsfNative cmake @('--preset', $name)
        Invoke-CsfNative cmake @('--build', '--preset', $name)
        if (-not $NoTest) { Invoke-CsfNative ctest @('--preset', $name) }
    }
    if ($skipped) { Write-Warning "Not built or tested: $($skipped -join ', ')" }
} finally {
    Pop-Location
}
