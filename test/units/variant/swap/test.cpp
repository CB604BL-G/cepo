//swap exchanges same-index alternatives through ADL swap and cross-index
//alternatives through move construction, handles valueless variants, and
//propagates its noexcept condition to the member and free swap overloads.
//A throwing swap or move must leave live objects counted correctly.
#include "cepo/variant.hpp"

#include <cstdio>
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

	struct adl_swapped
	{
		static int swaps;
		int value;

		explicit adl_swapped(int v = 0) : value(v) {}
		adl_swapped(const adl_swapped&) = default;
		adl_swapped(adl_swapped&&) = default;
		adl_swapped& operator=(const adl_swapped&) = default;
		adl_swapped& operator=(adl_swapped&&) = default;
		~adl_swapped() = default;

		friend void swap(adl_swapped& a, adl_swapped& b) noexcept
		{
			++swaps;
			int tmp = a.value;
			a.value = b.value;
			b.value = tmp;
		}
	};

	int adl_swapped::swaps = 0;

	struct move_only
	{
		int value;

		explicit move_only(int v) : value(v) {}
		move_only(const move_only&) = delete;
		move_only& operator=(const move_only&) = delete;

		move_only(move_only&& other) noexcept : value(other.value)
		{
			other.value = -1;
		}

		move_only& operator=(move_only&& other) noexcept
		{
			value = other.value;
			other.value = -1;
			return *this;
		}

		friend void swap(move_only& a, move_only& b) noexcept
		{
			int tmp = a.value;
			a.value = b.value;
			b.value = tmp;
		}
	};

	struct throwing_swap
	{
		int value;

		explicit throwing_swap(int v = 0) : value(v) {}
		throwing_swap(const throwing_swap&) = delete;
		throwing_swap& operator=(const throwing_swap&) = delete;

		throwing_swap(throwing_swap&& other) noexcept : value(other.value)
		{
			other.value = -1;
		}

		throwing_swap& operator=(throwing_swap&& other) noexcept
		{
			value = other.value;
			other.value = -1;
			return *this;
		}

		friend void swap(throwing_swap& a, throwing_swap& b) noexcept(false)
		{
			int tmp = a.value;
			a.value = b.value;
			b.value = tmp;
		}
	};

	struct failing_alt
	{
		static bool should_throw;
		int value;

		explicit failing_alt(int v = 0) : value(v)
		{
			if (should_throw)
				throw 1;
		}

		failing_alt(const failing_alt&) = default;
		failing_alt(failing_alt&&) = default;
		failing_alt& operator=(const failing_alt&) = default;
		failing_alt& operator=(failing_alt&&) = default;
		~failing_alt() = default;

		friend void swap(failing_alt& a, failing_alt& b) noexcept
		{
			int tmp = a.value;
			a.value = b.value;
			b.value = tmp;
		}
	};

	bool failing_alt::should_throw = false;

	struct move_control
	{
		static int live;
		static int moves_until_throw;
	};

	int move_control::live = 0;
	int move_control::moves_until_throw = -1;

	struct throwing_alpha
	{
		int value;

		explicit throwing_alpha(int v) : value(v)
		{
			++move_control::live;
		}

		throwing_alpha(const throwing_alpha&) = delete;
		throwing_alpha& operator=(const throwing_alpha&) = delete;

		throwing_alpha(throwing_alpha&& other) : value(other.value)
		{
			if (move_control::moves_until_throw == 0)
				throw 1;
			if (move_control::moves_until_throw > 0)
				--move_control::moves_until_throw;
			other.value = -1;
			++move_control::live;
		}

		throwing_alpha& operator=(throwing_alpha&& other) noexcept
		{
			value = other.value;
			other.value = -1;
			return *this;
		}

		~throwing_alpha()
		{
			--move_control::live;
		}

		friend void swap(throwing_alpha& a, throwing_alpha& b) noexcept
		{
			int tmp = a.value;
			a.value = b.value;
			b.value = tmp;
		}
	};

	struct throwing_beta
	{
		int value;

		explicit throwing_beta(int v) : value(v)
		{
			++move_control::live;
		}

		throwing_beta(const throwing_beta&) = delete;
		throwing_beta& operator=(const throwing_beta&) = delete;

		throwing_beta(throwing_beta&& other) : value(other.value)
		{
			if (move_control::moves_until_throw == 0)
				throw 1;
			if (move_control::moves_until_throw > 0)
				--move_control::moves_until_throw;
			other.value = -1;
			++move_control::live;
		}

		throwing_beta& operator=(throwing_beta&& other) noexcept
		{
			value = other.value;
			other.value = -1;
			return *this;
		}

		~throwing_beta()
		{
			--move_control::live;
		}

		friend void swap(throwing_beta& a, throwing_beta& b) noexcept
		{
			int tmp = a.value;
			a.value = b.value;
			b.value = tmp;
		}
	};

	using normal_variant = variant<int, std::string>;
	using swappable_variant = variant<adl_swapped, int>;

	struct immovable
	{
		immovable() {}
		immovable(const immovable&) = delete;
		immovable(immovable&&) = delete;
		immovable& operator=(const immovable&) = delete;
		immovable& operator=(immovable&&) = delete;
	};

	template<typename T, typename = void>
	struct has_free_swap : std::false_type {};

	template<typename T>
	struct has_free_swap<
		T,
		decltype(cepo::swap(std::declval<T&>(), std::declval<T&>()))
	> : std::true_type {};
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(has_free_swap<normal_variant>::value,
	"free swap exists for swappable variants");
