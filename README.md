# C Software Factory

Reusable C11 utilities and design patterns, with unit tests and the tooling to build and check them.

## Quick start

Run these in PowerShell from this folder:

```powershell
.\tools\setup.ps1          # show which tools were found
.\tools\build.ps1          # configure, build and test with GCC
```

If PowerShell blocks the scripts, run
`Set-ExecutionPolicy -Scope Process Bypass` first; it applies to the current window only.

## Contents

| Folder | Purpose |
| --- | --- |
| `utils/` | Utility library `csf_utils` |
| `patterns/` | Design pattern library `csf_patterns`, which uses `csf_utils` |
| `patterns/design/` | PlantUML design file for each pattern: structure and behaviour |
| [`doc/`](doc/README.md) | Guide to each pattern: use case, integration steps and example |
| `tests/` | One test program per module, plus a small test framework |
| `tools/` | PowerShell scripts for setup, build, checks, coverage and new modules |
| `cmake/` | Compiler flags shared by all targets |

### Utilities

| Module | What it provides |
| --- | --- |
| `csf_status` | Status codes used by every module |
| `csf_vector` | Growable array |
| `csf_list` | Intrusive doubly linked list, no allocation |
| `csf_ring_buffer` | Fixed-size FIFO queue, no allocation |
| `csf_hashmap` | Map from strings to pointers |
| `csf_mempool` | Fixed-block memory pool |
| `csf_string` | Bounded copy, trim, reverse, integer parsing |
| `csf_bits` | Bit operations, byte swapping, endianness |
| `csf_log` | Logger with levels and a replaceable output |

### Design patterns

| Pattern | Kind | Example used |
| --- | --- | --- |
| `csf_factory` | Creational | Create objects by registered name |
| `csf_builder` | Creational | Serial protocol frame |
| `csf_singleton` | Creational | Application configuration |
| `csf_adapter` | Structural | Fahrenheit driver behind a Celsius interface |
| `csf_decorator` | Structural | Stackable output writers |
| `csf_observer` | Behavioural | Event callbacks |
| `csf_strategy` | Behavioural | Interchangeable checksums |
| `csf_state_machine` | Behavioural | Table-driven state machine |
| `csf_command` | Behavioural | Undo and redo history |

None of the modules lock. Add your own synchronisation to share an object between threads.

## Compilers

| Preset | Compiler | Needs |
| --- | --- | --- |
| `gcc-debug`, `gcc-release` | GCC | MinGW |
| `clang-debug` | Clang | Visual Studio C++ tools and Windows SDK |
| `msvc-debug`, `msvc-asan` | MSVC | Visual Studio C++ tools and Windows SDK |

```powershell
.\tools\build.ps1 -Preset gcc-release
.\tools\build.ps1 -Preset all      # skips presets whose toolchain is missing, with a warning
```

The scripts find CMake, Ninja and Clang inside Visual Studio 2022, so they do not need to be on
`PATH`. `.\tools\setup.ps1 -Install` installs whatever is missing with winget.

Warnings are errors. To turn that off, configure with `-DCSF_WARNINGS_AS_ERRORS=OFF`.

## Everyday tasks

```powershell
.\tools\check.ps1                                  # formatting and static analysis
.\tools\check.ps1 -Fix                             # reformat first
.\tools\coverage.ps1 -Minimum 90                   # line coverage per file
.\tools\new-module.ps1 -Group utils -Name timer    # header, source and test for a new module
```

New files are picked up by the next build; `CMakeLists.txt` does not need to change.

In VS Code, open this folder and press `Ctrl+Shift+B` to build and test. To debug a test, install
the recommended extensions, open its `test_*.c` file and press `F5`.

## Writing a test

```c
#include "csf/csf_bits.h"
#include "csf_test.h"

CSF_TEST(counts_set_bits)
{
    ASSERT_INT_EQ(3, csf_bit_count(0x7));
}

int main(void)
{
    CSF_RUN(counts_set_bits);
    return csf_test_summary();
}
```

A failed assertion ends that test and the remaining tests still run.
