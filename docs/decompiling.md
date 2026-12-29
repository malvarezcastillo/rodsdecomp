# Decompiling

- [Add a source file](#add-a-source-file)
- [Match its functions](#match-its-functions)
- [Mark it as complete](#mark-it-as-complete)
- [ARM and Thumb](#arm-and-thumb)
- [Classes](#classes)
- [Static initializers](#static-initializers)
- [Order of data](#order-of-data)
- [Useful commands](#useful-commands)

## Add a source file

1. Choose a range of functions that belong together. The type info helps: a class's constructor, destructors and methods are usually next to each other, and in the same order as in the source file.
2. Create the file under `src/`, and add it to the module's `delinks.txt` with the address range of each section it owns:
```
src/Main/System/cOverlayManager.cpp:
    .text       start:0x020a2b80 end:0x020a2cd4
    .data       start:0x020c8e14 end:0x020c8f50
    .bss        start:0x0214bb68 end:0x0214bb6c
```
3. Run `ninja`. This creates the delinked object for that range and updates `objdiff.json`.

Don't use a file name that differs only in case from one in the C library. The linker confuses `Alloc.o` with `alloc.o`, for example.

## Match its functions

1. Install [objdiff](https://github.com/encounter/objdiff/releases/latest) and set its project directory to the root of this repository.
2. Select the source file to compare your code with the original, function by function. objdiff rebuilds it when you save.
3. For a first draft, use the output of a decompiler such as Ghidra, or read the disassembly that `ninja dis` writes to `build/usa/asm/`.

If a function almost matches, these changes often help:

- Declare the local variables in a different order, or use a temporary variable for a repeated expression.
- Change the size of a local variable, or make it signed or unsigned. `s32` instead of `u32` for the size of a graphics file fixed the order of unrelated instructions in `cFieldGuild.cpp`.
- Read a member once or every time it is used.
- Use an early `return` instead of a nested `if`, or another kind of loop.
- Move a small getter into the class, so that the compiler inlines it.

If you get stuck, objdiff can send the function to [decomp.me](https://decomp.me/) with the right compiler and flags (`mwcc_30_137`).

## Mark it as complete

When every function and all of the data match, add `complete` below the file's name in `delinks.txt` and run `ninja`. The build now links your code instead of the original, and checks the whole ROM.

If only symbol names differ, `ninja apply` copies the names from your code to `symbols.txt`. It can't choose between a static variable and its section when both have the same address. In that case, rename the symbol by hand and add `local` at the end of its line.

## ARM and Thumb

The functions of a source file are either all ARM or all Thumb. ARM is the default. For a Thumb file, add this line after the last `#include`:

```cpp
#pragma thumb on
```

It has to come after the headers, because their inline functions are ARM even in Thumb files. This is why the ROM has single ARM functions in the middle of Thumb code, such as `0x0204cc58`.

`symbols.txt` shows the mode of each function. [overlays.md](overlays.md) shows it for each overlay.

## Classes

See [classes.md](classes.md) for the class hierarchy. `tools/vtable_sym.py` is not needed here, because all vtables are already named.

`-ipa file` lets the compiler see the whole file before it generates code, so the contents and order of a file affect the result. If a function won't match alone, add the rest of its file, including the static variables.

### Constructors, destructors and vtables

The compiler can emit a constructor twice with the same code: first `C2`, which derived classes call, then `C1` for complete objects. The callers show which is which.

A vtable lists the virtual functions in the order of their declarations. The destructor takes two entries, the complete one (`D1`) and then the deleting one (`D0`). Most classes declare it first, but `cTask` and `cResourceManager` declare other functions before it.

### Inline functions

Every file that needs a function defined inside a class gets its own copy, and the linker keeps the first one. The same applies to implicit destructors, type info and template instances. These symbols are not `weak`, so they need no attribute in `symbols.txt`. If the first copy belongs to a file that is not complete yet, the linker reports the function as multiply defined. Until that file is complete, declare the function as `inline` in the class, without a body:

```cpp
virtual inline u8 GetMaxLevel();
```

## Static initializers

The compiler generates the functions in `.init` to construct global objects and register their destructors. To get one, define a global variable whose class has a constructor. The game has two, both in the main module: `0x020ae23c` for the heaps, in `HeapManager.cpp`, and `0x020ae25c` for the inventory.

## Order of data

The compiler sorts the static data of a file by size, so its order in the ROM is not the order in the source. This rule predicts it for the files checked so far:

1. List the variables in the order of their declarations. The strings in an initializer come before the variable. The hidden constants that initialize local structures and arrays are also in the list, but strings used directly in a function are not.
2. Reverse the list and sort it by size, smallest first, with the heap sort of the Metrowerks C library. Heap sort changes the order of elements with the same size.
3. Variables that a function addresses together form one section, placed where its first variable is.

If variables of the same size are in the wrong order, change the order of their declarations. A missing variable, for example one that only an unused function needs, also changes the result. `hash2.c` in NitroSDK has such a case.

## Useful commands

| Command | Purpose |
| --- | --- |
| `ninja` | Build and check everything |
| `ninja dis` | Write the disassembly to `build/usa/asm/` |
| `ninja apply` | Copy symbol names from the build to `config/` |
| `ninja report` | Generate the progress report |
| `python tools/mangle.py <file>` | Show the mangled names in a source file |
