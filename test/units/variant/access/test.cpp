//Payload access has to preserve value category and cv-qualification, reject a
//wrong alternative with bad_variant_access, and leave get_if free of throws.
//get<T> compares alternatives exactly, holds_alternative and the type traits
//follow the same index lookup, and a valueless variant must fail every check.
#include "cepo/variant.hpp"

#include <cstdio>
#include <exception>
#include <string>
#include <type_traits>
#include <utility>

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

	struct throwing_payload
	{
		static bool should_throw;
		int value;

		explicit throwing_payload(int v) : value(v)
		{
			if (should_throw)
				throw 1;
		}
	};

	bool throwing_payload::should_throw = false;

	struct move_only_payload
	{
		int value;

		explicit move_only_payload(int v) : value(v) {}
		move_only_payload(const move_only_payload&) = delete;
		move_only_payload& operator=(const move_only_payload&) = delete;

		move_only_payload(move_only_payload&& other) noexcept
			: value(other.value)
		{
			other.value = -1;
		}

		move_only_payload& operator=(move_only_payload&& other) noexcept
		{
			value = other.value;
			other.value = -1;
			return *this;
		}
	};

	using value_variant = variant<int, std::string>;
	using mixed_variant = variant<const int, int>;
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

//variant_size covers every cv-qualified variant type.
static_assert(cepo::variant_size<value_variant>::value == 2, "variant_size");
static_assert(cepo::variant_size<const value_variant>::value == 2, "const variant_size");
static_assert(cepo::variant_size<volatile value_variant>::value == 2, "volatile variant_size");
static_assert(cepo::variant_size<const volatile value_variant>::value == 2,
	"const volatile variant_size");

//variant_alternative propagates cv-qualification onto the selected alternative.
static_assert(std::is_same<cepo::variant_alternative<0, value_variant>::type, int>::value,
	"first alternative");
static_assert(std::is_same<cepo::variant_alternative<1, value_variant>::type, std::string>::value,
	"second alternative");
static_assert(std::is_same<cepo::variant_alternative<0, const value_variant>::type,
	const int>::value, "const alternative");
static_assert(std::is_same<cepo::variant_alternative<1, volatile value_variant>::type,
	volatile std::string>::value, "volatile alternative");
static_assert(std::is_same<cepo::variant_alternative<0, const volatile value_variant>::type,
	const volatile int>::value, "const volatile alternative");

//get returns references that follow the cv-qualification and value category.
static_assert(std::is_same<decltype(cepo::get<0>(std::declval<value_variant&>())), int&>::value,
	"get<0> lvalue");
static_assert(std::is_same<decltype(cepo::get<1>(std::declval<const value_variant&>())),
	const std::string&>::value, "get<1> const lvalue");
static_assert(std::is_same<decltype(cepo::get<1>(std::declval<value_variant&&>())),
	std::string&&>::value, "get<1> rvalue");
static_assert(std::is_same<decltype(cepo::get<0>(std::declval<const value_variant&&>())),
	const int&&>::value, "get<0> const rvalue");
static_assert(std::is_same<decltype(cepo::get<int>(std::declval<value_variant&>())), int&>::value,
	"get<T> lvalue");
static_assert(std::is_same<decltype(cepo::get<std::string>(std::declval<const value_variant&>())),
	const std::string&>::value, "get<T> const lvalue");
static_assert(std::is_same<decltype(cepo::get<int>(std::declval<value_variant&&>())),
	int&&>::value, "get<T> rvalue");
static_assert(std::is_same<decltype(cepo::get<int>(std::declval<const value_variant&&>())),
	const int&&>::value, "get<T> const rvalue");
static_assert(!noexcept(cepo::get<0>(std::declval<value_variant&>())),
	"get can throw bad_variant_access");

//get_if returns nullable pointers, never throws, and stays const-correct.
static_assert(std::is_same<decltype(cepo::get_if<0>(std::declval<value_variant*>())),
	int*>::value, "get_if<0> pointer");
static_assert(std::is_same<decltype(cepo::get_if<1>(std::declval<const value_variant*>())),
	const std::string*>::value, "get_if<1> const pointer");
static_assert(std::is_same<decltype(cepo::get_if<int>(std::declval<value_variant*>())),
	int*>::value, "get_if<T> pointer");
static_assert(std::is_same<decltype(cepo::get_if<std::string>(
	std::declval<const value_variant*>())), const std::string*>::value,
	"get_if<T> const pointer");
static_assert(noexcept(cepo::get_if<0>(std::declval<value_variant*>())),
	"get_if is noexcept");
static_assert(noexcept(cepo::holds_alternative<int>(std::declval<const value_variant&>())),
	"holds_alternative is noexcept");

