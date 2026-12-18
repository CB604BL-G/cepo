//is_nothrow_callable reports noexcept only for expressions whose noexcept can
//be observed in C++11 (functors and lambdas). A false result covers both
//"not callable" and "callable but potentially throwing".
#include "cepo/callable/call.hpp"
#include "cepo/callable/is_nothrow_callable.hpp"

#include <cstdio>
#include <type_traits>

namespace
{
	struct noexcept_functor
	{
		int operator()(int value) const noexcept
		{
			return value;
		}
	};

	struct throwing_functor
	{
		int operator()(int value) const
		{
			return value;
		}
	};

	struct non_callable
	{};

	struct object
	{
		int method(int) const noexcept
		{
			return 0;
		}
	};
}

static_assert(cepo::is_nothrow_callable<noexcept_functor, int>::value,
	"noexcept functor");
static_assert(!cepo::is_nothrow_callable<throwing_functor, int>::value,
	"throwing functor");
static_assert(!cepo::is_nothrow_callable<non_callable>::value,
	"non-callable reports false");
static_assert(!cepo::is_nothrow_callable<
	decltype(&object::method), object&, int>::value,
	"member pointer noexcept is not observable under C++11");
static_assert(noexcept(cepo::call(noexcept_functor(), 1)),
	"call propagates noexcept functor");
static_assert(!noexcept(cepo::call(throwing_functor(), 1)),
	"call is potentially throwing for throwing functor");

int main()
{
	std::printf("is_nothrow_callable: ok\n");
	return 0;
}
