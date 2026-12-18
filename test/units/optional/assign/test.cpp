//Assignment covers assignment from a value and from nullopt, copy and move
//assignment across every engaged/disengaged combination, converting
//assignment from optional<U>, and self copy-assignment. The static assertions
//pin down availability and noexcept propagation for assignable and const types.
#include "cepo/optional.hpp"

#include <cstdio>
#include <string>
#include <type_traits>
#include <utility>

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
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(std::is_copy_assignable<optional<int>>::value,
	"int optional is copy-assignable");
static_assert(std::is_move_assignable<optional<int>>::value,
	"int optional is move-assignable");
static_assert(!std::is_copy_assignable<optional<const int>>::value,
	"const int optional is not copy-assignable");
static_assert(!std::is_move_assignable<optional<const int>>::value,
	"const int optional is not move-assignable");
static_assert(std::is_assignable<optional<int>&, cepo::nullopt_t>::value,
	"nullopt assignment");
static_assert(std::is_assignable<optional<int>&, int>::value,
	"value assignment");
static_assert(!std::is_assignable<optional<const int>&, int>::value,
	"const optional cannot be assigned a value");
static_assert(std::is_assignable<optional<long>&, optional<int>>::value,
	"converting optional assignment");
static_assert(!std::is_assignable<
	optional<const long>&, optional<int>>::value,
	"const optional converting assignment is rejected");
static_assert(std::is_move_assignable<optional<no_copy>>::value,
	"move-only optional is move-assignable");
static_assert(!std::is_copy_assignable<optional<no_copy>>::value,
	"move-only optional is not copy-assignable");
static_assert(std::is_nothrow_copy_assignable<optional<int>>::value,
	"int optional copy assignment is noexcept");
static_assert(!std::is_nothrow_copy_assignable<optional<std::string>>::value,
	"string optional copy assignment is not noexcept");

int main()
{
	optional<int> value;
	CHECK(!value.has_value());

	value = 42;
	CHECK(value.has_value());
	CHECK(*value == 42);

	value = 43;
	CHECK(value.has_value());
	CHECK(*value == 43);

	optional<int>& chained = (value = nullopt);
	CHECK(&chained == &value);
	CHECK(!value.has_value());

	value = 7;
	CHECK(value.has_value());
	CHECK(*value == 7);

	optional<int> engaged_source(5);
	optional<int> engaged_destination(1);
	engaged_destination = engaged_source;
	CHECK(engaged_destination.has_value());
	CHECK(*engaged_destination == 5);
	CHECK(engaged_source.has_value());
	CHECK(*engaged_source == 5);

	optional<int> empty_destination;
	empty_destination = engaged_source;
	CHECK(empty_destination.has_value());
	CHECK(*empty_destination == 5);

	optional<int> empty_source;
	engaged_destination = empty_source;
	CHECK(!engaged_destination.has_value());
	empty_destination = empty_source;
	CHECK(!empty_destination.has_value());

	engaged_destination = engaged_source;
	CHECK(engaged_destination.has_value());
	CHECK(*engaged_destination == 5);

	//self copy-assignment keeps the value
	optional<int> self(11);
	self = self;
	CHECK(self.has_value());
	CHECK(*self == 11);

	optional<std::string> text_from("hello");
	optional<std::string> text_to("x");
	text_to = std::move(text_from);
	CHECK(text_to.has_value());
	CHECK(*text_to == "hello");

	optional<std::string> empty_text;
	text_to = std::move(empty_text);
	CHECK(!text_to.has_value());

	optional<long> converted;
	converted = optional<int>(8);
	CHECK(converted.has_value());
	CHECK(*converted == 8);

	optional<long>& converted_ref = (converted = optional<int>(9));
	CHECK(&converted_ref == &converted);
	CHECK(converted.has_value());
	CHECK(*converted == 9);

	optional<int> empty_int;
	converted = empty_int;
	CHECK(!converted.has_value());

	optional<long> long_engaged(3);
	long_engaged = optional<int>(12);
	CHECK(long_engaged.has_value());
	CHECK(*long_engaged == 12);

	optional<no_copy> move_only(optional<no_copy>(4));
	CHECK(move_only.has_value());
	CHECK(move_only->value == 4);
	optional<no_copy> move_into;
	move_into = std::move(move_only);
	CHECK(move_into.has_value());
	CHECK(move_into->value == 4);

	std::printf("assign: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
