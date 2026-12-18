//Observers cover has_value and the explicit operator bool, all four value()
//and operator* overloads, operator->, and both value_or overloads. The static
//assertions pin down reference categories and the explicit bool conversion.
#include "cepo/optional.hpp"

#include <cstdio>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

using cepo::in_place;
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

	struct pair_int
	{
		int first;
		int second;

		pair_int(int a, int b) : first(a), second(b) {}
	};

	struct no_copy
	{
		int value;

		explicit no_copy(int v = 0) : value(v) {}
		no_copy(const no_copy&) = delete;
		no_copy(no_copy&& other) noexcept : value(other.value)
		{
			other.value = -1;
		}
		no_copy& operator=(const no_copy&) = delete;
		no_copy& operator=(no_copy&& other) noexcept
		{
			value = other.value;
			other.value = -1;
			return *this;
		}
	};

	template<typename O, typename U, typename = void>
	struct has_const_lref_value_or : std::false_type {};

	template<typename O, typename U>
	struct has_const_lref_value_or<O, U, decltype(void(
		std::declval<const O&>().value_or(std::declval<U>())))>
		: std::true_type {};

	template<typename O, typename U, typename = void>
	struct has_rref_value_or : std::false_type {};

	template<typename O, typename U>
	struct has_rref_value_or<O, U, decltype(void(
		std::declval<O&&>().value_or(std::declval<U>())))>
		: std::true_type {};
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(std::is_constructible<bool, const optional<int>&>::value,
	"explicit operator bool is usable in direct initialization");
static_assert(!std::is_convertible<const optional<int>&, bool>::value,
	"operator bool is explicit");
static_assert(std::is_same<
	decltype(std::declval<optional<int>&>().value()), int&>::value,
	"value() on lvalue returns T&");
static_assert(std::is_same<
	decltype(std::declval<const optional<int>&>().value()), const int&>::value,
	"value() on const lvalue returns const T&");
static_assert(std::is_same<
	decltype(std::declval<optional<int>&&>().value()), int&&>::value,
	"value() on rvalue returns T&&");
static_assert(std::is_same<
	decltype(std::declval<const optional<int>&&>().value()), const int&&>::value,
	"value() on const rvalue returns const T&&");
static_assert(std::is_same<
	decltype(*std::declval<optional<int>&>()), int&>::value,
	"operator* on lvalue returns T&");
static_assert(std::is_same<
	decltype(*std::declval<const optional<int>&>()), const int&>::value,
	"operator* on const lvalue returns const T&");
static_assert(std::is_same<
	decltype(*std::declval<optional<int>&&>()), int&&>::value,
	"operator* on rvalue returns T&&");
static_assert(std::is_same<
	decltype(*std::declval<const optional<int>&&>()), const int&&>::value,
	"operator* on const rvalue returns const T&&");
static_assert(std::is_same<
	decltype(std::declval<optional<pair_int>&>().operator->()), pair_int*>::value,
	"operator-> on lvalue returns T*");
static_assert(std::is_same<
	decltype(std::declval<const optional<pair_int>&>().operator->()),
	const pair_int*>::value,
	"operator-> on const lvalue returns const T*");
static_assert(has_const_lref_value_or<optional<int>, int>::value,
	"value_or on const lvalue");
static_assert(has_rref_value_or<optional<int>, int>::value,
	"value_or on rvalue");
static_assert(!has_const_lref_value_or<optional<no_copy>, no_copy>::value,
	"value_or const& is disabled for non-copy-constructible T");
static_assert(has_rref_value_or<optional<no_copy>, no_copy>::value,
	"value_or && is enabled for move-constructible T");

int main()
{
	optional<int> empty;
	CHECK(!empty.has_value());
	CHECK(!static_cast<bool>(empty));

	optional<int> value(5);
	CHECK(value.has_value());
	CHECK(static_cast<bool>(value));
	CHECK(value.value() == 5);
	value.value() = 6;
	CHECK(*value == 6);

	const optional<int>& const_value = value;
	CHECK(const_value.has_value());
	CHECK(const_value.value() == 6);
	CHECK(*const_value == 6);
	CHECK(const_value.operator->() == &value.value());

	int&& moved_ref = std::move(value).value();
	CHECK(&moved_ref == &value.value());
	int&& moved_target = std::move(value).value();
	moved_target = 7;
	CHECK(*value == 7);

	const int&& const_moved_ref = std::move(const_value).value();
	CHECK(&const_moved_ref == &value.value());
	CHECK(const_moved_ref == 7);

	optional<pair_int> pair(cepo::in_place, 3, 4);
	CHECK(pair->first == 3);
	CHECK(pair->second == 4);
	pair->second = 9;
	CHECK((*pair).second == 9);
	CHECK(pair.operator->() == &*pair);

	optional<int> empty_for_or;
	CHECK(empty_for_or.value_or(11) == 11);
	CHECK(empty_for_or.value_or({}) == 0);
	const optional<int> const_empty_for_or;
	CHECK(const_empty_for_or.value_or(12) == 12);

	optional<int> engaged_for_or(3);
	CHECK(engaged_for_or.value_or(11) == 3);
	const optional<int>& const_engaged_for_or = engaged_for_or;
	CHECK(const_engaged_for_or.value_or(11) == 3);
	CHECK(optional<int>(4).value_or(11) == 4);
	CHECK(optional<int>().value_or(13) == 13);

	optional<no_copy> move_only(in_place, 8);
	no_copy taken = std::move(move_only).value_or(no_copy(1));
	CHECK(taken.value == 8);
	optional<no_copy> empty_move_only;
	no_copy defaulted = std::move(empty_move_only).value_or(no_copy(2));
	CHECK(defaulted.value == 2);

	std::printf("observers: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
