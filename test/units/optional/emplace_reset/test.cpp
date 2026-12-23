//emplace constructs a value in place from arbitrary arguments (including an
//initializer_list) and returns T&, destroying the previous value first. reset
//destroys the contained value and is idempotent. Lifetime counters verify that
//no object is leaked or double-destroyed.
#include "cepo/optional.hpp"

#include <cstdio>
#include <initializer_list>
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

	struct tracked
	{
		static int live;
		static int destroyed;
		int value;

		explicit tracked(int v = 0) : value(v)
		{
			++live;
		}

		tracked(const tracked& other) : value(other.value)
		{
			++live;
		}

		tracked(tracked&& other) noexcept : value(other.value)
		{
			other.value = -1;
			++live;
		}

		tracked& operator=(const tracked& other)
		{
			value = other.value;
			return *this;
		}

		tracked& operator=(tracked&& other) noexcept
		{
			value = other.value;
			other.value = -1;
			return *this;
		}

		~tracked()
		{
			--live;
			++destroyed;
		}
	};

	int tracked::live = 0;
	int tracked::destroyed = 0;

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
		throwing_construct() noexcept(false)
		{
			throw 1;
		}
	};

	struct nothrow_construct
	{
		nothrow_construct() noexcept {}
	};
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(std::is_same<
	decltype(std::declval<optional<int>&>().emplace(1)), int&>::value,
	"emplace returns T&");
static_assert(noexcept(std::declval<optional<int>&>().emplace(1)),
	"emplace noexcept follows constructibility");
static_assert(!noexcept(std::declval<optional<throwing_construct>&>().emplace()),
	"throwing constructor makes emplace potentially throwing");
static_assert(noexcept(std::declval<optional<int>&>().reset()),
	"reset is noexcept");
static_assert(std::is_same<
	decltype(std::declval<optional<il_sum>&>().emplace(
		std::declval<std::initializer_list<int>>(), 1)),
	il_sum&>::value,
	"initializer_list emplace returns T&");

int main()
{
	tracked::live = 0;
	tracked::destroyed = 0;
	{
		optional<tracked> holder;
		CHECK(!holder.has_value());
		CHECK(tracked::live == 0);

		tracked& first = holder.emplace(7);
		CHECK(holder.has_value());
		CHECK(first.value == 7);
		CHECK(&first == &*holder);
		CHECK(tracked::live == 1);
		CHECK(tracked::destroyed == 0);

		tracked& second = holder.emplace(8);
		CHECK(holder.has_value());
		CHECK(second.value == 8);
		CHECK(&second == &*holder);
		CHECK(tracked::live == 1);
		CHECK(tracked::destroyed == 1);

		holder.reset();
		CHECK(!holder.has_value());
		CHECK(tracked::live == 0);
		CHECK(tracked::destroyed == 2);

		holder.reset();
		CHECK(!holder.has_value());
		CHECK(tracked::live == 0);
		CHECK(tracked::destroyed == 2);

		tracked& after_reset = holder.emplace(9);
		CHECK(holder.has_value());
		CHECK(after_reset.value == 9);
		CHECK(tracked::live == 1);
	}
	CHECK(tracked::live == 0);
	CHECK(tracked::destroyed == 3);

	optional<two_args> pair;
	CHECK(!pair.has_value());
	two_args& ref = pair.emplace(4, 2);
	CHECK(pair.has_value());
	CHECK(ref.value == 42);
	CHECK(&ref == &*pair);

	optional<il_sum> initializer;
	il_sum& il_ref = initializer.emplace({1, 2, 3}, 4);
	CHECK(initializer.has_value());
	CHECK(il_ref.value == 10);
	CHECK(&il_ref == &*initializer);

	optional<nothrow_construct> no_throw(in_place);
	CHECK(no_throw.has_value());
	no_throw.reset();
	CHECK(!no_throw.has_value());

	bool threw = false;
	try
	{
		optional<throwing_construct> bad;
		bad.emplace();
	}
	catch (int)
	{
		threw = true;
	}
	CHECK(threw);

	std::printf("emplace_reset: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
