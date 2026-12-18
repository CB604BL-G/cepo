//Checked access throws bad_optional_access; its what() message and base class
//are part of the contract. Throwers also verify that a failed emplace or a
//failed value construction leaves the optional disengaged, that a throwing
//copy leaves the source intact, and that recovery is possible afterwards.
#include "cepo/optional.hpp"

#include <cstdio>
#include <cstring>
#include <exception>
#include <string>
#include <type_traits>
#include <utility>

using cepo::bad_optional_access;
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

	struct fragile
	{
		static bool throw_on_construct;
		static bool throw_on_copy;
		static bool throw_on_move;
		static bool throw_on_assign;
		static int live;
		int value;

		explicit fragile(int v = 0) : value(v)
		{
			if (throw_on_construct)
				throw 1;
			++live;
		}

		fragile(const fragile& other) : value(other.value)
		{
			if (throw_on_copy)
				throw 2;
			++live;
		}

		fragile(fragile&& other) : value(other.value)
		{
			if (throw_on_move)
				throw 3;
			other.value = -1;
			++live;
		}

		fragile& operator=(const fragile& other)
		{
			if (throw_on_assign)
				throw 4;
			value = other.value;
			return *this;
		}

		fragile& operator=(fragile&& other)
		{
			if (throw_on_move)
				throw 5;
			value = other.value;
			other.value = -1;
			return *this;
		}

		~fragile()
		{
			--live;
		}
	};

	bool fragile::throw_on_construct = false;
	bool fragile::throw_on_copy = false;
	bool fragile::throw_on_move = false;
	bool fragile::throw_on_assign = false;
	int fragile::live = 0;

	template<typename F>
	bool throws_bad_access(F call)
	{
		try
		{
			call();
		}
		catch (const bad_optional_access& error)
		{
			return std::strstr(error.what(), "does not contain a value") != nullptr;
		}
		catch (...)
		{
			return false;
		}
		return false;
	}
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(std::is_base_of<std::exception, bad_optional_access>::value,
	"bad_optional_access derives from std::exception");
static_assert(std::is_nothrow_default_constructible<bad_optional_access>::value,
	"bad_optional_access default constructor is noexcept");
static_assert(std::is_nothrow_copy_constructible<bad_optional_access>::value,
	"bad_optional_access copy constructor is noexcept");
static_assert(std::is_nothrow_move_constructible<bad_optional_access>::value,
	"bad_optional_access move constructor is noexcept");
static_assert(std::is_nothrow_destructible<bad_optional_access>::value,
	"bad_optional_access destructor is noexcept");

int main()
{
	optional<int> empty;
	CHECK(throws_bad_access([&]() { (void)empty.value(); }));
	const optional<int>& const_empty = empty;
	CHECK(throws_bad_access([&]() { (void)const_empty.value(); }));
	CHECK(throws_bad_access([&]() { (void)optional<int>().value(); }));
	CHECK(throws_bad_access([&]() { (void)static_cast<const optional<int>&&>(empty).value(); }));

	bool caught_base = false;
	try
	{
		(void)empty.value();
	}
	catch (const std::exception& error)
	{
		caught_base = std::strstr(error.what(), "optional") != nullptr;
	}
	CHECK(caught_base);

	bad_optional_access error;
	CHECK(std::strcmp(error.what(),
		"cepo::bad_optional_access: optional does not contain a value") == 0);
	bad_optional_access copy(error);
	CHECK(std::strcmp(copy.what(), error.what()) == 0);
	bad_optional_access moved(std::move(copy));
	CHECK(std::strcmp(moved.what(), error.what()) == 0);

	fragile::live = 0;
	fragile::throw_on_construct = false;
	fragile::throw_on_copy = false;
	fragile::throw_on_move = false;
	fragile::throw_on_assign = false;
	{
		optional<fragile> holder(cepo::in_place, 1);
		CHECK(holder.has_value());
		CHECK(fragile::live == 1);

		fragile::throw_on_construct = true;
		bool threw = false;
		try
		{
			holder.emplace(2);
		}
		catch (int)
		{
			threw = true;
		}
		fragile::throw_on_construct = false;
		CHECK(threw);
		CHECK(!holder.has_value());
		CHECK(fragile::live == 0);

		fragile& recovered = holder.emplace(3);
		CHECK(holder.has_value());
		CHECK(recovered.value == 3);
		CHECK(fragile::live == 1);
		holder.reset();
		CHECK(!holder.has_value());
		CHECK(fragile::live == 0);
	}
	CHECK(fragile::live == 0);

	{
		optional<fragile> source(cepo::in_place, 4);
		CHECK(fragile::live == 1);
		fragile::throw_on_copy = true;
		bool threw = false;
		try
		{
			optional<fragile> failed_copy(source);
			(void)failed_copy;
		}
		catch (int)
		{
			threw = true;
		}
		fragile::throw_on_copy = false;
		CHECK(threw);
		CHECK(source.has_value());
		CHECK(source->value == 4);
		CHECK(fragile::live == 1);
	}
	CHECK(fragile::live == 0);

	{
		optional<fragile> assigned(cepo::in_place, 5);
		optional<fragile> source(cepo::in_place, 6);
		CHECK(fragile::live == 2);
		fragile::throw_on_assign = true;
		bool threw = false;
		try
		{
			assigned = *source;
		}
		catch (int)
		{
			threw = true;
		}
		fragile::throw_on_assign = false;
		CHECK(threw);
		CHECK(assigned.has_value());
		CHECK(assigned->value == 5);
		CHECK(fragile::live == 2);
	}
	CHECK(fragile::live == 0);

	{
		fragile payload(7);
		optional<fragile> target;
		CHECK(!target.has_value());
		fragile::throw_on_move = true;
		bool threw = false;
		try
		{
			target = std::move(payload);
		}
		catch (int)
		{
			threw = true;
		}
		fragile::throw_on_move = false;
		CHECK(threw);
		CHECK(!target.has_value());
		CHECK(fragile::live == 1);

		target.emplace(8);
		CHECK(target.has_value());
		CHECK(target->value == 8);
		CHECK(fragile::live == 2);
	}
	CHECK(fragile::live == 0);

	std::printf("exceptions: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
