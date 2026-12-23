//make_optional builds an engaged optional from a decayed value, from explicit
//constructor arguments (including an initializer_list), and forwards the
//constructor's noexcept condition.
#include "cepo/optional.hpp"

#include <cstdio>
#include <initializer_list>
#include <string>
#include <type_traits>
#include <utility>

using cepo::make_optional;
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

	struct two_args
	{
		int value;

		two_args(int a, int b) : value(a * 10 + b) {}
	};

	struct il_sum
	{
		int value;

		il_sum(std::initializer_list<int> il, int bonus) : value(bonus)
		{
			for (int x : il)
				value += x;
		}
	};

	struct throwing_construct
	{
		explicit throwing_construct(int) noexcept(false)
		{
			throw 1;
		}
	};
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(std::is_same<decltype(make_optional(5)), optional<int>>::value,
	"make_optional decay-copies a value");
static_assert(std::is_same<
	decltype(make_optional<two_args>(1, 2)), optional<two_args>>::value,
	"make_optional<T> builds an optional<T>");
static_assert(noexcept(make_optional<int>(1)),
	"make_optional forwards nothrow construction");
static_assert(!noexcept(make_optional<throwing_construct>(1)),
	"make_optional forwards throwing construction");
static_assert(noexcept(make_optional(1)),
	"make_optional value form forwards nothrow construction");

int main()
{
	auto five = make_optional(5);
	CHECK(five.has_value());
	CHECK(*five == 5);

	const int constant = 6;
	auto copied = make_optional(constant);
	static_assert(std::is_same<decltype(copied), optional<int>>::value,
		"make_optional decays const values");
	CHECK(copied.has_value());
	CHECK(*copied == 6);

	int lvalue = 7;
	auto from_lvalue = make_optional(lvalue);
	static_assert(std::is_same<decltype(from_lvalue), optional<int>>::value,
		"make_optional decays lvalue references");
	CHECK(from_lvalue.has_value());
	CHECK(*from_lvalue == 7);

	auto text = make_optional<std::string>("hello");
	CHECK(text.has_value());
	CHECK(*text == "hello");

	auto repeated = make_optional<std::string>(3, 'x');
	CHECK(repeated.has_value());
	CHECK(*repeated == "xxx");

	auto pair = make_optional<two_args>(4, 2);
	CHECK(pair.has_value());
	CHECK(pair->value == 42);

	auto initializer = make_optional<il_sum>({1, 2, 3}, 4);
	CHECK(initializer.has_value());
	CHECK(initializer->value == 10);

	auto literal = make_optional("hi");
	CHECK(literal.has_value());
	CHECK(std::string(*literal) == "hi");

	bool threw = false;
	try
	{
		make_optional<throwing_construct>(1);
	}
	catch (int)
	{
		threw = true;
	}
	CHECK(threw);

	std::printf("make_optional: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
