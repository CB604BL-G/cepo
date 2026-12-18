//call_result reports the result type of a call. A non-callable expression is
//SFINAE-friendly: value is false and type is a void sentinel.
#include "cepo/callable/call_result.hpp"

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

	struct void_functor
	{
		void operator()() const
		{}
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

	using member_pointer = int (object::*)(int) const;
}

static_assert(cepo::call_result<functor, int>::value, "callable value");
static_assert(std::is_same<
	cepo::call_result<functor, int>::type, int>::value,
	"callable result type");
static_assert(!cepo::call_result<functor, const char*>::value,
	"wrong argument type is not callable");
static_assert(std::is_same<
	cepo::call_result<functor, const char*>::type, void>::value,
	"wrong argument type yields sentinel");
static_assert(cepo::call_result<void_functor>::value,
	"void-returning callable is callable");
static_assert(std::is_same<
	cepo::call_result<void_functor>::type, void>::value,
	"genuine void result");
static_assert(!cepo::call_result<non_callable>::value,
	"non-callable value");
static_assert(std::is_same<
	cepo::call_result<non_callable>::type, void>::value,
	"non-callable sentinel");
static_assert(std::is_same<
	cepo::call_result<member_pointer, object&, int>::type, int>::value,
	"member pointer by object");
static_assert(std::is_same<
	cepo::call_result<member_pointer, object*, int>::type, int>::value,
	"member pointer by pointer");

int main()
{
	std::printf("call_result: ok\n");
	return 0;
}
