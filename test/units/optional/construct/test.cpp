//optional construction covers the disengaged states (default and nullopt),
//value and in_place construction (including initializer_list), converting
//constructors from other optionals, and the copy/move special members.
//It also checks implicit versus explicit construction and that in_place_t is
//reserved for the in_place constructors rather than consumed as a value.
#include "cepo/optional.hpp"

#include <cstdio>
#include <initializer_list>
#include <string>
#include <type_traits>
#include <utility>

using cepo::in_place;
using cepo::nullopt;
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

	struct args_sum
	{
		int value;

		args_sum(int a, int b) : value(a + b) {}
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

	struct tag_constructed
	{
		int kind;

		tag_constructed() : kind(0) {}
		explicit tag_constructed(cepo::in_place_t) : kind(1) {}
	};

	struct counted
	{
		static int live;
		static int copies;
		static int moves;
		int value;

		explicit counted(int v = 0) : value(v)
		{
			++live;
		}

		counted(const counted& other) : value(other.value)
		{
			++live;
			++copies;
		}

		counted(counted&& other) noexcept : value(other.value)
		{
			other.value = -1;
			++live;
			++moves;
		}

		~counted()
		{
			--live;
		}
	};

	int counted::live = 0;
	int counted::copies = 0;
	int counted::moves = 0;
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(std::is_default_constructible<optional<int>>::value,
	"default construction");
static_assert(std::is_nothrow_default_constructible<optional<int>>::value,
	"default construction is noexcept");
static_assert(std::is_constructible<optional<int>, cepo::nullopt_t>::value,
	"nullopt construction");
static_assert(std::is_convertible<cepo::nullopt_t, optional<int>>::value,
	"nullopt construction is implicit");
static_assert(std::is_nothrow_constructible<optional<int>, cepo::nullopt_t>::value,
	"nullopt construction is noexcept");
static_assert(std::is_convertible<int, optional<implicit_from_int>>::value,
	"implicit value construction");
static_assert(std::is_constructible<optional<explicit_from_int>, int>::value,
	"explicit value construction exists");
static_assert(!std::is_convertible<int, optional<explicit_from_int>>::value,
	"explicit value construction is not implicit");
static_assert(std::is_constructible<
	optional<args_sum>, cepo::in_place_t, int, int>::value,
	"in_place construction");
static_assert(std::is_constructible<
	optional<il_sum>, cepo::in_place_t, std::initializer_list<int>, int>::value,
	"initializer_list in_place construction");
static_assert(!std::is_constructible<optional<args_sum>, cepo::in_place_t>::value,
	"in_place construction checks constructibility");
static_assert(std::is_convertible<
	const optional<int>&, optional<long>>::value,
	"copy-converting construction");
static_assert(std::is_convertible<
	optional<int>&&, optional<long>>::value,
	"move-converting construction");
static_assert(std::is_constructible<
	optional<explicit_from_int>, optional<int>>::value,
	"explicit converting constructor exists");
static_assert(!std::is_convertible<
	const optional<int>&, optional<explicit_from_int>>::value,
	"explicit converting constructor is not implicit");
static_assert(std::is_convertible<
	const optional<int>&, optional<bool>>::value,
	"optional<int> converts to optional<bool> through the contained value");

int main()
{
	optional<int> empty;
	CHECK(!empty.has_value());

	optional<int> none(nullopt);
	CHECK(!none.has_value());

	optional<int> five(5);
	CHECK(five.has_value());
	CHECK(*five == 5);

	optional<std::string> text("hello");
	CHECK(text.has_value());
	CHECK(*text == "hello");

	optional<implicit_from_int> implicit_holder = 6;
	CHECK(implicit_holder.has_value());
	CHECK(implicit_holder->value == 6);

	optional<explicit_from_int> explicit_holder(in_place, 7);
	CHECK(explicit_holder.has_value());
	CHECK(explicit_holder->value == 7);

	optional<args_sum> sum(in_place, 2, 3);
	CHECK(sum.has_value());
	CHECK(sum->value == 5);

	optional<il_sum> initializer(in_place, {1, 2, 3}, 10);
	CHECK(initializer.has_value());
	CHECK(initializer->value == 16);

	//in_place is reserved for the in_place constructors even when T itself
	//has a constructor taking in_place_t.
	optional<tag_constructed> tagged(in_place);
	CHECK(tagged.has_value());
	CHECK(tagged->kind == 0);

	optional<int> source(9);
	optional<long> copy_converted(source);
	CHECK(copy_converted.has_value());
	CHECK(*copy_converted == 9);

	optional<long> move_converted(optional<int>(4));
	CHECK(move_converted.has_value());
	CHECK(*move_converted == 4);

	optional<explicit_from_int> explicit_converted(source);
	CHECK(explicit_converted.has_value());
	CHECK(explicit_converted->value == 9);

	optional<bool> bool_from_zero(optional<int>(0));
	CHECK(bool_from_zero.has_value());
	CHECK(!*bool_from_zero);

	optional<int> no_source;
	optional<long> no_destination(no_source);
	CHECK(!no_destination.has_value());
	optional<long> no_moved{optional<int>()};
	CHECK(!no_moved.has_value());

	optional<const int> const_value(in_place, 12);
	CHECK(const_value.has_value());
	CHECK(*const_value == 12);
	optional<const int> const_copy(const_value);
	CHECK(const_copy.has_value());
	CHECK(*const_copy == 12);

	counted::live = 0;
	counted::copies = 0;
	counted::moves = 0;
	{
		optional<counted> original(in_place, 3);
		CHECK(original.has_value());
		CHECK(counted::live == 1);

		optional<counted> copy(original);
		CHECK(copy.has_value());
		CHECK(copy->value == 3);
		CHECK(counted::live == 2);
		CHECK(counted::copies == 1);

		optional<counted> moved(std::move(copy));
		CHECK(moved.has_value());
		CHECK(moved->value == 3);
		CHECK(copy.has_value());
		CHECK(copy->value == -1);
		CHECK(counted::live == 3);
		CHECK(counted::moves == 1);
	}
	CHECK(counted::live == 0);

	std::printf("construct: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
