//Compile-time contract: value and converting constructors/assignments follow
//constructibility, convertibility and explicitness; special members follow T;
//default construction, value() and emplace() noexcept rules are pinned down.
#include "cepo/optional.hpp"

#include <exception>
#include <type_traits>
#include <utility>

using cepo::nullopt;
using cepo::optional;

namespace
{
	struct implicit_from_int
	{
		int value;

		implicit_from_int(int v) : value(v) {}
	};

	struct explicit_from_int
	{
		int value;

		explicit explicit_from_int(int v) : value(v) {}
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

	struct throwing_default
	{
		throwing_default() noexcept(false) {}
	};

	struct throwing_copy
	{
		throwing_copy() {}
		throwing_copy(const throwing_copy&) noexcept(false) {}
		throwing_copy(throwing_copy&&) noexcept(false) {}
		throwing_copy& operator=(const throwing_copy&) noexcept(false)
		{
			return *this;
		}
		throwing_copy& operator=(throwing_copy&&) noexcept(false)
		{
			return *this;
		}
	};

	struct throwing_destructor
	{
		~throwing_destructor() noexcept(false) {}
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

//value construction
static_assert(std::is_convertible<int, optional<int>>::value, "implicit int");
static_assert(std::is_convertible<int, optional<implicit_from_int>>::value,
	"implicit conversion into T");
static_assert(std::is_constructible<optional<explicit_from_int>, int>::value,
	"explicit constructor exists");
static_assert(!std::is_convertible<int, optional<explicit_from_int>>::value,
	"explicit constructor is not implicit");
static_assert(std::is_nothrow_constructible<optional<int>, int>::value,
	"value constructor noexcept follows T");
static_assert(std::is_constructible<optional<int>, cepo::nullopt_t>::value,
	"nullopt construction exists");
static_assert(std::is_constructible<optional<int>, cepo::in_place_t>::value,
	"in_place construction exists");

//converting construction
static_assert(std::is_convertible<const optional<int>&, optional<long>>::value,
	"copy-converting constructor");
static_assert(std::is_convertible<optional<int>&&, optional<long>>::value,
	"move-converting constructor");
static_assert(std::is_constructible<
	optional<explicit_from_int>, const optional<int>&>::value,
	"explicit converting constructor exists");
static_assert(!std::is_convertible<
	const optional<int>&, optional<explicit_from_int>>::value,
	"explicit converting constructor is not implicit");
static_assert(std::is_convertible<const optional<int>&, optional<bool>>::value,
	"converting to optional<bool> reads the contained value");

//assignment
static_assert(std::is_assignable<optional<int>&, int>::value, "value assign");
static_assert(std::is_assignable<optional<int>&, cepo::nullopt_t>::value,
	"nullopt assign");
static_assert(!std::is_assignable<optional<const int>&, int>::value,
	"const T is not assignable");
static_assert(std::is_assignable<optional<long>&, optional<int>>::value,
	"converting assignment");
static_assert(!std::is_assignable<optional<const long>&, optional<int>>::value,
	"converting assignment into const T is rejected");

//special members
static_assert(std::is_copy_constructible<optional<int>>::value, "copy ctor");
static_assert(std::is_move_constructible<optional<int>>::value, "move ctor");
static_assert(std::is_trivially_copy_constructible<optional<int>>::value,
	"trivial copy ctor for trivial T");
static_assert(std::is_trivially_move_constructible<optional<int>>::value,
	"trivial move ctor for trivial T");
static_assert(std::is_trivially_destructible<optional<int>>::value,
	"trivial destructor for trivial T");
static_assert(!std::is_copy_constructible<optional<no_copy>>::value,
	"no_copy disables copy construction");
static_assert(std::is_move_constructible<optional<no_copy>>::value,
	"no_copy keeps move construction");
static_assert(!std::is_copy_assignable<optional<no_copy>>::value,
	"no_copy disables copy assignment");
static_assert(std::is_move_assignable<optional<no_copy>>::value,
	"no_copy keeps move assignment");
static_assert(std::is_copy_constructible<optional<const int>>::value,
	"const T can be copied");
static_assert(!std::is_copy_assignable<optional<const int>>::value,
	"const T cannot be copy-assigned");
static_assert(!std::is_move_assignable<optional<const int>>::value,
	"const T cannot be move-assigned");

//noexcept
static_assert(std::is_nothrow_default_constructible<
	optional<throwing_default>>::value,
	"default construction is disengaged and unconditionally noexcept");
static_assert(std::is_nothrow_destructible<
	optional<throwing_destructor>>::value,
	"destruction is unconditionally noexcept");
static_assert(!std::is_nothrow_copy_constructible<
	optional<throwing_copy>>::value,
	"copy construction follows T");
static_assert(!std::is_nothrow_copy_assignable<
	optional<throwing_copy>>::value,
	"copy assignment follows T");
static_assert(noexcept(std::declval<optional<int>&>().emplace(1)),
	"emplace noexcept follows construction");
static_assert(!noexcept(std::declval<optional<int>&>().value_or(0)),
	"value_or is not declared noexcept");
static_assert(noexcept(std::declval<optional<int>&>().reset()),
	"reset is noexcept");
static_assert(noexcept(std::declval<const optional<int>&>().has_value()),
	"has_value is noexcept");
static_assert(noexcept(static_cast<bool>(std::declval<const optional<int>&>())),
	"operator bool is noexcept");

//value_or availability
static_assert(!has_const_lref_value_or<optional<no_copy>, no_copy>::value,
	"const lvalue value_or requires copy construction");
static_assert(has_rref_value_or<optional<no_copy>, no_copy>::value,
	"rvalue value_or only requires move construction");

int main()
{
	return 0;
}
