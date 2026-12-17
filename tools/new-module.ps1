<#
.SYNOPSIS
  Creates the header, source and unit test of a new module.
.EXAMPLE
  .\tools\new-module.ps1 -Group utils -Name timer
#>
param(
    [Parameter(Mandatory)][ValidateSet('utils', 'patterns')][string]$Group,
    [Parameter(Mandatory)][ValidatePattern('^[a-z][a-z0-9_]*$')][string]$Name
)
. "$PSScriptRoot\_env.ps1"

$guard = "CSF_$($Name.ToUpperInvariant())_H"
$files = [ordered]@{
    "$Group\include\csf\csf_$Name.h" = @"
/* TODO: describe csf_$Name. */
#ifndef $guard
#define $guard

#include "csf/csf_status.h"

#ifdef __cplusplus
extern "C" {
#endif

csf_status_t csf_${Name}_init(void);

#ifdef __cplusplus
}
#endif

#endif /* $guard */
"@
    "$Group\src\csf_$Name.c" = @"
#include "csf/csf_$Name.h"

csf_status_t csf_${Name}_init(void)
{
    return CSF_OK;
}
"@
    "tests\$Group\test_$Name.c" = @"
#include "csf/csf_$Name.h"
#include "csf_test.h"

CSF_TEST(init_succeeds)
{
    ASSERT_INT_EQ(CSF_OK, csf_${Name}_init());
}

int main(void)
{
    CSF_RUN(init_succeeds);
    return csf_test_summary();
}
"@
}

# Module names are shared by both groups, because the libraries and test programs are linked together.
foreach ($other in 'utils', 'patterns') {
    if (Test-Path "$CsfRoot\$other\src\csf_$Name.c") { throw "Module already exists: $other/$Name" }
}
foreach ($path in $files.Keys) {
    if (Test-Path "$CsfRoot\$path") { throw "File already exists: $path" }
}
foreach ($path in $files.Keys) {
    $text = ($files[$path] -replace "`r`n", "`n") + "`n"
    # WriteAllText writes UTF-8 without a byte order mark.
    [IO.File]::WriteAllText("$CsfRoot\$path", $text)
    Write-Host "created $path"
}
