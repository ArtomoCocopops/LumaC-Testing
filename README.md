# LumaC v0.4

A header-only C11 convenience library, with unchanged native C syntax
(`for`, `while`, `do while`, `if`, `switch`, pointers and structs).
Include `lumac.h` next to your C file. No external dependencies.

## Build

    gcc -std=c11 -Wall -Wextra -Werror -pedantic example.c -o example

## v0.4 changes

- `Eq` compares **strings only**. It supports `==`, `!=`, `<`, `>`, `<=`, and `>=`.
- `Replace`, `Split`, `StartsWith`, and `EndsWith` accept string variables as well as string literals. Their parameters are `const char *`.
- `ToInt`, `ToDouble`, and `ToFloat` can be called directly with `CR()`, for example `ToInt(CR(), &value)`. When the input pointer is the active result of `CR()`, the conversion consumes and frees that input automatically. If conversion is called with an ordinary string variable or literal, it does not free it.

## Comparisons

    char *fruit = "apple";
    char *other = "banana";

    if (Eq(fruit, ==, "apple")) CWL("same");
    if (Eq(fruit, <, other)) CWL("apple comes first");
    if (Eq("same", "same")) CWL("two-argument equality still works");

Comparisons use `strcmp` ordering (bytewise lexicographic ordering, not locale-aware
sorting). NULL sorts before non-NULL. `Eq` is not for numbers or arbitrary pointers.

## String variables

    char *source = "one fish, two fish";
    char *separator = ", ";
    char *oldText = "fish";
    char *newText = "cat";

    char *changed = Replace(source, oldText, newText);
    size_t count = 0;
    char **pieces = Split(source, separator, &count);

    char *prefix = "one";
    char *suffix = "fish";
    if (StartsWith(source, prefix)) CWL("prefix matches");
    if (EndsWith(source, suffix)) CWL("suffix matches");

    Free(changed);
    FreeSplit(pieces, count);

`Replace` replaces all non-overlapping matches; an empty search string is rejected.
`Split` uses a literal, nonempty delimiter and preserves empty fields.

## Direct input conversion

    int value;
    if (ToInt(CR(), &value)) {
        CWL("You entered %d", value);
    } else {
        CWL("Invalid integer");
    }

    double decimal;
    if (ToDouble(CR(), &decimal)) CWL("%.2f", decimal);

    float measurement;
    if (ToFloat(CR(), &measurement)) CWL("%.2f", measurement);

`CR()` normally returns an allocated line that you own and must release with
`Free`. The special direct `To* (CR(), &out)` pattern consumes that particular
`CR()` buffer automatically, on success or failure. Do not call `Free` on that
consumed buffer. When passing a normal string variable to `ToInt`, `ToDouble`, or
`ToFloat`, the conversion leaves ownership with the caller.

## Complete public API

| Command | Usage and behavior |
| --- | --- |
| `CW(format, ...)` | printf-style output |
| `CWL(format, ...)` | formatted output plus newline |
| `CR()` | allocated whole line excluding newline; NULL on EOF/error |
| `CRI(&int)` | validated integer input, bool success |
| `CRD(&double)` | validated double input, bool success |
| `CRF(&float)` | validated float input, bool success |
| `CRC()` | getchar, returns int including EOF |
| `New(T,n[,zero])` | allocate n elements; malloc by default, calloc when zero is true |
| `Resize(p,n)` | resize memory; assign result through a temporary |
| `Free(p)` | free and null an owning pointer |
| `Count(array)` | actual array length, not pointer length |
| `Len(s)` | byte length of NUL-terminated string |
| `Eq(a[,op],b)` | string comparison only; default operator is `==` |
| `Contains(s,needle)` | substring search, bool |
| `Join(a,b)` | allocated concatenated string |
| `Swap(T,a,b)` | exchange two modifiable lvalues of exact type T |
| `ToInt(s,&i)` | parse int; bool success, output unchanged on error |
| `ToDouble(s,&d)` | parse double; bool success, output unchanged on error |
| `ToFloat(s,&f)` | parse float; bool success, output unchanged on error |
| `ToString(n)` | allocated numeric text |
| `Upper(s)` / `Lower(s)` | allocated uppercase/lowercase copy |
| `Trim(s)` | allocated copy without surrounding whitespace |
| `Replace(s,from,to)` | allocated copy with all non-overlapping matches replaced |
| `Split(s,delimiter,&count)` | allocated `char **`; literal nonempty delimiter; preserves empty fields |
| `FreeSplit(parts,count)` | release strings and array from `Split` |
| `StartsWith(s,prefix)` | prefix match, bool |
| `EndsWith(s,suffix)` | suffix match, bool |
| `WriteFile(path,text)` | create/overwrite text file, bool success |
| `AppendFile(path,text)` | append text file, bool success |
| `ReadFile(path)` | allocated text file contents; NULL on failure |
| `FileExists(path)` | tests whether path opens for reading |
| `DeleteFile(path)` | remove path, bool success |
| `Max(a,b)` / `Min(a,b)` | larger/smaller number |
| `Clamp(x,low,high)` | restrict to ordered bounds |
| `Abs(i)` | unsigned magnitude of int; print with `%u` |
| `Random(low,high)` | inclusive random int; seed with `srand` |
| `Sort(a,n)` | ascending in-place numeric sort; NaNs last |
| `Reverse(a,n)` | reverse n elements in place |
| `Sum(a,n)` | long double numeric total |
| `Average(a,n)` | long double mean; zero for empty array |
| `Array(T)` | initialize a `LumaArray` |
| `Push(&a,T,value)` | append one value; bool success |
| `Pop(&a,&value)` | remove last item into variable; bool success |
| `At(&a,T,i)` | unchecked element access |
| `FreeArray(&a)` | free storage; array may be reused |

## Ownership and limitations

`CR`, `Join`, `ReadFile`, `ToString`, `Upper`, `Lower`, `Trim`, and `Replace`
return owning heap strings; call `Free`, except that a `CR()` result passed directly
to `ToInt`, `ToDouble`, or `ToFloat` is consumed by that conversion. `Split`
requires `FreeSplit`. Text is NUL-terminated, not binary; case conversion is
byte-based and locale-dependent, not Unicode-aware.

`Count` only works on actual arrays, not pointers. `LumaArray` stores raw values
by copy; `At` has no bounds checking, and `Push` may relocate storage. `Sort`,
`Sum`, and `Average` support ordinary numeric types, not structures or strings.
`Random` uses `rand` and is not cryptographically secure. This is standard C11,
not C++.
