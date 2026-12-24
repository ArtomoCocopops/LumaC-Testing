<p align="center">
  <img src="mariscript-logo.png" alt="MariScript logo" width="420">
</p>
 
<h1 align="center">MariScript v0.4</h1>
 
<p align="center"><em>A little more bloom in C.</em></p>
 
MariScript is a lightweight, header-only C11 convenience library. It adds handy
helpers for strings, input/output, memory, files, math, arrays, and lists while keeping
C's native syntax and control flow intact: `for`, `while`, `do while`, `if`,
`switch`, pointers, and structs remain ordinary C.
 
Include `mariscript.h` in your project. There are no external library
dependencies.
 
## v0.4 — Release updates
 
This release continues the LumaC project under its new name, **MariScript**,
and introduces the following API changes:
 
- **String-only `Eq`:** `Eq` now compares string contents only. It supports
  `==`, `!=`, `<`, `>`, `<=`, and `>=`; the two-argument form remains shorthand
  for equality. Numeric comparison through `Eq` is no longer supported.
- **String variables:** `Replace`, `Split`, `StartsWith`, and `EndsWith` accept
  string variables as well as string literals through their `const char *`
  parameters.
- **Direct input conversion:** `ToInt(CR(), &value)`, `ToDouble(CR(), &value)`,
  and `ToFloat(CR(), &value)` are supported. When one of these functions
  call is written with `CR()` as its argument, it frees that buffer
  automatically, whether conversion succeeds or fails. Stored strings are never
  freed by these functions.
- **Array helpers:** `MaxArray`, `MinArray`, and `SumArray`.
- **Lists:** dynamic arrays are now lists: `MariList`, `List(T)`, and `FreeList`.
- **Automatic seeding:** the random generator is seeded with `time(NULL)`.
- **Project rename:** the public header is now `mariscript.h`, the version macro
  is `MARISCRIPT_VERSION`, and the list type is `MariList`.
 
## Getting started
 
```c
#include "mariscript.h"
 
int main(void) {
    char *name = "Marigold";
 
    if (StartsWith(name, "Mari")) {
        CWL("Hello from %s!", name);
    }
 
    int value;
    CW("Enter a number: ");
    if (ToInt(CR(), &value)) {
        CWL("You entered %d", value);
    } else {
        CWL("That was not a valid integer.");
    }
 
    return 0;
}
```
 
Compile with a C11 compiler, for example GCC:
 
```sh
gcc -std=c11 -Wall -Wextra -Werror -pedantic example.c -o example
```
 
## Complete command reference
 
