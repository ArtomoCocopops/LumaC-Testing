#include "mariscript.h"

int main(void) {
    char *fruit = "apple";
    char *other = "banana";
    char *prefix = "app";
    char *suffix = "ple";

    if (Eq(fruit, ==, "apple")) CWL("It is an apple.");
    if (Eq(fruit, <, other)) CWL("apple comes before banana.");
    if (StartsWith(fruit, prefix) && EndsWith(fruit, suffix))
        CWL("The string variable prefix/suffix matched.");

    char *oldText = "apple";
    char *newText = "orange";
    char *changed = Replace(fruit, oldText, newText);
    if (changed) {
        CWL("Replaced: %s", changed);
        Free(changed);
    }

    char *delimiter = ",";
    size_t count = 0;
    char **items = Split("red,green,blue", delimiter, &count);
    if (items) {
        for (size_t i = 0; i < count; ++i) CWL("item[%zu] = %s", i, items[i]);
        FreeSplit(items, count);
    }

    int value;
    CW("Enter an integer: ");
    if (ToInt(CR(), &value)) CWL("You entered %d", value);
    else CWL("That was not a valid integer.");

    return 0;
}
