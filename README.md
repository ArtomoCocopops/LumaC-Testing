# LumaC v0.3

A header-only C11 convenience library, with unchanged native C syntax
(`for`, `while`, `do while`, `if`, `switch`, pointers and structs).
Include `lumac.h` next to your C file. No external dependencies.

## Build and test

    gcc -std=c11 -Wall -Wextra -Werror -pedantic example.c -o example
    gcc -std=c11 -Wall -Wextra -Werror -pedantic tests.c -o tests
    ./example
    ./tests

## Breaking change: New

    int *a = New(int, 10);        // malloc: uninitialized
    int *b = New(int, 10, false); // same
    int *c = New(int, 10, true);  // calloc: bytes initialized to zero

Check allocation for NULL, initialize malloc-backed elements before reading, and
Free owning pointers when finished. Counts are nonnegative size_t values.
A zero count has the standard allocator's implementation-defined behavior.
Resize preserves existing contents but not initialization of additional elements;
assign the result through a temporary. Resize(p,0) returns NULL without freeing p.
Free(p) requires a simple owning pointer variable and sets it to NULL.

## Comparisons

    Eq("apple", ==, "apple")
    Eq("apple", <, "banana")
    Eq(5, >=, 3)
    Eq("old", "old")            // backward-compatible equality

Operators: == != < > <= >= (unquoted). Numbers undergo the usual C arithmetic
conversions; strings compare by strcmp's lexicographic unsigned-byte ordering,
not locale-aware dictionary sorting. NULL strings sort before non-NULL.
Inputs must be valid NUL-terminated strings or supported numeric values, not
arbitrary pointers. Do not mix strings and numbers. Unsupported operators return
false. Floating-point comparisons retain C behavior with NaN.
Ordinary C operators remain entirely usable.

## Complete public API

| Command | Usage and behavior |
| --- | --- |
| CW(format, ...) | printf-style output |
| CWL(format, ...) | formatted output plus newline |
| CR() | allocated whole line excluding newline, NULL on EOF/error |
| CRI(&int) | validated integer input, bool success |
| CRD(&double) | validated double input, bool success |
| CRF(&float) | validated float input, bool success |
| CRC() | getchar, returns int including EOF |
| New(T,n[,zero]) | allocate n elements, default uninitialized |
| Resize(p,n) | resize memory, return new pointer or NULL, original preserved on failure |
| Free(p) | free and null owning pointer |
| Count(array) | actual array length, NOT a pointer length |
| Len(s) | byte length of NUL-terminated string |
| Eq(a[,op],b) | comparison, default == |
| Contains(s,needle) | substring search, bool |
| Join(a,b) | allocated concatenated string |
| Swap(T,a,b) | exchange two modifiable lvalues of exact type T |
| ToInt(s,&i) | parse int; bool success, output unchanged on error |
| ToDouble(s,&d) | parse double; bool success, output unchanged on error |
| ToFloat(s,&f) | parse float; bool success, output unchanged on error |
| ToString(n) | allocated numeric text, using printf in current locale |
| Upper(s) | allocated uppercase copy |
| Lower(s) | allocated lowercase copy |
| Trim(s) | allocated copy without surrounding whitespace |
| Replace(s,from,to) | allocated copy, replace all nonoverlapping matches; empty from rejected |
| Split(s,delimiter,&count) | allocated char**; literal nonempty delimiter, preserves empty fields |
| FreeSplit(parts,count) | release the strings and array from Split |
| StartsWith(s,prefix) | prefix match, bool |
| EndsWith(s,suffix) | suffix match, bool |
| WriteFile(path,text) | create/overwrite text file, bool success |
| AppendFile(path,text) | append text file, bool success |
| ReadFile(path) | allocated text file contents; NULL on failure |
| FileExists(path) | tests if path opens for reading, not definitive metadata existence |
| DeleteFile(path) | remove path, bool success; remove may also remove empty directories on some systems |
| Max(a,b) | larger number |
| Min(a,b) | smaller number |
| Clamp(x,low,high) | restrict to ordered bounds |
| Abs(i) | unsigned magnitude of int; print with %u |
| Random(low,high) | inclusive random int; reversed bounds swapped; seed with srand |
| Sort(a,n) | ascending in-place numeric sort; NaNs last |
| Reverse(a,n) | reverse n elements in place |
| Sum(a,n) | long double numeric total |
| Average(a,n) | long double mean; zero for empty array |
| Array(T) | initialize a LumaArray for elements of type T |
| Push(&a,T,value) | append one value; bool success |
| Pop(&a,&value) | remove last item into variable; bool success |
| At(&a,T,i) | access element (unchecked) |
| FreeArray(&a) | free storage; array may be reused |

## Examples

    int numbers[] = {3, 5, 1};
    Sort(numbers, Count(numbers));
    CWL("Mean: %.2Lf", Average(numbers, Count(numbers)));

    LumaArray items = Array(int);
    if (Push(&items, int, 42)) {
        CWL("%d", At(&items, int, 0));
        int last;
        if (Pop(&items, &last)) CWL("%d", last);
    }
    FreeArray(&items);

## Ownership and limitations

CR, Join, ReadFile, ToString, Upper, Lower, Trim and Replace return owning
heap strings or NULL; call Free. Split requires FreeSplit. Input text is
NUL-terminated, not binary; case conversion is byte-based and locale-dependent,
not Unicode-aware. Numeric parsing uses standard C locale behavior and accepts
NaN/infinity for floating types when strtod/strtof accepts them.

LumaArray stores raw values by copy, not deep copies. Keep its element type
consistent; the runtime only checks sizes on Push/Pop. At has no bounds
checking; use indexes less than a.len. Push may relocate storage, invalidating
pointers to previous elements. Do not copy an owning LumaArray and free both
copies. It is not a replacement for every existing C array.

Sort/Sum/Average support ordinary integer and floating element types, not
structures or strings. Sum and Average use long double and can round or
overflow on extreme values. Sort needs writable storage; Reverse works on
any writable array of complete objects. Always pass the true element count.
Random uses rand and is not for passwords, tokens, or cryptography.

Short public names may collide with other headers. This release has automated
tests but is experimental, not production-hardened. Standard C11, not C++.