| Command | Syntax | Description / behavior |
|---|---|---|
| `CW` | `CW(format, ...)` | `printf`-style output; returns the value returned by `printf`. |
| `CWL` | `CWL(format, ...)` | Formatted output followed by a newline. |
| `CR` | `CR()` | Reads one line from standard input, excluding the newline. Returns an allocated string; returns `NULL` on EOF/error. |
| `CRI` | `CRI(&value)` | Reads and validates an `int`; returns `bool` success. |
| `CRD` | `CRD(&value)` | Reads and validates a `double`; returns `bool` success. |
| `CRF` | `CRF(&value)` | Reads and validates a `float`; returns `bool` success. |
| `CRC` | `CRC()` | Reads one character with `getchar`; returns `int`, including `EOF`. |
| `New` | `New(Type, count)` / `New(Type, count, zero)` | Allocates `count` elements. Uses `malloc` by default; uses `calloc` when `zero` is true. Returns `NULL` on allocation failure. |
| `Resize` | `Resize(pointer, count)` | Reallocates storage for `count` elements of the pointed-to type. Assign the result through a temporary so the original pointer is not lost on failure. A zero count returns `NULL` without freeing the original allocation. |
| `Free` | `Free(pointer)` | Frees an owned pointer and sets the pointer variable to `NULL`. |
| `Count` | `Count(array)` | Compile-time element count of an actual array. Does not determine the length of a pointer or function parameter. |
| `Len` | `Len(string)` | Returns the `strlen` byte length of a NUL-terminated string. |
| `Eq` | `Eq(a, op, b)` / `Eq(a, b)` | String-content comparison. Operators: `==`, `!=`, `<`, `>`, `<=`, `>=`. Two arguments mean equality. Uses bytewise `strcmp` ordering. |
| `Contains` | `Contains(string, needle)` | Returns `true` if `needle` occurs within `string`; otherwise `false`. |
| `Join` | `Join(a, b)` | Returns a newly allocated string containing `a` followed by `b`; returns `NULL` for invalid input or allocation failure. |
| `Swap` | `Swap(Type, a, b)` | Exchanges two modifiable lvalues of the exact specified type. |
| `ToInt` | `ToInt(string, &value)` | Parses an `int`. Returns `bool`; changes the output only on success. Frees the input only when written as `CR()`. |
| `ToDouble` | `ToDouble(string, &value)` | Parses a `double`. Returns `bool`; changes the output only on success. Frees the input only when written as `CR()`. |
| `ToFloat` | `ToFloat(string, &value)` | Parses a `float`. Returns `bool`; changes the output only on success. Frees the input only when written as `CR()`. |
| `ToString` | `ToString(number)` | Returns an allocated string representation of a supported numeric value. Caller owns the returned string. |
| `Upper` | `Upper(string)` | Returns an allocated uppercase copy. |
| `Lower` | `Lower(string)` | Returns an allocated lowercase copy. |
| `Trim` | `Trim(string)` | Returns an allocated copy with leading and trailing whitespace removed. |
| `Replace` | `Replace(string, from, to)` | Returns an allocated copy with all non-overlapping occurrences of `from` replaced by `to`. An empty `from` is rejected. |
| `Split` | `Split(string, delimiter, &count)` | Splits on a literal, nonempty delimiter. Returns an allocated `char **`; empty fields are retained and `count` receives the number of pieces. |
| `FreeSplit` | `FreeSplit(parts, count)` | Frees each string and the array returned by `Split`. |
| `StartsWith` | `StartsWith(string, prefix)` | Returns whether `string` begins with `prefix`. |
| `EndsWith` | `EndsWith(string, suffix)` | Returns whether `string` ends with `suffix`. |
| `WriteFile` | `WriteFile(path, text)` | Creates or overwrites a text file. Returns `bool` success. |
| `AppendFile` | `AppendFile(path, text)` | Appends text to a file. Returns `bool` success. |
| `ReadFile` | `ReadFile(path)` | Reads an entire file into an allocated string; returns `NULL` on failure. |
| `FileExists` | `FileExists(path)` | Returns whether the path can be opened for reading. This is an access check, not a definitive filesystem metadata test. |
| `DeleteFile` | `DeleteFile(path)` | Calls `remove`; returns `bool` success. Platform behavior follows the C runtime. |
| `Max` | `Max(a, b)` | Returns the larger supported numeric value. |
| `Min` | `Min(a, b)` | Returns the smaller supported numeric value. |
| `Clamp` | `Clamp(value, low, high)` | Restricts a supported numeric value to the supplied bounds. Supply bounds in ascending order. |
| `Abs` | `Abs(int_value)` | Returns the unsigned magnitude of an `int`; use `%u` to print it. |
| `Random` | `Random(low, high)` | Returns a pseudo-random integer in the inclusive range. Reversed bounds are swapped. Seeded automatically; call `srand(n)` in `main` for a repeatable sequence (GCC/Clang). |
| `Sort` | `Sort(array, count)` | Sorts a writable numeric array in ascending order in place. Floating-point NaNs are placed last. |
| `Reverse` | `Reverse(array, count)` | Reverses `count` elements of a writable array in place. |
| `Sum` | `Sum(array, count)` | Returns the numeric total as `long double`. |
| `Average` | `Average(array, count)` | Returns the mean as `long double`; returns `0` for an empty array. |
| `MaxArray` | `MaxArray(array, count)` | Returns the largest element; `0` for an empty array. NaNs are skipped unless all elements are NaN. |
| `MinArray` | `MinArray(array, count)` | Returns the smallest element; `0` for an empty array. NaNs are skipped unless all elements are NaN. |
| `SumArray` | `SumArray(array, count)` | Same as `Sum`. |
| `List` | `List(Type)` | Initializes a `MariList` for elements of `Type`. |
| `Push` | `Push(&list, Type, value)` | Appends one value to a `MariList`; returns `bool` success. |
| `Pop` | `Pop(&list, &value)` | Removes the last value into the output variable; returns `false` if empty or incompatible. |
| `At` | `At(&list, Type, index)` | Accesses an element by index. No bounds checking is performed. |
| `FreeList` | `FreeList(&list)` | Frees the list's storage and resets its fields; the list can be reused. |
 
## Examples
 
