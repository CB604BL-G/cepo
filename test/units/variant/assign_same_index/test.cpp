//Assigning a value that matches the alternative already held assigns in place:
//the live object is handed to the alternative's assignment operator, with no
//destruction and no new construction.
//
//The counters separate the two possible implementations. An in-place assignment
//adds one construction and one destruction for the temporary argument only; a
//destroy-and-rebuild implementation would add a second destruction and a second
//construction while leaving the assignment counter untouched.
#include "cepo/variant.hpp"

#include <cstdio>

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
		static int constructed;
		static int destroyed;
		static int assigned;
		static int live;

		int value;

		tracked(int v = 0)
			: value(v)
		{
			++constructed;
			++live;
		}

		tracked(const tracked& other)
			: value(other.value)
		{
			++constructed;
			++live;
		}

		tracked& operator=(const tracked& other)
		{
			value = other.value;
			++assigned;
			return *this;
		}

		~tracked()
		{
			++destroyed;
			--live;
		}
	};

	int tracked::constructed = 0;
	int tracked::destroyed = 0;
	int tracked::assigned = 0;
	int tracked::live = 0;
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

int main()
{
	{
		variant<tracked, int> holder(tracked{1});
		CHECK(holder.index() == 0);
		CHECK(tracked::live == 1);

		const int constructed_before = tracked::constructed;
		const int destroyed_before = tracked::destroyed;
		const int assigned_before = tracked::assigned;

		holder = tracked{2};

		CHECK(holder.index() == 0);
		//Only the temporary argument was constructed and destroyed.
		CHECK(tracked::constructed == constructed_before + 1);
		CHECK(tracked::destroyed == destroyed_before + 1);
		//And exactly one assignment reached the live object.
		CHECK(tracked::assigned == assigned_before + 1);
		CHECK(tracked::live == 1);
	}
	CHECK(tracked::live == 0);

	//Same rule for a builtin alternative: the index does not move.
	variant<tracked, int> number(5);
	CHECK(number.index() == 1);
	number = 6;
	CHECK(number.index() == 1);
	number = 7;
	CHECK(number.index() == 1);

	std::printf("assign_same_index: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
