//Cross index assignment destroys the alternative currently held and constructs
//the newly matched one in the same storage.
//
//The destruction has to be taken from the alternative that is held, and the
//index is a runtime value, so the choice comes from the special member table.
//Picking the destructor of the newly matched type instead leaves the old object
//alive and runs a foreign destructor on the storage; the per-type counters below
//report that as one missing and one extra destruction.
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

	struct held_kind
	{
		static int live;
		static int destroyed;

		held_kind()
		{
			++live;
		}

		held_kind(const held_kind&)
		{
			++live;
		}

		~held_kind()
		{
			++destroyed;
			--live;
		}
	};

	struct incoming_kind
	{
		static int live;
		static int destroyed;

		incoming_kind()
		{
			++live;
		}

		incoming_kind(const incoming_kind&)
		{
			++live;
		}

		~incoming_kind()
		{
			++destroyed;
			--live;
		}
	};

	int held_kind::live = 0;
	int held_kind::destroyed = 0;
	int incoming_kind::live = 0;
	int incoming_kind::destroyed = 0;
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

int main()
{
	{
		variant<held_kind, incoming_kind> holder;
		CHECK(holder.index() == 0);
		CHECK(held_kind::live == 1);
		CHECK(incoming_kind::live == 0);

		held_kind::destroyed = 0;
		incoming_kind::destroyed = 0;

		holder = incoming_kind{};

		CHECK(holder.index() == 1);
		//The held alternative was destroyed exactly once.
		CHECK(held_kind::destroyed == 1);
		CHECK(held_kind::live == 0);
		//The temporary argument is gone, the stored alternative is alive.
		CHECK(incoming_kind::destroyed == 1);
		CHECK(incoming_kind::live == 1);
		CHECK(!holder.is_valueless_by_exception());

		//And back again, so the swap is not a one way street.
		holder = held_kind{};

		CHECK(holder.index() == 0);
		CHECK(held_kind::live == 1);
		CHECK(incoming_kind::live == 0);
		CHECK(incoming_kind::destroyed == 2);
	}
	//Leaving the scope destroys whatever is held now.
	CHECK(held_kind::live == 0);
	CHECK(incoming_kind::live == 0);

	std::printf("assign_cross_index: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
