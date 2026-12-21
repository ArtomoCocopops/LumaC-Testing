#include "mariscript.h"
#include <assert.h>

int main(void) {
    char *a = "apple", *b = "banana";
    assert(Eq(a, ==, "apple"));
    assert(Eq(a, !=, b));
    assert(Eq(a, <, b));
    assert(Eq(b, >, a));
    assert(Eq(a, <=, "apple"));
    assert(Eq(a, >=, "apple"));
    assert(Eq("same", "same"));

    char *from = "fish", *to = "cat";
    char *changed = Replace("one fish, two fish", from, to);
    assert(changed && strcmp(changed, "one cat, two cat") == 0);
    Free(changed);

    char *delimiter = ",";
    size_t count = 0;
    char **parts = Split("red,green,blue", delimiter, &count);
    assert(parts && count == 3);
    assert(strcmp(parts[0], "red") == 0 && strcmp(parts[2], "blue") == 0);
    FreeSplit(parts, count);

    char *prefix = "one", *suffix = "fish";
    assert(StartsWith("one fish", prefix));
    assert(EndsWith("one fish", suffix));

    int i = 0; double d = 0; float f = 0;
    assert(ToInt("123", &i) && i == 123);
    assert(ToDouble("1.25", &d) && d == 1.25);
    assert(ToFloat("2.5", &f) && f == 2.5f);
    i = 77;
    assert(!ToInt("12x", &i) && i == 77);

    return 0;
}
