//Class hierarchies in the storage. Two shapes matter:
//
//  - the alternative is the base class itself, so a derived argument is sliced
//    into it: the base copy constructor runs, the derived object is a temporary
//    and only the base destructor applies to the stored value;
//  - the alternative is an owning pointer to the base, so a derived object is
//    stored whole and the virtual destructor runs when the variant destroys it,
//    including when a cross index assignment destroys the held alternative.
//
//The counters tell the two apart: a sliced value leaves derived::live at zero,
//a stored pointer keeps it at one until destruction.
#include "cepo/variant.hpp"

#include <cstdio>
#include <memory>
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

	struct base
	{
		static int live;

		int tag;

		base()
			: tag(1)
		{
			++live;
		}

		base(const base& other)
			: tag(other.tag)
		{
			++live;
		}

		virtual ~base()
		{
			--live;
		}

		virtual int kind() const
		{
			return 1;
		}
	};

	struct derived : base
	{
		static int live;

		derived()
		{
			tag = 2;
			++live;
		}

		derived(const derived& other)
			: base(other)
		{
			++live;
		}

		~derived()
		{
			--live;
		}

		int kind() const
		{
			return 2;
		}
	};

	int base::live = 0;
	int derived::live = 0;
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

//A derived argument fits a base alternative, never the other way round.
static_assert(std::is_constructible<variant<base, int>, derived>::value,
	"a derived value is accepted by a base alternative");
static_assert(!std::is_constructible<variant<derived, int>, base>::value,
	"a base value cannot become a derived alternative");

int main()
{
	//Slicing into a base alternative.
	{
		variant<base, int> sliced(derived{});
		CHECK(sliced.index() == 0);
		CHECK(base::live == 1);
		//The temporary derived object is gone, only the base copy remains.
		CHECK(derived::live == 0);
	}
	CHECK(base::live == 0);
	CHECK(derived::live == 0);

	//Storing the derived object whole behind an owning base pointer.
	{
		variant<std::unique_ptr<base>, int> polymorphic;
		CHECK(polymorphic.index() == 0);

		polymorphic = std::unique_ptr<base>(new derived{});
		CHECK(polymorphic.index() == 0);
		CHECK(base::live == 1);
		CHECK(derived::live == 1);

		//Cross index assignment destroys the pointer, and with it the derived
		//object through the virtual destructor.
		polymorphic = 3;
		CHECK(polymorphic.index() == 1);
		CHECK(base::live == 0);
		CHECK(derived::live == 0);
	}
	CHECK(base::live == 0);
	CHECK(derived::live == 0);

	//A derived alternative on its own.
	{
		variant<derived, int> exact(derived{});
		CHECK(exact.index() == 0);
		CHECK(derived::live == 1);
		CHECK(base::live == 1);
	}
	CHECK(base::live == 0);
	CHECK(derived::live == 0);

	std::printf("base_derived_storage: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
