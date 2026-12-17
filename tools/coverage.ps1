<#
.SYNOPSIS
  Builds with coverage, runs the tests and prints line coverage for each library source file.
#>
param([ValidateRange(0, 100)][double]$Minimum = 0)
. "$PSScriptRoot\_env.ps1"

Push-Location $CsfRoot
try {
    Invoke-CsfNative cmake @('--preset', 'gcc-coverage')
    # Counters accumulate over runs, so start from zero.
    Get-ChildItem build\gcc-coverage -Recurse -Filter *.gcda | Remove-Item
    Invoke-CsfNative cmake @('--build', '--preset', 'gcc-coverage')
    Invoke-CsfNative ctest @('--preset', 'gcc-coverage')

    $covered = 0.0
    $total = 0
    $dirs = 'build\gcc-coverage\CMakeFiles\csf_utils.dir', 'build\gcc-coverage\CMakeFiles\csf_patterns.dir'
    $rows = foreach ($notes in Get-ChildItem $dirs -Recurse -Filter *.gcno) {
        $text = (& gcov -n $notes.FullName) -join "`n"
        $source = $notes.Name -replace '\.gcno$', ''
        $pattern = "File '[^']*" + [regex]::Escape($source) + "'\s+Lines executed:([\d.]+)% of (\d+)"
        if ($text -notmatch $pattern) { throw "No gcov result for $source" }
        $percent = [double]$Matches[1]
        $lines = [int]$Matches[2]
        $covered += $percent * $lines / 100
        $total += $lines
        [pscustomobject]@{ File = $source; Lines = $lines; Percent = $percent }
    }
    $rows | Sort-Object Percent | Format-Table -AutoSize | Out-Host
    $overall = [math]::Round(100 * $covered / $total, 1)
    Write-Host "Total line coverage: $overall%"
    if ($overall -lt $Minimum) { throw "Coverage $overall% is below the minimum of $Minimum%" }
} finally {
    Pop-Location
}
