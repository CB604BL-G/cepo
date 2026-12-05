//A move-only alternative can be stored and assigned. The assignment gate is
//is_constructible plus is_assignable, and a move-only type satisfies both
//through its move operations only, so the deleted copy operations must not leak
//into the trait result.
//
//Two shapes are checked: a hand written move-only class and std::unique_ptr,
//which is the case that actually shows up in code.
#include "cepo/variant.hpp"

#include <cstdio>
#include <memory>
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

	struct move_only
	{
		static int live;

		int value;

		explicit move_only(int v)
			: value(v)
		{
			++live;
		}

		move_only(move_only&& other)
			: value(other.value)
		{
			++live;
		}

		move_only& operator=(move_only&& other)
		{
			value = other.value;
			return *this;
		}

		move_only(const move_only&) = delete;
		move_only& operator=(const move_only&) = delete;

		~move_only()
		{
			--live;
		}
	};

	int move_only::live = 0;
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

//An rvalue is accepted, an lvalue is not: copying is what the type refuses.
static_assert(std::is_constructible<variant<move_only, int>, move_only>::value,
	"move construction from an rvalue");
static_assert(std::is_assignable<variant<move_only, int>&, move_only>::value,
	"move assignment from an rvalue");
static_assert(!std::is_constructible<variant<move_only, int>, move_only&>::value,
	"copying a move-only alternative must be refused");
static_assert(!std::is_assignable<variant<move_only, int>&, move_only&>::value,
	"copy assigning a move-only alternative must be refused");

static_assert(std::is_constructible<variant<std::unique_ptr<int>>, std::unique_ptr<int>>::value,
	"unique_ptr alternative");
static_assert(std::is_assignable<variant<std::unique_ptr<int>>, std::unique_ptr<int>>::value,
	"unique_ptr assignment");

int main()
{
	{
		variant<move_only, int> holder(move_only{3});
		CHECK(holder.index() == 0);
		CHECK(move_only::live == 1);

		//Same index: move assignment, the held object stays.
		holder = move_only{4};
		CHECK(holder.index() == 0);
		CHECK(move_only::live == 1);

		//Cross index: the move-only alternative is destroyed, an int takes over.
		holder = 5;
		CHECK(holder.index() == 1);
		CHECK(move_only::live == 0);
	}
	CHECK(move_only::live == 0);

	{
		variant<std::unique_ptr<int>, int> pointer_holder;
		CHECK(pointer_holder.index() == 0);

		pointer_holder = std::unique_ptr<int>(new int(7));
		CHECK(pointer_holder.index() == 0);

		pointer_holder = 9;
		CHECK(pointer_holder.index() == 1);

		pointer_holder = std::unique_ptr<int>(new int(11));
		CHECK(pointer_holder.index() == 0);
	}

	std::printf("assign_move_only: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
