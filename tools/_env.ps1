# Dot-sourced by the other scripts. Finds the toolchain and puts it on PATH for this process only.
$ErrorActionPreference = 'Stop'
$CsfRoot = Split-Path -Parent $PSScriptRoot

function Test-CsfTool([string]$Name) {
    [bool](Get-Command $Name -CommandType Application -ErrorAction SilentlyContinue)
}

function Add-CsfPath([string]$Dir) {
    if ((Test-Path $Dir) -and (($env:PATH -split ';') -notcontains $Dir)) {
        $env:PATH = "$env:PATH;$Dir"
    }
}

function Get-CsfVisualStudio {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (Test-Path $vswhere) {
        & $vswhere -latest -products * -property installationPath | Select-Object -First 1
    }
}

function Initialize-CsfTools {
    $vs = Get-CsfVisualStudio
    if ($vs) {
        $cmakeRoot = "$vs\Common7\IDE\CommonExtensions\Microsoft\CMake"
        if (-not (Test-CsfTool cmake)) { Add-CsfPath "$cmakeRoot\CMake\bin" }
        if (-not (Test-CsfTool ninja)) { Add-CsfPath "$cmakeRoot\Ninja" }
        if (-not (Test-CsfTool clang-tidy)) { Add-CsfPath "$vs\VC\Tools\Llvm\x64\bin" }
    }
    if (-not (Test-CsfTool clang-tidy)) { Add-CsfPath "$env:ProgramFiles\LLVM\bin" }
    if (-not (Test-CsfTool cmake)) { Add-CsfPath "$env:ProgramFiles\CMake\bin" }
    foreach ($dir in 'C:\msys64\ucrt64\bin', 'C:\msys64\mingw64\bin', 'C:\MinGW\bin') {
        if (-not (Test-CsfTool gcc)) { Add-CsfPath $dir }
    }
}

# Visual Studio can be installed without the Windows SDK, but then nothing compiles or links.
function Test-CsfWindowsSdk {
    Test-Path "${env:ProgramFiles(x86)}\Windows Kits\10\Lib\*\um\x64\kernel32.lib"
}

# cl, and clang when it targets MSVC, need the Visual Studio developer environment.
function Import-CsfMsvcEnvironment {
    if ($env:VSCMD_VER) { return }
    $vs = Get-CsfVisualStudio
    $vcvars = "$vs\VC\Auxiliary\Build\vcvars64.bat"
    if (-not $vs -or -not (Test-Path $vcvars)) {
        throw 'Visual Studio with the "Desktop development with C++" workload was not found.'
    }
    if (-not (Test-CsfWindowsSdk)) {
        throw 'The Windows SDK is missing. Run tools\setup.ps1 for details; the gcc-* presets do not need it.'
    }
    cmd /c "`"$vcvars`" >nul 2>&1 && set" | ForEach-Object {
        if ($_ -match '^([^=]+)=(.*)$') { Set-Item -Path "env:$($Matches[1])" -Value $Matches[2] }
    }
    if (-not $env:VSCMD_VER) { throw "vcvars64.bat failed: $vcvars" }
}

# Runs a native program and stops the script if it fails.
function Invoke-CsfNative([string]$Program, [string[]]$Arguments) {
    & $Program @Arguments
    if ($LASTEXITCODE -ne 0) { throw "$Program failed with exit code $LASTEXITCODE" }
}

function Get-CsfSources {
    Get-ChildItem "$CsfRoot\utils", "$CsfRoot\patterns", "$CsfRoot\tests" -Recurse -Include *.c, *.h |
        ForEach-Object { $_.FullName }
}

Initialize-CsfTools
