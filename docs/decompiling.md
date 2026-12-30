# Decompiling

- [Add a source file](#add-a-source-file)
- [Match its functions](#match-its-functions)
- [Mark it as complete](#mark-it-as-complete)
- [Fake matches](#fake-matches)
- [Bugs of the original game](#bugs-of-the-original-game)
- [ARM and Thumb](#arm-and-thumb)
- [Classes](#classes)
- [Static initializers](#static-initializers)
- [Registers and the stack](#registers-and-the-stack)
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

Don't use a file name that differs only in case from one in `libs/`. The linker confuses `Alloc.o` with `alloc.o`, for example.

The build converts string literals to Shift JIS. If the ROM has a text in UTF-8, write its characters as escapes.

## Match its functions

1. Install [objdiff](https://github.com/encounter/objdiff/releases/latest) and set its project directory to the root of this repository.
2. Select the source file to compare your code with the original, function by function. objdiff rebuilds it when you save.
3. For a first draft, use the output of a decompiler such as Ghidra, or read the disassembly that `ninja dis` writes to `build/usa/asm/`.

objdiff doesn't show a complete match for everything that matches in the ROM. `_fdiv` has a table in the middle of its code, which dsd doesn't mark as data. Many data sections differ because dsd counts the padding after a variable as part of it, or because the compiled file contains type info that the linker drops. `ninja` decides whether a file matches.

If a function almost matches, these changes often help:

- Declare the local variables in a different order, or use a temporary variable for a repeated expression.
- Change the size of a local variable, or make it signed or unsigned. `s32` instead of `u32` for the size of a graphics file fixed the order of unrelated instructions in `cFieldGuild.cpp`.
- Read a member once or every time it is used.
- Use an early `return` instead of a nested `if`, or another kind of loop.
- Move a small getter into the class, so that the compiler inlines it.

If you get stuck, objdiff can send the function to [decomp.me](https://decomp.me/) with the right compiler and flags. It needs GCC to collect the headers. In a file that switches between ARM and Thumb with `nitro/code16.h`, add `#pragma thumb on` to the source for a Thumb function. Functions in a header that comes after other code, such as `Menu/MultiStart.hpp`, are not in the context, so paste them if you need them.

## Mark it as complete

When every function and all of the data match, add `complete` below the file's name in `delinks.txt` and run `ninja`. The build now links your code instead of the original, and checks the whole ROM.

A table of bytes can look like a list of addresses, and `dsd` then writes relocations for it to `relocs.txt`. The ROM still matches, but the table changes as soon as code moves. Remove such relocations, and the `data_` symbols that they created.

If only symbol names differ, `ninja apply` copies the names from your code to `symbols.txt`. It can't choose between a static variable and its section when both have the same address. In that case, rename the symbol by hand and add `local` at the end of its line.

## Fake matches

Some functions only match with code that the original programmers surely didn't write, such as an optimization pragma around a single function or `volatile` on an ordinary variable. The bytes are right, so their files count as complete, but the real source is still unknown. A comment that starts with `Fake match:` marks each of these places. This command lists them:

```shell
git grep -n 'Fake match:' -- src include libs
```

Only add one when nothing natural works, and say in the comment what the original does. Finding the real source of one is a welcome contribution.

## Bugs of the original game

The source has to keep the bugs of the original game. A comment that starts with `Original bug:` marks those that were found, and says what goes wrong. This command lists them:

```shell
git grep -n 'Original bug:' -- src script
```

## Changing the game

`ninja rom` builds the ROM without comparing it with the original, so it also works for a changed game. Plain `ninja` fails then. The code, the overlays, the scripts and the tables can grow, and the main heap starts after the largest overlay.

- New variables work in every file of the ARM9 program whose module already has that kind of section. Otherwise, the link fails with "referenced but has not been written". That can happen in a small overlay such as 63, and in the ARM7 program, whose linker script is written by hand.
- `MenuManager` allocates the menus that the overlays define. If you change the size of a menu class, the compiler reports its `CHECK_MENU_SIZE` line. Correct the size in `include/Menu/MenuSizes.hpp`.
- A save slot has 0x5400 bytes. If you add members to `SaveData` or `cUnit`, make `SaveData::mPadding` smaller by the same amount. The game then rejects older saves, because the size they contain differs.
- To add an item, a skill or an enemy, add it to the [Lua source of its table](scripts.md#data-tables). The game still has arrays with a fixed size for some of them, such as the 100 slots of the bag.

## ARM and Thumb

The functions of a source file are either all ARM or all Thumb. ARM is the default. For a Thumb file, add this line after the last `#include`:

```cpp
#pragma thumb on
```

It has to come after the headers, because their inline functions are ARM even in Thumb files. This is why the ROM has single ARM functions in the middle of Thumb code, such as `0x0204cc58`.

`symbols.txt` shows the mode of each function. [overlays.md](overlays.md) shows it for each overlay.

## Classes

See [classes.md](classes.md) for the class hierarchy.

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

## Registers and the stack

The compiler chooses registers and stack slots from the form of the source. These rules come from small test files and from functions that match now:

- Values that are in use at the same time get their registers in the order of their first assignments. The order of the declarations rarely matters. `cMainGuild::DrawButtons` is an exception.
- Local variables whose address is taken are on the stack in reverse order of their declarations.
- When there are not enough registers, the order in which values are computed decides which stack slot each one gets. A name for a repeated expression, declared early, can swap two slots. `cCondition::Update` has an example.
- `start += count` and a new variable `tailStart = start + count` lead to different registers in the whole function, from its first instruction on. `CFlag::SetRange` has an example.
- `*dst++ = ch;` and `*dst = ch; ++dst;` give the same instructions with other registers. So do `x = (a ? b : c) - d;` and an `if` with two complete assignments. `cMessage.cpp` has examples of both.
- The operands of a multiplication change places if a factor gets its own variable or the calculation moves into an inline function, as in `cApfBin::IntersectWalls`.
- An inline function that returns a global variable gives other registers than the variable itself. `cMultiStart::HandleTouch` only matches with `GetGameData()`, not with `gGameData`.
- The type of a local variable matters even when its value stays the same. In `LotinDraw.hpp`, `s32 sequence` instead of `u16 sequence` moves another load. An enum type instead of `s32` can change where a value is loaded, as with `CharacterAppearance::UnitId` in `cMainEquipSelect::CompareEquipment`.
- `a ? 0 : 1` and the same expression with two enumerators give `movne` and `moveq` in the opposite order. `cMultiCharMake::SetPage` has an example.
- `Equipment item; item = *source;` copies member by member and leaves out the members that nothing uses. `Equipment item = *source;` copies the whole structure. `cMainCard::DrawDialogText` has an example.
- Narrow types (`bool`, `u8`, `s16`) for parameters, return values and local variables change the order of instructions, even where the conversion itself disappears. A single function that differs only in its first instructions can mean that a parameter has the wrong type in the whole class: `Inventory::AddItem` only matches with `bool carried`.
- A branch with `else { return; }` ends a block of code, while an early `return` for the opposite condition doesn't. The compiler assigns registers differently after it. `cAction::UpdateTarget` has an example.
- A reference to the object behind a global pointer, used for all accesses, fixes swapped registers in `CMapScript::SpawnEnemy`. A reference to a member does the same in `MenuManager::RecalculateStats`.
- The compiler moves the calculation of a local variable that is used once into the `if` that uses it. A `const` variable stays where it is, as in `cMainEffect::SetSmithyMes`.
- `Cylinder cylinder = {position, radius, height};` copies the position as one block. An assignment to the member copies three words. `cCharacter::GetCylinder` has an example.
- In `Inventory::GetInstance()->Add(x)`, the compiler may load `x` after the call to `GetInstance`. If the original loads it first, store the instance in a pointer, as in `cMainHave::DrawDiscardButtons`.

## Order of data

The compiler sorts the static data of a file by size, so its order in the ROM is not the order in the source. This rule predicts it for the files checked so far:

1. List the variables in the order of their declarations, including the uninitialized ones. The strings in an initializer come before the variable. The hidden constants that initialize local structures and arrays are also in the list, but strings used directly in a function are not.
2. Reverse the list and sort it by size, smallest first, with the heap sort of the Metrowerks C library. Heap sort changes the order of elements with the same size.
3. All constants that something in the file uses form one section, placed where its first constant is. So do all initialized and all uninitialized variables. This comes from `-str pool`. Without that option, as in NitroSDK, only the variables that a function addresses together form a section.

In a file with classes, the type info takes part too. Put it in front of the reversed list: for each class in the order of declaration, including the base classes from headers, its type info, its name and its vtable. Compare the exact sizes, without padding, and sort `.data`, `.rodata` and `.bss` together. For `cNtrVrm.cpp`, this predicts the order of all 14 classes, including the copies that the linker drops.

If variables of the same size are in the wrong order, change the order of their declarations. A missing variable, for example one that only an unused function needs, also changes the result. `hash2.c` in NitroSDK has such a case.

A few more rules decide which data exists and where:

- A string in an `inline` function becomes an object of its own. All other strings of a file share one, `@stringBase0`.
- The compiler drops a static variable of a file if nothing uses it, but it keeps an unused static variable of a function. `cMainEffect::DrawGauges` has an example.
- Any other variable that nothing in its file uses gets a section of its own. The linker drops that section unless another file uses it. If the ROM has a constant without any user, the original file probably had code for it that the linker dropped. `cMap.cpp` has examples.
- `static T *p = NULL;` goes to `.bss`, but `static const T *p = NULL;` goes to `.data`. A null pointer in `.data` therefore means a pointer to `const`, as in `cDisplayObject.cpp`.

## Useful commands

| Command | Purpose |
| --- | --- |
| `ninja` | Build and check everything |
| `ninja objects` | Compile all source files, without a ROM |
| `ninja rom` | Build the ROM without the checks, for example to try a change |
| `ninja dis` | Write the disassembly to `build/usa/asm/` |
| `ninja apply` | Copy symbol names from the build to `config/` |
| `ninja report` | Write the progress report to `build/usa/report.json` |
| `python tools/mangle.py <file>` | Compile a source file and show the mangled names that it defines |