static_assert(!has_free_swap<variant<immovable, int>>::value,
	"free swap is removed when an alternative is not swappable");
static_assert(noexcept(std::declval<swappable_variant&>().swap(
	std::declval<swappable_variant&>())), "member swap is noexcept");
static_assert(noexcept(cepo::swap(std::declval<swappable_variant&>(),
	std::declval<swappable_variant&>())), "free swap is noexcept");
static_assert(noexcept(std::declval<variant<move_only, int>&>().swap(
	std::declval<variant<move_only, int>&>())), "move-only swap is noexcept");
static_assert(!noexcept(std::declval<variant<throwing_swap, int>&>().swap(
	std::declval<variant<throwing_swap, int>&>())), "throwing swap is not noexcept");
static_assert(!noexcept(cepo::swap(std::declval<variant<throwing_swap, int>&>(),
	std::declval<variant<throwing_swap, int>&>())),
	"free throwing swap is not noexcept");

int main()
{
	normal_variant a(1);
	normal_variant b(std::string("alpha"));

	a.swap(b);
	CHECK(a.index() == 1);
	CHECK(cepo::get<1>(a) == "alpha");
	CHECK(b.index() == 0);
	CHECK(cepo::get<0>(b) == 1);

	cepo::swap(a, b);
	CHECK(a.index() == 0);
	CHECK(cepo::get<0>(a) == 1);
	CHECK(b.index() == 1);
	CHECK(cepo::get<1>(b) == "alpha");

	a.swap(a);
	CHECK(a.index() == 0);
	CHECK(cepo::get<0>(a) == 1);
	cepo::swap(a, a);
	CHECK(a.index() == 0);
	CHECK(cepo::get<0>(a) == 1);

	adl_swapped::swaps = 0;
	swappable_variant first(adl_swapped(1));
	swappable_variant second(adl_swapped(2));
	first.swap(second);
	CHECK(adl_swapped::swaps == 1);
	CHECK(cepo::get<adl_swapped>(first).value == 2);
	CHECK(cepo::get<adl_swapped>(second).value == 1);

	swappable_variant cross_swapped(adl_swapped(5));
	swappable_variant cross_int(9);
	int swaps_before = adl_swapped::swaps;
	cross_swapped.swap(cross_int);
	CHECK(adl_swapped::swaps == swaps_before);
	CHECK(cross_swapped.index() == 1);
	CHECK(cepo::get<int>(cross_swapped) == 9);
	CHECK(cross_int.index() == 0);
	CHECK(cepo::get<adl_swapped>(cross_int).value == 5);

	swappable_variant free_first(adl_swapped(10));
	swappable_variant free_second(adl_swapped(20));
	cepo::swap(free_first, free_second);
	CHECK(adl_swapped::swaps == swaps_before + 1);
	CHECK(cepo::get<adl_swapped>(free_first).value == 20);
	CHECK(cepo::get<adl_swapped>(free_second).value == 10);

	variant<move_only, int> moved_1(move_only(7));
	variant<move_only, int> moved_2(8);
	moved_1.swap(moved_2);
	CHECK(moved_1.index() == 1);
	CHECK(cepo::get<int>(moved_1) == 8);
	CHECK(moved_2.index() == 0);
	CHECK(cepo::get<move_only>(moved_2).value == 7);
	cepo::swap(moved_1, moved_2);
	CHECK(moved_1.index() == 0);
	CHECK(cepo::get<move_only>(moved_1).value == 7);
	CHECK(moved_2.index() == 1);
	CHECK(cepo::get<int>(moved_2) == 8);

	variant<move_only, int> moved_3(move_only(1));
	variant<move_only, int> moved_4(move_only(2));
	cepo::swap(moved_3, moved_4);
	CHECK(cepo::get<move_only>(moved_3).value == 2);
	CHECK(cepo::get<move_only>(moved_4).value == 1);

	variant<throwing_swap, int> throwing_1(throwing_swap(1));
	variant<throwing_swap, int> throwing_2(throwing_swap(2));
	throwing_1.swap(throwing_2);
	CHECK(cepo::get<throwing_swap>(throwing_1).value == 2);
	CHECK(cepo::get<throwing_swap>(throwing_2).value == 1);

	//Valueless variants can be swapped with valued or valueless ones.
	using failing_variant = variant<failing_alt, int>;
	failing_variant blank(5);
	failing_alt::should_throw = true;
	bool threw = false;
	try
	{
		blank.emplace<0>(1);
	}
	catch (int)
	{
		threw = true;
	}
	failing_alt::should_throw = false;
	CHECK(threw);
	CHECK(blank.is_valueless_by_exception());

	failing_variant held(failing_alt(3));
	CHECK(held.index() == 0);
	blank.swap(held);
	CHECK(blank.index() == 0);
	CHECK(!blank.is_valueless_by_exception());
	CHECK(cepo::get<0>(blank).value == 3);
	CHECK(held.is_valueless_by_exception());
	CHECK(held.index() == cepo::variant_npos);

	blank.swap(held);
	CHECK(blank.is_valueless_by_exception());
	CHECK(held.index() == 0);
	CHECK(cepo::get<0>(held).value == 3);

	failing_variant other_blank(4);
	failing_alt::should_throw = true;
	threw = false;
	try
	{
		other_blank.emplace<0>(2);
	}
	catch (int)
	{
		threw = true;
	}
	failing_alt::should_throw = false;
	CHECK(threw);
	CHECK(other_blank.is_valueless_by_exception());
	blank.swap(other_blank);
	CHECK(blank.is_valueless_by_exception());
	CHECK(other_blank.is_valueless_by_exception());

	//A move that throws while swapping different alternatives must not leak
	//the temporary; the destination of the failed construction is valueless.
	move_control::live = 0;
	move_control::moves_until_throw = -1;
	{
		variant<throwing_alpha, throwing_beta> alpha_holder(throwing_alpha(11));
		variant<throwing_alpha, throwing_beta> beta_holder(throwing_beta(22));
		CHECK(move_control::live == 2);

		move_control::moves_until_throw = 0;
		bool swap_threw = false;
		try
		{
			alpha_holder.swap(beta_holder);
		}
		catch (int)
		{
			swap_threw = true;
		}
		CHECK(swap_threw);
		CHECK(alpha_holder.index() == 0);
		CHECK(beta_holder.index() == 1);
		CHECK(cepo::get<0>(alpha_holder).value == 11);
		CHECK(cepo::get<1>(beta_holder).value == 22);
		CHECK(move_control::live == 2);

		move_control::moves_until_throw = 1;
		swap_threw = false;
		try
		{
			alpha_holder.swap(beta_holder);
		}
		catch (int)
		{
			swap_threw = true;
		}
		CHECK(swap_threw);
		CHECK(alpha_holder.is_valueless_by_exception());
		CHECK(beta_holder.index() == 1);
		CHECK(cepo::get<1>(beta_holder).value == 22);
		CHECK(move_control::live == 1);

		move_control::moves_until_throw = -1;
		beta_holder.emplace<0>(throwing_alpha(33));
		CHECK(move_control::live == 1);
		beta_holder.swap(alpha_holder);
		CHECK(alpha_holder.index() == 0);
		CHECK(beta_holder.is_valueless_by_exception());
		CHECK(cepo::get<0>(alpha_holder).value == 33);
		CHECK(move_control::live == 1);
	}
	CHECK(move_control::live == 0);

	std::printf("swap: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
