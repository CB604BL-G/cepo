//cepo::call covers basic calls, function pointers and lambdas, pointer-to-
//member calls through an object or a pointer, void and non-void results,
//forwarding and conditional noexcept.
#include "cepo/callable/call.hpp"

#include <cstdio>
#include <type_traits>
#include <utility>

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

	int add(int a, int b)
	{
		return a + b;
	}

	void store(int& destination, int value)
	{
		destination = value;
	}

	struct functor
	{
		int base;

		explicit functor(int b = 0) : base(b) {}

		int operator()(int value) const
		{
			return base + value;
		}
	};

	struct object
	{
		int value;

		explicit object(int v = 0) : value(v) {}

		int method(int extra) const
		{
			return value + extra;
		}

		void assign(int v)
		{
			value = v;
		}
	};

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

	struct rvalue_consumer
	{
		int operator()(int&& value) const
		{
			return value;
		}
	};
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(std::is_same<
	decltype(cepo::call(std::declval<functor>(), 1)), int>::value,
	"basic call returns int");
static_assert(std::is_same<
	decltype(cepo::call(std::declval<void (*)(int&, int)>(),
		std::declval<int&>(), std::declval<int>())), void>::value,
	"void function pointer call");
static_assert(std::is_same<
	decltype(cepo::call(std::declval<int (object::*)(int) const>(),
		std::declval<object&>(), std::declval<int>())), int>::value,
	"member pointer by object returns int");
static_assert(std::is_same<
	decltype(cepo::call(std::declval<void (object::*)(int)>(),
		std::declval<object&>(), std::declval<int>())), void>::value,
	"member pointer by object can return void");
static_assert(std::is_same<
	decltype(cepo::call(std::declval<int (object::*)(int) const>(),
		std::declval<object*>(), std::declval<int>())), int>::value,
	"member pointer by pointer returns int");
static_assert(noexcept(cepo::call(noexcept_functor(), 1)),
	"noexcept functor propagates noexcept");
static_assert(!noexcept(cepo::call(throwing_functor(), 1)),
	"throwing functor does not propagate noexcept");

int main()
{
	CHECK(cepo::call(add, 2, 3) == 5);
	CHECK(cepo::call(&add, 4, 5) == 9);

	int stored = 0;
	cepo::call(store, stored, 7);
	CHECK(stored == 7);
	cepo::call(&store, stored, 8);
	CHECK(stored == 8);

	CHECK(cepo::call(functor(10), 3) == 13);

	auto lambda = [](int a, int b) { return a * b; };
	CHECK(cepo::call(lambda, 6, 7) == 42);

	object obj(4);
	const object& const_obj = obj;
	CHECK(cepo::call(&object::method, obj, 5) == 9);
	CHECK(cepo::call(&object::method, const_obj, 6) == 10);
	CHECK(cepo::call(&object::method, &obj, 7) == 11);
	CHECK(cepo::call(&object::method, &const_obj, 8) == 12);

	cepo::call(&object::assign, obj, 20);
	CHECK(obj.value == 20);
	cepo::call(&object::assign, &obj, 21);
	CHECK(obj.value == 21);

	int forwarded = 17;
	CHECK(cepo::call(rvalue_consumer(), std::move(forwarded)) == 17);

	std::printf("call: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
