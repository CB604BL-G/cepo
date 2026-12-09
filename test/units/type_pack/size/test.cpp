//size reports how many types the pack holds, including the empty pack, and
//stays usable when it is odr-used through a reference.
#include "cepo/utility/type_pack.hpp"

#include <cstddef>
#include <cstdio>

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

int main()
{
	CHECK(cepo::type_pack<>::size == 0);
	CHECK(cepo::type_pack<int>::size == 1);
	//The parentheses are there because the macro would otherwise split on
	//the commas inside the template argument list.
	CHECK((cepo::type_pack<int, char, long, void>::size == 4));

	//Binding size to a reference odr-uses it. Without the out-of-class
	//definition guarded by __cpp_inline_variables this would be a link error
	//rather than a failed check, so the line below covers that definition.
	const std::size_t& odr_used = cepo::type_pack<int, char>::size;
	CHECK(odr_used == 2);

	std::printf("type_pack.size: ok\n");
	return g_fail ? 1 : 0;
}
