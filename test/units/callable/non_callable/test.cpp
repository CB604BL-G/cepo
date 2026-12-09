//A type the traits cannot describe has no members at all. Detection then
//reports false, and the failure stays a substitution failure instead of
//turning the whole compilation into an error.
//
//The probe uses overload resolution rather than cepo::void_t: void_t has its
//own item, and an item must not lean on another component under test, or a
//single fault would fail both and point at neither.
#include "cepo/callable/traits.hpp"

#include <cstdio>
#include <type_traits>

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

template<typename T>
auto probe(int) -> decltype(
	static_cast<typename cepo::callable_traits<T>::return_type*>(nullptr),
	std::true_type{});

template<typename T>
std::false_type probe(...);

template<typename T>
struct has_return_type : decltype(probe<T>(0)) {};

struct not_callable {};

struct overloaded_operator
{
	void operator()();
	void operator()(int);
};

struct templated_operator
{
	template<typename T>
	void operator()(T);
};

int main()
{
	CHECK((!has_return_type<int>::value));
	CHECK((!has_return_type<void>::value));
	CHECK((!has_return_type<not_callable>::value));

	//An overloaded or templated operator() has no single address, so the
	//traits has nothing to describe and must stay empty.
	CHECK((!has_return_type<overloaded_operator>::value));
	CHECK((!has_return_type<templated_operator>::value));

	//The same probe still finds the callables it is supposed to find, so the
	//checks above fail for the right reason and not because the probe is
	//broken.
	CHECK((has_return_type<void(int)>::value));
	CHECK((has_return_type<void (not_callable::*)()>::value));

	std::printf("callable.non_callable: ok\n");
	return g_fail ? 1 : 0;
}
