//Leaving the scope destroys the alternative that is actually held, and only that
//one. Both alternatives carry their own live counter, so a destructor aimed at
//the wrong type shows up immediately: one counter stays above zero, the other
//drops below it.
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

	struct first_kind
	{
		static int live;

		first_kind()
		{
			++live;
		}

		first_kind(const first_kind&)
		{
			++live;
		}

		~first_kind()
		{
			--live;
		}
	};

	struct second_kind
	{
		static int live;

		second_kind()
		{
			++live;
		}

		second_kind(const second_kind&)
		{
			++live;
		}

		~second_kind()
		{
			--live;
		}
	};

	int first_kind::live = 0;
	int second_kind::live = 0;
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

int main()
{
	//Default constructed: the first alternative is the live one.
	{
		variant<first_kind, second_kind> holder;
		CHECK(holder.index() == 0);
		CHECK(first_kind::live == 1);
		CHECK(second_kind::live == 0);
	}
	CHECK(first_kind::live == 0);
	CHECK(second_kind::live == 0);

	//Constructed from a value: the second alternative is the live one.
	{
		variant<first_kind, second_kind> holder(second_kind{});
		CHECK(holder.index() == 1);
		CHECK(first_kind::live == 0);
		CHECK(second_kind::live == 1);
	}
	CHECK(first_kind::live == 0);
	CHECK(second_kind::live == 0);

	//Two variants in one scope keep both counters in step on the way out.
	{
		variant<first_kind, second_kind> first_holder;
		variant<first_kind, second_kind> second_holder(second_kind{});
		CHECK(first_kind::live == 1);
		CHECK(second_kind::live == 1);
	}
	CHECK(first_kind::live == 0);
	CHECK(second_kind::live == 0);

	std::printf("destroy_scope: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
