<#
.SYNOPSIS
  Shows which tools are available. With -Install, installs missing ones with winget.
#>
param([switch]$Install)
. "$PSScriptRoot\_env.ps1"

$tools = @(
    @{ Name = 'gcc'; Use = 'gcc-* presets'; Winget = 'BrechtSanders.WinLibs.POSIX.UCRT' }
    @{ Name = 'cmake'; Use = 'build system (required)'; Winget = 'Kitware.CMake' }
    @{ Name = 'ninja'; Use = 'build system (required)'; Winget = 'Ninja-build.Ninja' }
    @{ Name = 'clang'; Use = 'clang-debug preset'; Winget = 'LLVM.LLVM' }
    @{ Name = 'clang-format'; Use = 'check.ps1'; Winget = 'LLVM.LLVM' }
    @{ Name = 'clang-tidy'; Use = 'check.ps1'; Winget = 'LLVM.LLVM' }
    @{ Name = 'gcov'; Use = 'coverage.ps1'; Winget = 'BrechtSanders.WinLibs.POSIX.UCRT' }
    @{ Name = 'gdb'; Use = 'debugging in VS Code'; Winget = 'BrechtSanders.WinLibs.POSIX.UCRT' }
)

$missing = @()
foreach ($tool in $tools) {
    $command = Get-Command $tool.Name -CommandType Application -ErrorAction SilentlyContinue |
        Select-Object -First 1
    if (-not $command) { $missing += $tool }
    [pscustomobject]@{
        Tool = $tool.Name
        UsedFor = $tool.Use
        Location = if ($command) { $command.Source } else { 'MISSING' }
    }
}

$vs = Get-CsfVisualStudio
[pscustomobject]@{
    Tool = 'cl (MSVC)'
    UsedFor = 'msvc-* presets, linking for clang'
    Location = if ($vs -and (Test-Path "$vs\VC\Auxiliary\Build\vcvars64.bat")) { $vs } else { 'MISSING' }
}

$sdk = Test-CsfWindowsSdk
[pscustomobject]@{
    Tool = 'Windows SDK'
    UsedFor = 'clang-debug and msvc-* presets'
    Location = if ($sdk) { "${env:ProgramFiles(x86)}\Windows Kits\10" } else { 'MISSING' }
}
if (-not $sdk) {
    $missing += @{ Name = 'Windows SDK'; Winget = 'Microsoft.WindowsSDK.10.0.22621' }
}

if ($missing -and $Install) {
    foreach ($id in ($missing | ForEach-Object { $_.Winget } | Select-Object -Unique)) {
        Invoke-CsfNative winget @('install', '--exact', '--id', $id)
    }
    Write-Host 'Open a new terminal so that PATH is refreshed.'
} elseif ($missing) {
    Write-Host 'Run tools\setup.ps1 -Install to install the missing tools with winget.'
}
