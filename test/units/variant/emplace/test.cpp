//emplace destroys the currently held alternative before constructing the new
//one and returns a reference to it. A throwing constructor leaves the variant
//valueless, and a later emplace must be able to recover from that state.
#include "cepo/variant.hpp"

#include <cstdio>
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

	struct fragile
	{
		static bool should_throw;
		static int live;
		int value;

		explicit fragile(int v = 0) : value(v)
		{
			if (should_throw)
				throw 1;
			++live;
		}

		fragile(const fragile& other) : value(other.value)
		{
			++live;
		}

		fragile(fragile&& other) noexcept : value(other.value)
		{
			other.value = -1;
			++live;
		}

		fragile& operator=(const fragile& other)
		{
			value = other.value;
			return *this;
		}

		fragile& operator=(fragile&& other) noexcept
		{
			value = other.value;
			other.value = -1;
			return *this;
		}

		~fragile()
		{
			--live;
		}
	};

	bool fragile::should_throw = false;
	int fragile::live = 0;

	using tracked_variant = variant<tracked, int>;
	using fragile_variant = variant<fragile, int>;
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(std::is_same<decltype(std::declval<tracked_variant&>().emplace<tracked>(1)),
	tracked&>::value, "emplace<T> returns T&");
static_assert(std::is_same<decltype(std::declval<tracked_variant&>().emplace<1>(1)),
	int&>::value, "emplace<I> returns alternative&");
static_assert(std::is_same<decltype(std::declval<tracked_variant&>().emplace<0>(1)),
	tracked&>::value, "emplace<I> returns first alternative&");

int main()
{
	tracked::live = 0;
	tracked::destroyed = 0;
	{
		tracked_variant v;
		CHECK(v.index() == 0);
		CHECK(tracked::live == 1);

		int& i = v.emplace<int>(42);
		CHECK(v.index() == 1);
		CHECK(i == 42);
		CHECK(&i == cepo::get_if<int>(&v));
		CHECK(tracked::live == 0);
		CHECK(tracked::destroyed == 1);
		CHECK(!v.is_valueless_by_exception());

		tracked& t = v.emplace<tracked>(7);
		CHECK(v.index() == 0);
		CHECK(t.value == 7);
		CHECK(&t == cepo::get_if<tracked>(&v));
		CHECK(tracked::live == 1);
		CHECK(tracked::destroyed == 1);

		tracked& same_index = v.emplace<0>(8);
		CHECK(v.index() == 0);
		CHECK(same_index.value == 8);
		CHECK(&same_index == cepo::get_if<0>(&v));
		CHECK(tracked::live == 1);
		CHECK(tracked::destroyed == 2);

		tracked& by_type = v.emplace<tracked>(9);
		CHECK(by_type.value == 9);
		CHECK(tracked::live == 1);
		CHECK(tracked::destroyed == 3);

		v.emplace<1>(10);
		CHECK(v.index() == 1);
		CHECK(cepo::get<int>(v) == 10);
		CHECK(tracked::live == 0);
		CHECK(tracked::destroyed == 4);
	}
	CHECK(tracked::live == 0);

	fragile::live = 0;
	fragile::should_throw = false;
	{
		fragile_variant f;
		CHECK(f.index() == 0);
		CHECK(fragile::live == 1);

		fragile::should_throw = true;
		bool threw = false;
		try
		{
			f.emplace<fragile>(2);
		}
		catch (int)
		{
			threw = true;
		}
		fragile::should_throw = false;
		CHECK(threw);
		CHECK(f.index() == cepo::variant_npos);
		CHECK(f.is_valueless_by_exception());
		CHECK(fragile::live == 0);
		CHECK(cepo::get_if<0>(&f) == nullptr);
		CHECK(cepo::get_if<1>(&f) == nullptr);

		int& recovered = f.emplace<1>(3);
		CHECK(f.index() == 1);
		CHECK(!f.is_valueless_by_exception());
		CHECK(recovered == 3);
		CHECK(cepo::get<int>(f) == 3);

		fragile::should_throw = true;
		threw = false;
		try
		{
			f.emplace<0>(4);
		}
		catch (int)
		{
			threw = true;
		}
		fragile::should_throw = false;
		CHECK(threw);
		CHECK(f.index() == cepo::variant_npos);
		CHECK(f.is_valueless_by_exception());
		CHECK(fragile::live == 0);

		fragile& by_index = f.emplace<0>(5);
		CHECK(f.index() == 0);
		CHECK(!f.is_valueless_by_exception());
		CHECK(by_index.value == 5);
		CHECK(&by_index == cepo::get_if<0>(&f));
		CHECK(fragile::live == 1);

		fragile& replaced = f.emplace<fragile>(6);
		CHECK(f.index() == 0);
		CHECK(replaced.value == 6);
		CHECK(&replaced == cepo::get_if<fragile>(&f));
		CHECK(fragile::live == 1);
	}
	CHECK(fragile::live == 0);

	std::printf("emplace: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
