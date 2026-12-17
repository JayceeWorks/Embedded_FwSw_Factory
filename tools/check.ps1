<#
.SYNOPSIS
  Checks formatting (clang-format) and runs static analysis (clang-tidy).
.PARAMETER Fix
  Reformats the sources instead of only checking them.
#>
param([switch]$Fix)
. "$PSScriptRoot\_env.ps1"

Push-Location $CsfRoot
try {
    $sources = Get-CsfSources
    if ($Fix) {
        Invoke-CsfNative clang-format (@('-i') + $sources)
    } else {
        Invoke-CsfNative clang-format (@('--dry-run', '--Werror') + $sources)
    }
    Write-Host 'clang-format: ok'

    # clang-tidy reads the compile commands of the gcc build, so it must also use gcc's target and
    # headers. The bundled clang would otherwise look for the Windows SDK.
    Invoke-CsfNative cmake @('--preset', 'gcc-debug')
    $gccRoot = Split-Path -Parent (Split-Path -Parent (Get-Command gcc).Source)
    $target = if ((gcc -dumpmachine) -match '^x86_64') { 'x86_64-w64-mingw32' } else { 'i686-w64-mingw32' }
    $extra = @("--extra-arg=--target=$target")
    foreach ($dir in "$gccRoot\include", "$gccRoot\$target\include") {
        if (Test-Path "$dir\stdio.h") { $extra += "--extra-arg=-isystem$dir" }
    }
    $units = $sources | Where-Object { $_ -like '*.c' }
    Invoke-CsfNative clang-tidy (@('--quiet', '-p', 'build/gcc-debug') + $extra + $units)
    Write-Host 'clang-tidy: ok'
} finally {
    Pop-Location
}
