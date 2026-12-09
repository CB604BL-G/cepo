//class_type answers two questions at once: whether the callable carries a
//class, and which one. The presence is the signal, so a probe reads it by
//member detection. A class declaring operator() reports that class, which is
//the base when operator() is inherited, and the closure type for a lambda.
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
	static_cast<typename cepo::callable_traits<T>::class_type*>(nullptr),
	std::true_type{});

template<typename T>
std::false_type probe(...);

template<typename T>
struct has_class_type : decltype(probe<T>(0)) {};

struct base
{
	void operator()();
};

struct derived : base {};

int main()
{
	auto lambda = []() {};
	using lambda_type = decltype(lambda);

	CHECK((has_class_type<lambda_type>::value));
	CHECK((std::is_same<
		cepo::callable_traits<lambda_type>::class_type, lambda_type>::value));

	//operator() inherited from base: the traits reports base, not derived,
	//because base is the class the member function belongs to.
	CHECK((has_class_type<derived>::value));
	CHECK((std::is_same<cepo::callable_traits<derived>::class_type, base>::value));

	//Nothing to report: no member function, hence no class type.
	CHECK((!has_class_type<void(int)>::value));
	CHECK((!has_class_type<void(*)(int)>::value));
	CHECK((!has_class_type<int>::value));

	std::printf("callable.class_type: ok\n");
	return g_fail ? 1 : 0;
}
