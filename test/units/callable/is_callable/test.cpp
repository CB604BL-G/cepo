//is_callable detects basic calls, member calls through an object or a pointer,
//and rejects missing or mismatched arguments without hard errors.
#include "cepo/callable/is_callable.hpp"

#include <cstdio>
#include <type_traits>

namespace
{
	struct functor
	{
		int operator()(int) const
		{
			return 0;
		}
	};

	struct overloaded
	{
		int operator()(int) const
		{
			return 0;
		}

		int operator()(double) const
		{
			return 0;
		}
	};

	struct non_callable
	{};

	struct object
	{
		int method(int) const
		{
			return 0;
		}
	};

	int function(int)
	{
		return 0;
	}

	using member_pointer = int (object::*)(int) const;
}

static_assert(cepo::is_callable<functor, int>::value, "functor");
static_assert(!cepo::is_callable<functor>::value, "missing argument");
static_assert(!cepo::is_callable<functor, const char*>::value,
	"mismatched argument");
static_assert(cepo::is_callable<overloaded, int>::value, "overload int");
static_assert(cepo::is_callable<overloaded, double>::value, "overload double");
static_assert(cepo::is_callable<decltype(&function), int>::value,
	"function pointer");
static_assert(cepo::is_callable<member_pointer, object&, int>::value,
	"member by object");
static_assert(cepo::is_callable<member_pointer, object*, int>::value,
	"member by pointer");
static_assert(!cepo::is_callable<member_pointer, int, int>::value,
	"wrong object");
static_assert(!cepo::is_callable<non_callable>::value, "non-callable");

int main()
{
	std::printf("is_callable: ok\n");
	return 0;
}
