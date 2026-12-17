# Documentation

Guides for using the design patterns in your own C project: what each one solves, when to use it
and how to integrate it.

## Which pattern do I need?

| You want to | Pattern |
| --- | --- |
| Use a driver or library whose API does not match yours | [Adapter](patterns/adapter.md) |
| Assemble something complex, such as a protocol frame, step by step | [Builder](patterns/builder.md) |
| Undo, redo or record operations | [Command](patterns/command.md) |
| Add behaviour to an object without changing it | [Decorator](patterns/decorator.md) |
| Choose which type of object to create at run time | [Factory](patterns/factory.md) |
| Tell several modules that something happened | [Observer](patterns/observer.md) |
| Share one configuration across the program | [Singleton](patterns/singleton.md) |
| Control behaviour that depends on a current state | [State machine](patterns/state-machine.md) |
| Swap one algorithm for another at run time | [Strategy](patterns/strategy.md) |

## Add the library to your project

Do this once; the steps are the same for every pattern. You need CMake 3.21 or later and a C11
compiler.

1. Copy the `c_software_factory` folder, without its `build` folder, into your project, for
   example to `third_party/c_software_factory`.
2. Add it to your `CMakeLists.txt` and link your program to `csf_patterns`:

   ```cmake
   cmake_minimum_required(VERSION 3.21)
   project(my_app LANGUAGES C)

   set(CSF_BUILD_TESTS OFF)
   add_subdirectory(third_party/c_software_factory)

   add_executable(my_app main.c)
   target_link_libraries(my_app PRIVATE csf_patterns)
   ```

3. Include the header of the pattern you need:

   ```c
   #include "csf/csf_observer.h"
   ```

Linking to `csf_patterns` also brings in `csf_utils` and both include folders.

**Without CMake:** compile the files in `patterns/src` and `utils/src` with your own, and add
`patterns/include` and `utils/include` to the include path.

## Rules that apply to every pattern

- **Check the status.** Functions that can fail return `csf_status_t`. `CSF_OK` is 0, and
  `csf_status_str()` turns any status into text.
- **Keep your objects alive.** The library stores pointers to the context, device or table you
  pass in, not copies. They must exist for as long as the pattern uses them.
- **Initialise first.** If a pattern has an `_init` function, call it before anything else.
- **Nothing is locked.** If threads share an object, protect it with your own mutex.

## Diagrams

Each guide links to a PlantUML file in [patterns/design](../patterns/design/) with a structure
diagram and a behaviour diagram.
