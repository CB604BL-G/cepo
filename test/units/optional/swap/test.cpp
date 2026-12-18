//swap exchanges engaged values (through ADL swap), moves a lone value across
//a disengaged partner, handles both-empty and self-swap, propagates noexcept
//conditions, and leaves live objects counted when a cross-state move throws.
#include "cepo/optional.hpp"

#include <cstdio>
#include <type_traits>
#include <utility>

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

	struct adl_value
	{
		static int adl_swaps;
		int value;

		explicit adl_value(int v = 0) : value(v) {}

		adl_value(const adl_value&) = default;
		adl_value(adl_value&&) noexcept = default;
		adl_value& operator=(const adl_value&) = default;
		adl_value& operator=(adl_value&&) noexcept = default;

		friend void swap(adl_value& lhs, adl_value& rhs) noexcept
		{
			++adl_swaps;
			int tmp = lhs.value;
			lhs.value = rhs.value;
			rhs.value = tmp;
		}
	};

	int adl_value::adl_swaps = 0;

	struct throwing_move
	{
		static bool should_throw;
		static int live;
		int value;

		explicit throwing_move(int v = 0) : value(v)
		{
			++live;
		}

		throwing_move(const throwing_move& other) : value(other.value)
		{
			if (should_throw)
				throw 1;
			++live;
		}

		throwing_move(throwing_move&& other) : value(other.value)
		{
			if (should_throw)
				throw 1;
			other.value = -1;
			++live;
		}

		throwing_move& operator=(const throwing_move& other)
		{
			if (should_throw)
				throw 1;
			value = other.value;
			return *this;
		}

		throwing_move& operator=(throwing_move&& other)
		{
			if (should_throw)
				throw 1;
			value = other.value;
			other.value = -1;
			return *this;
		}

		~throwing_move()
		{
			--live;
		}
	};

	bool throwing_move::should_throw = false;
	int throwing_move::live = 0;
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(noexcept(std::declval<optional<int>&>().swap(
	std::declval<optional<int>&>())),
	"member swap is noexcept for int");
static_assert(noexcept(cepo::swap(
	std::declval<optional<int>&>(), std::declval<optional<int>&>())),
	"free swap is noexcept for int");
static_assert(noexcept(std::declval<optional<adl_value>&>().swap(
	std::declval<optional<adl_value>&>())),
	"member swap follows ADL swap noexcept");
static_assert(!noexcept(std::declval<optional<throwing_move>&>().swap(
	std::declval<optional<throwing_move>&>())),
	"member swap is potentially throwing when move may throw");
static_assert(!noexcept(cepo::swap(
	std::declval<optional<throwing_move>&>(),
	std::declval<optional<throwing_move>&>())),
	"free swap is potentially throwing when move may throw");

int main()
{
	optional<int> lhs(1);
	optional<int> rhs(2);
	lhs.swap(rhs);
	CHECK(lhs.has_value() && *lhs == 2);
	CHECK(rhs.has_value() && *rhs == 1);

	cepo::swap(lhs, rhs);
	CHECK(lhs.has_value() && *lhs == 1);
	CHECK(rhs.has_value() && *rhs == 2);

	optional<int> empty;
	optional<int> value(5);
	empty.swap(value);
	CHECK(empty.has_value() && *empty == 5);
	CHECK(!value.has_value());

	value.swap(empty);
	CHECK(value.has_value() && *value == 5);
	CHECK(!empty.has_value());

	cepo::swap(value, empty);
	CHECK(!value.has_value());
	CHECK(empty.has_value() && *empty == 5);

	optional<int> empty_two;
	empty_two.swap(empty);
	CHECK(empty_two.has_value() && *empty_two == 5);
	CHECK(!empty.has_value());

	cepo::swap(empty, empty_two);
	CHECK(empty.has_value() && *empty == 5);
	CHECK(!empty_two.has_value());

	optional<int> both_empty_a;
	optional<int> both_empty_b;
	both_empty_a.swap(both_empty_b);
	CHECK(!both_empty_a.has_value());
	CHECK(!both_empty_b.has_value());

	optional<int> self(9);
	self.swap(self);
	CHECK(self.has_value() && *self == 9);
	cepo::swap(self, self);
	CHECK(self.has_value() && *self == 9);

	adl_value::adl_swaps = 0;
	optional<adl_value> adl_a(cepo::in_place, 3);
	optional<adl_value> adl_b(cepo::in_place, 4);
	adl_a.swap(adl_b);
	CHECK(adl_value::adl_swaps == 1);
	CHECK(adl_a->value == 4);
	CHECK(adl_b->value == 3);
	adl_a.swap(adl_a);
	CHECK(adl_value::adl_swaps == 1);
	CHECK(adl_a->value == 4);

	//A throwing move while moving into the empty side leaves the source intact
	//and leaves the destination disengaged.
	throwing_move::live = 0;
	throwing_move::should_throw = false;
	{
		optional<throwing_move> held(cepo::in_place, 11);
		optional<throwing_move> blank;
		CHECK(throwing_move::live == 1);

		throwing_move::should_throw = true;
		bool threw = false;
		try
		{
			held.swap(blank);
		}
		catch (int)
		{
			threw = true;
		}
		throwing_move::should_throw = false;
		CHECK(threw);
		CHECK(held.has_value());
		CHECK(held->value == 11);
		CHECK(!blank.has_value());
		CHECK(throwing_move::live == 1);

		throwing_move& restored = blank.emplace(22);
		CHECK(restored.value == 22);
		CHECK(throwing_move::live == 2);

		//Both engaged: swap uses move construction into a temporary and throws
		//before changing either value.
		throwing_move::should_throw = true;
		threw = false;
		try
		{
			held.swap(blank);
		}
		catch (int)
		{
			threw = true;
		}
		throwing_move::should_throw = false;
		CHECK(threw);
		CHECK(held.has_value() && held->value == 11);
		CHECK(blank.has_value() && blank->value == 22);
		CHECK(throwing_move::live == 2);

		//Empty lhs, engaged rhs: the failed move leaves rhs intact and lhs empty.
		optional<throwing_move> left_empty;
		throwing_move::should_throw = true;
		threw = false;
		try
		{
			left_empty.swap(blank);
		}
		catch (int)
		{
			threw = true;
		}
		throwing_move::should_throw = false;
		CHECK(threw);
		CHECK(!left_empty.has_value());
		CHECK(blank.has_value() && blank->value == 22);
		CHECK(throwing_move::live == 2);
	}
	CHECK(throwing_move::live == 0);

	std::printf("swap: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