### String operations
 
```c
char *sentence = "one fish, two fish";
char *delimiter = ", ";
char *old_text = "fish";
char *new_text = "cat";
 
char *updated = Replace(sentence, old_text, new_text);
size_t piece_count = 0;
char **pieces = Split(sentence, delimiter, &piece_count);
 
if (StartsWith(sentence, "one") && EndsWith(sentence, "fish")) {
    CWL("The sentence matched.");
}
 
Free(updated);
FreeSplit(pieces, piece_count);
```
 
### String comparisons
 
```c
char *fruit = "apple";
char *other = "banana";
 
if (Eq(fruit, ==, "apple")) CWL("It's an apple.");
if (Eq(fruit, <, other)) CWL("Apple comes first alphabetically.");
if (Eq("same", "same")) CWL("Two-argument equality works too.");
```
 
### Lists
 
```c
MariList values = List(int);
if (Push(&values, int, 10) && Push(&values, int, 20)) {
    CWL("First value: %d", At(&values, int, 0));
    int last;
    if (Pop(&values, &last)) CWL("Removed: %d", last);
}
FreeList(&values);
```
 
## Ownership, compatibility, and limitations
 
### Memory ownership
 
- `CR`, `Join`, `ReadFile`, `ToString`, `Upper`, `Lower`, `Trim`, and `Replace`
  return heap-allocated strings. Release them with `Free` when finished.
- The special direct forms `ToInt(CR(), &value)`, `ToDouble(CR(), &value)`,
  and `ToFloat(CR(), &value)` consume the `CR()` buffer automatically. Do not
  call `Free` on that same buffer afterward.
- If a `CR()` result is stored and used separately instead of passed directly
  into a `To*` conversion, the caller retains ownership and must free it.
- `Split` returns an array of separately allocated strings. Release it with
  `FreeSplit(parts, count)`, not with `Free` alone.
- `New`, `Resize`, and `List` create or manage owned storage. Check allocation
  results before use and release owned allocations when finished.
- `Free(pointer)` expects a simple owning pointer variable (an assignable
  pointer lvalue); it frees it and sets it to `NULL`.
 
### Technical limitations
 
- MariScript targets **standard C11**. It is not a C++ library and requires a
  compiler with C11 support, including `_Generic` and compound literals.
- `Count` works only on an actual array in the same scope. When an array is
  passed to a function, it becomes a pointer; pass its length separately.
- Strings are NUL-terminated text, not binary buffers. String length is measured
  in bytes. `Upper` and `Lower` use the C character functions and current locale;
  they are not Unicode-aware.
- `Eq` is string-only. It uses `strcmp` bytewise lexicographic ordering, not
  locale-aware dictionary ordering. `NULL` is ordered before non-`NULL`.
- String and file helpers do not provide binary-safe file handling; `ReadFile`,
  `WriteFile`, and `AppendFile` are text-oriented.
- `MariList` stores raw element bytes by value; it does not deep-copy pointed-to
  data. Keep the element type consistent across `List`, `Push`, `Pop`, and `At`.
  `At` is unchecked, and `Push` may reallocate storage and invalidate pointers
  to existing elements. Do not duplicate an owning `MariList` and free both
  copies.
- `Sort`, `Sum`, and `Average` support ordinary integer and floating-point
  element types, not structs or strings. `Sum` and `Average` use `long double`
  and may lose precision or overflow for extreme values.
- `Random` uses the standard `rand` generator. It is not suitable for
  cryptography, passwords, security tokens, or other security-sensitive use.
- Short public names such as `Free`, `Max`, `Min`, and `List` may collide with
  identifiers from other headers or projects.
- This library is a convenience layer, not a replacement for learning C's
  memory model, pointer rules, or error handling. Validate sizes, indexes,
  pointers, and return values in your application.
 
## Ownership and open-source status
 
MariScript is the renamed continuation of the LumaC project. The project name
and source are maintained by **ArtomoElChoco**. The project is intended to be
open source; however, a specific license has not been supplied with the files
available for this release. Add a `LICENSE` file with the license you choose
before distributing the repository, so users have clear, legally defined
permissions for use, modification, and redistribution.
 
## A message from the author
 
Hi, if you reached this far then congratulations! I hope you enjoy this library and if you have ANY suggestions, feel free to use the issues page on github or just take it and change it completly, it's OpenSource for a reason ;3
 
\-- ArtomoElChoco --
 
