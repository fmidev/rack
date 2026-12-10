#include <drain/Log.h>
#include <cassert>

/** Utilities for
 *
 */
#define COMMENT(msg) { mout.special("// ", msg,':'); }
#define EXPR(expr)   { mout.special(#expr, ';'); expr; }
// #define CHECK_EQUALITY(x,y) { mout.special("  Assert: ", std::boolalpha,  #x," == ", std::boolalpha, y); assert(x == y); }s
#define TEST_EQUALITY(value, value_expected) { mout.special(std::boolalpha,  #value,"; # ", std::boolalpha, value_expected, '\n'); assert(value == value_expected); }
