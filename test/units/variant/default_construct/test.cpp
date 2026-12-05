//The default constructor exists only when the first alternative is default
//constructible, and it carries that alternative's noexcept-ness. Alternatives
//after the first one never take part: a variant whose second alternative could
//have been default constructed must still be rejected.
//
//The const case is the one that looks wrong at first sight: variant<const int>
//is default constructible even though a const object cannot be assigned, because
//the storage constructs the cv-stripped type and only the index records which
//alternative is live.
#include "cepo/variant.hpp"

#include <cstdio>
#include <type_traits>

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

	struct no_default
	{
		no_default() = delete;

		explicit no_default(int)
		{
		}
	};

	struct counted
	{
		static int live;

		counted()
		{
			++live;
		}

		counted(const counted&)
		{
			++live;
		}

		~counted()
		{
			--live;
		}
	};

	int counted::live = 0;

	struct throwing_default
	{
		throwing_default() noexcept(false)
		{
		}
	};
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

//A deleted default constructor on the first alternative removes the variant's.
static_assert(!std::is_default_constructible<variant<no_default>>::value,
	"first alternative cannot be default constructed");
static_assert(!std::is_default_constructible<variant<no_default, int>>::value,
	"a default constructible second alternative does not help");
static_assert(std::is_default_constructible<variant<int, no_default>>::value,
	"the first alternative decides");

//cv-qualified first alternative: still default constructible.
static_assert(std::is_default_constructible<variant<const int>>::value,
	"const first alternative");
static_assert(std::is_default_constructible<variant<const int, int>>::value,
	"const first alternative among others");

//noexcept is forwarded from the first alternative.
static_assert(std::is_nothrow_default_constructible<variant<int>>::value,
	"builtin first alternative");
static_assert(!std::is_nothrow_default_constructible<variant<throwing_default>>::value,
	"a throwing default constructor must be visible");

int main()
{
	variant<int> empty;
	CHECK(empty.index() == 0);
	CHECK(!empty.is_valueless_by_exception());

	variant<const int> const_empty;
	CHECK(const_empty.index() == 0);
	CHECK(!const_empty.is_valueless_by_exception());

	{
		variant<counted, int> counted_holder;
		CHECK(counted_holder.index() == 0);
		CHECK(counted::live == 1);
	}
	CHECK(counted::live == 0);

	std::printf("default_construct: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