int main()
{
	value_variant v(5);
	CHECK(v.index() == 0);
	CHECK(cepo::holds_alternative<int>(v));
	CHECK(!cepo::holds_alternative<std::string>(v));
	CHECK(cepo::get<0>(v) == 5);
	CHECK(cepo::get<int>(v) == 5);
	CHECK(&cepo::get<0>(v) == cepo::get_if<0>(&v));
	CHECK(&cepo::get<int>(v) == cepo::get_if<int>(&v));

	CHECK(cepo::get_if<0>(&v) != nullptr);
	CHECK(*cepo::get_if<0>(&v) == 5);
	CHECK(cepo::get_if<1>(&v) == nullptr);
	CHECK(cepo::get_if<std::string>(&v) == nullptr);

	value_variant* null_variant = nullptr;
	CHECK(cepo::get_if<0>(null_variant) == nullptr);
	CHECK(cepo::get_if<int>(null_variant) == nullptr);
	CHECK(cepo::get_if<1>(static_cast<const value_variant*>(nullptr)) == nullptr);

	const value_variant& cv = v;
	CHECK(cepo::get<0>(cv) == 5);
	CHECK(cepo::get<int>(cv) == 5);
	CHECK(cepo::get_if<0>(&cv) != nullptr);
	CHECK(*cepo::get_if<0>(&cv) == 5);
	CHECK(&cepo::get<int>(cv) == cepo::get_if<int>(&cv));
	CHECK(cepo::get_if<1>(&cv) == nullptr);

	int* writable = cepo::get_if<int>(&v);
	CHECK(writable != nullptr);
	*writable = 9;
	CHECK(cepo::get<int>(v) == 9);
	CHECK(cepo::get<0>(v) == 9);

	bool caught = false;
	try
	{
		(void)cepo::get<1>(v);
	}
	catch (const cepo::bad_variant_access& error)
	{
		caught = true;
		CHECK(error.what() != nullptr);
		CHECK(std::string(error.what()).size() > 0);
	}
	CHECK(caught);

	caught = false;
	try
	{
		(void)cepo::get<std::string>(v);
	}
	catch (const cepo::bad_variant_access&)
	{
		caught = true;
	}
	CHECK(caught);

	caught = false;
	try
	{
		(void)cepo::get<1>(cv);
	}
	catch (const std::exception&)
	{
		caught = true;
	}
	CHECK(caught);

	v = std::string("cepo");
	CHECK(v.index() == 1);
	CHECK(!cepo::holds_alternative<int>(v));
	CHECK(cepo::holds_alternative<std::string>(v));
	CHECK(cepo::get<1>(v) == "cepo");
	CHECK(cepo::get<std::string>(v) == "cepo");
	CHECK(cepo::get_if<0>(&v) == nullptr);
	CHECK(cepo::get_if<int>(&v) == nullptr);
	CHECK(cepo::get_if<1>(&v) != nullptr);
	CHECK(*cepo::get_if<std::string>(&v) == "cepo");
	CHECK(cepo::get_if<1>(&cv) != nullptr);
	CHECK(*cepo::get_if<1>(&cv) == "cepo");

	caught = false;
	try
	{
		(void)cepo::get<0>(v);
	}
	catch (const cepo::bad_variant_access&)
	{
		caught = true;
	}
	CHECK(caught);

	//int and const int are distinct alternatives; get<T> must not mix them up.
	mixed_variant mixed;
	CHECK(mixed.index() == 0);
	CHECK(cepo::holds_alternative<const int>(mixed));
	CHECK(!cepo::holds_alternative<int>(mixed));
	CHECK(cepo::get<const int>(mixed) == 0);
	CHECK(cepo::get_if<const int>(&mixed) != nullptr);
	CHECK(cepo::get_if<int>(&mixed) == nullptr);
	mixed.emplace<1>(6);
	CHECK(cepo::holds_alternative<int>(mixed));
	CHECK(!cepo::holds_alternative<const int>(mixed));
	CHECK(cepo::get<int>(mixed) == 6);
	CHECK(cepo::get_if<int>(&mixed) != nullptr);
	CHECK(cepo::get_if<const int>(&mixed) == nullptr);
	mixed.emplace<const int>(8);
	CHECK(cepo::holds_alternative<const int>(mixed));
	CHECK(cepo::get<const int>(mixed) == 8);
	CHECK(cepo::get_if<const int>(&mixed) != nullptr);
	CHECK(*cepo::get_if<const int>(&mixed) == 8);

	//An rvalue get returns an rvalue reference without moving the payload out.
	using move_variant = variant<move_only_payload, int>;
	move_variant mv(move_only_payload(7));
	CHECK(mv.index() == 0);
	static_assert(std::is_same<decltype(cepo::get<move_only_payload>(std::move(mv))),
		move_only_payload&&>::value, "move-only get<T> rvalue");
	CHECK(cepo::get_if<0>(&mv) != nullptr);
	move_only_payload taken(std::move(cepo::get<move_only_payload>(std::move(mv))));
	CHECK(taken.value == 7);
	CHECK(mv.index() == 0);
	CHECK(cepo::get<0>(mv).value == -1);
	const move_variant& cmv = mv;
	static_assert(std::is_same<decltype(cepo::get<move_only_payload>(std::move(cmv))),
		const move_only_payload&&>::value, "move-only get<T> const rvalue");

	using broken_variant = variant<throwing_payload, int>;
	broken_variant broken(5);
	throwing_payload::should_throw = true;
	bool threw = false;
	try
	{
		broken.emplace<0>(1);
	}
	catch (int)
	{
		threw = true;
	}
	throwing_payload::should_throw = false;
	CHECK(threw);
	CHECK(broken.is_valueless_by_exception());
	CHECK(broken.index() == cepo::variant_npos);
	CHECK(!cepo::holds_alternative<throwing_payload>(broken));
	CHECK(!cepo::holds_alternative<int>(broken));
	CHECK(cepo::get_if<0>(&broken) == nullptr);
	CHECK(cepo::get_if<1>(&broken) == nullptr);
	CHECK(cepo::get_if<throwing_payload>(&broken) == nullptr);
	CHECK(cepo::get_if<int>(&broken) == nullptr);

	caught = false;
	try
	{
		(void)cepo::get<0>(broken);
	}
	catch (const cepo::bad_variant_access&)
	{
		caught = true;
	}
	CHECK(caught);

	caught = false;
	try
	{
		(void)cepo::get<int>(broken);
	}
	catch (const cepo::bad_variant_access&)
	{
		caught = true;
	}
	CHECK(caught);

	const broken_variant& cbroken = broken;
	caught = false;
	try
	{
		(void)cepo::get<0>(cbroken);
	}
	catch (const cepo::bad_variant_access&)
	{
		caught = true;
	}
	CHECK(caught);

	std::printf("access: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
