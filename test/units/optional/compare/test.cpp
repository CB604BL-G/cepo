//Comparison covers all six relational operators between two optionals, between
//an optional and nullopt in both orders, between an optional and a value in
//both orders, heterogeneous optionals, and conditional noexcept.
#include "cepo/optional.hpp"

#include <cstdio>
#include <string>
#include <type_traits>
#include <utility>

using cepo::nullopt;
using cepo::optional;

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
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(noexcept(std::declval<const optional<int>&>() ==
	std::declval<const optional<int>&>()),
	"optionals of int compare noexcept");
static_assert(noexcept(std::declval<const optional<int>&>() ==
	std::declval<const int&>()),
	"optional and int compare noexcept");
static_assert(noexcept(std::declval<const optional<int>&>() == nullopt),
	"optional and nullopt compare noexcept");

int main()
{
	optional<int> empty_a;
	optional<int> empty_b;
	optional<int> one(1);
	optional<int> one_copy(1);
	optional<int> two(2);

	CHECK(empty_a == empty_b);
	CHECK(!(empty_a != empty_b));
	CHECK(!(empty_a < empty_b));
	CHECK(empty_a <= empty_b);
	CHECK(!(empty_a > empty_b));
	CHECK(empty_a >= empty_b);

	CHECK(!(empty_a == one));
	CHECK(empty_a != one);
	CHECK(empty_a < one);
	CHECK(empty_a <= one);
	CHECK(!(empty_a > one));
	CHECK(!(empty_a >= one));

	CHECK(!(one == empty_a));
	CHECK(one != empty_a);
	CHECK(!(one < empty_a));
	CHECK(!(one <= empty_a));
	CHECK(one > empty_a);
	CHECK(one >= empty_a);

	CHECK(one == one_copy);
	CHECK(one != two);
	CHECK(one < two);
	CHECK(one <= two);
	CHECK(one <= one_copy);
	CHECK(!(one > two));
	CHECK(!(one >= two));
	CHECK(two > one);
	CHECK(two >= one);
	CHECK(!(two < one));
	CHECK(!(two <= one));

	CHECK(empty_a == nullopt);
	CHECK(nullopt == empty_a);
	CHECK(!(empty_a != nullopt));
	CHECK(!(nullopt != empty_a));
	CHECK(!(empty_a < nullopt));
	CHECK(!(nullopt < empty_a));
	CHECK(empty_a <= nullopt);
	CHECK(nullopt <= empty_a);
	CHECK(!(empty_a > nullopt));
	CHECK(!(nullopt > empty_a));
	CHECK(empty_a >= nullopt);
	CHECK(nullopt >= empty_a);

	CHECK(!(one == nullopt));
	CHECK(!(nullopt == one));
	CHECK(one != nullopt);
	CHECK(nullopt != one);
	CHECK(!(one < nullopt));
	CHECK(nullopt < one);
	CHECK(!(one <= nullopt));
	CHECK(nullopt <= one);
	CHECK(one > nullopt);
	CHECK(!(nullopt > one));
	CHECK(one >= nullopt);
	CHECK(!(nullopt >= one));

	//optional against a raw value, both orders
	CHECK(!(empty_a == 1));
	CHECK(empty_a != 1);
	CHECK(empty_a < 1);
	CHECK(empty_a <= 1);
	CHECK(!(empty_a > 1));
	CHECK(!(empty_a >= 1));

	CHECK(!(1 == empty_a));
	CHECK(1 != empty_a);
	CHECK(!(1 < empty_a));
	CHECK(!(1 <= empty_a));
	CHECK(1 > empty_a);
	CHECK(1 >= empty_a);

	CHECK(one == 1);
	CHECK(1 == one);
	CHECK(one != 2);
	CHECK(2 != one);
	CHECK(one < 2);
	CHECK(2 > one);
	CHECK(one <= 1);
	CHECK(1 >= one);
	CHECK(two > 1);
	CHECK(1 < two);
	CHECK(two >= 2);
	CHECK(2 <= two);

	//heterogeneous optionals
	optional<long> two_long(2);
	CHECK(one == optional<long>(1));
	CHECK(one < two_long);
	CHECK(two_long > one);
	CHECK(one <= two_long);
	CHECK(two_long >= one);
	CHECK(one != two_long);

	//string optionals use comparator callability without special cases
	optional<std::string> text("abc");
	CHECK(text == std::string("abc"));
	CHECK(std::string("abc") == text);
	CHECK(text < std::string("abd"));
	CHECK(!(text > std::string("abd")));
	CHECK(optional<std::string>() < text);

	std::printf("compare: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
