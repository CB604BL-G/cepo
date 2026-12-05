//Builtin alternatives. Selection rules that matter in practice:
//
//  - an exact match beats a conversion, so int prefers the int alternative over
//    long even when both are convertible;
//  - a promotion is still a valid match, so short selects int;
//  - pointers, enumerations and cv-qualified types are storable like any other
//    object type;
//  - an enumerator does not decay to its underlying integer, so a scoped enum
//    and an int stay two distinct alternatives.
#include "cepo/variant.hpp"

#include <cstdio>

using cepo::variant;

namespace
{
	int g_fail = 0;

	void check(bool cond, const char* expr, int line)
	{
		if (!cond)
		{
			std::printf("  FAIL: %s (line %d)\n", expr, line);
			++g_fail;
		}
	}

	enum class color
	{
		red,
		green
	};
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

int main()
{
	//Exact match wins: int is not turned into long.
	variant<long, int> ranked(1);
	CHECK(ranked.index() == 1);
	ranked = 2L;
	CHECK(ranked.index() == 0);

	//A promotion still matches.
	variant<int, double> promoted(short{3});
	CHECK(promoted.index() == 0);

	//And doubles pick their own alternative.
	variant<int, double> floating(2.5);
	CHECK(floating.index() == 1);
	floating = 3;
	CHECK(floating.index() == 0);

	//Pointers.
	variant<int*, int> pointer_holder(static_cast<int*>(nullptr));
	CHECK(pointer_holder.index() == 0);
	pointer_holder = 4;
	CHECK(pointer_holder.index() == 1);

	//String literals decay to a pointer alternative.
	variant<const char*, int> text_holder("text");
	CHECK(text_holder.index() == 0);
	text_holder = 5;
	CHECK(text_holder.index() == 1);

	//A scoped enum stays its own alternative; an int does not convert into it.
	variant<color, int> color_holder(color::red);
	CHECK(color_holder.index() == 0);
	color_holder = 6;
	CHECK(color_holder.index() == 1);
	color_holder = color::green;
	CHECK(color_holder.index() == 0);

	//Character types are ordinary object types.
	variant<char, int> character('x');
	CHECK(character.index() == 0);
	character = 7;
	CHECK(character.index() == 1);

	//A const alternative still accepts a value.
	variant<const int, double> pinned(8);
	CHECK(pinned.index() == 0);
	pinned = 9.5;
	CHECK(pinned.index() == 1);

	std::printf("non_class_types: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
