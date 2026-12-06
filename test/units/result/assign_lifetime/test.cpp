//Lifetime of the two assignment paths: the in place branch assigns without
//touching storage, the rebuild branch destroys exactly one old object and
//constructs at most one new one, and either failure leaves the variant
//exceptional with the source untouched. Counters and address checks make a
//leak, a double destruction or a silent relocation visible.
#include "cepo/result.hpp"
#include <cstdio>
#include <stdexcept>
#include <string>
#include <utility>

namespace
{
	int g_fail = 0;
	void check(bool ok, const char* expr, int line)
	{
		if (!ok) { std::printf("  FAIL: %s (line %d)\n", expr, line); ++g_fail; }
	}

	struct tracked
	{
		static int live;
		static int destroyed;
		static int assigned;
		static bool throw_on_move_ctor;
		static bool throw_on_move_assign;

		int payload;

		explicit tracked(int v) : payload(v) { ++live; }
		tracked(tracked&& other) : payload(other.payload)
		{
			if (throw_on_move_ctor) throw std::runtime_error("move ctor");
			++live;
		}
		tracked& operator=(tracked&& other)
		{
			if (throw_on_move_assign) throw std::runtime_error("move assign");
			payload = other.payload;
			++assigned;
			return *this;
		}
		tracked(const tracked&) = delete;
		tracked& operator=(const tracked&) = delete;
		~tracked() { --live; ++destroyed; }
	};

	int tracked::live = 0;
	int tracked::destroyed = 0;
	int tracked::assigned = 0;
	bool tracked::throw_on_move_ctor = false;
	bool tracked::throw_on_move_assign = false;

	using tracked_result = cepo::result<tracked, int>;
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

int main()
{
	//1. same state: assignment in place, no destruction, address stable
	{
		tracked_result a(cepo::result_value<tracked>(1));
		tracked_result b(cepo::result_value<tracked>(2));
		const tracked* address = &a.unwrap_value();
		const int live_before = tracked::live;
		const int destroyed_before = tracked::destroyed;
		tracked::assigned = 0;

		a = std::move(b);

		CHECK(a.unwrap_value().payload == 2);
		CHECK(&a.unwrap_value() == address);
		CHECK(tracked::assigned == 1);
		CHECK(tracked::live == live_before);
		CHECK(tracked::destroyed == destroyed_before);
	}

	//2. same state, the assignment throws: the target is destroyed once and
	//becomes exceptional, the source keeps its own object
	{
		tracked_result a(cepo::result_value<tracked>(3));
		tracked_result b(cepo::result_value<tracked>(4));
		const int live_before = tracked::live;
		const int destroyed_before = tracked::destroyed;

		tracked::throw_on_move_assign = true;
		a = std::move(b);
		tracked::throw_on_move_assign = false;

		CHECK(a.is_exceptional());
		CHECK(tracked::live == live_before - 1);
		CHECK(tracked::destroyed == destroyed_before + 1);
		CHECK(b.is_ok());
	}

	//3. cross state, the construction throws: the old object is gone, nothing
	//new was built, the source keeps its object
	{
		tracked_result a(cepo::result_error<int>(7));
		tracked_result source(cepo::result_value<tracked>(5));
		const int live_before = tracked::live;
		const int destroyed_before = tracked::destroyed;

		tracked::throw_on_move_ctor = true;
		a = std::move(source);
		tracked::throw_on_move_ctor = false;

		CHECK(a.is_exceptional());
		CHECK(tracked::live == live_before);
		CHECK(tracked::destroyed == destroyed_before);
		CHECK(source.is_ok());
	}

	//4. self assignment is a no-op
	{
		tracked_result a(cepo::result_value<tracked>(6));
		const tracked* address = &a.unwrap_value();
		const int live_before = tracked::live;
		tracked::assigned = 0;

		tracked_result& alias = a;
		a = std::move(alias);

		CHECK(tracked::assigned == 0);
		CHECK(&a.unwrap_value() == address);
		CHECK(a.unwrap_value().payload == 6);
		CHECK(tracked::live == live_before);
	}

	//5. a long rebuild sequence keeps the live count flat: every iteration
	//constructs a tracked object and destroys it again
	{
		const int live_before = tracked::live;
		const int destroyed_before = tracked::destroyed;
		tracked_result value(cepo::result_error<int>(-1));
		const int iterations = 8;

		for (int i = 0; i < iterations; ++i)
		{
			tracked_result next{cepo::result_value<tracked>(i)};
			value = std::move(next);          // error -> ok: construct
			tracked_result back{cepo::result_error<int>(i)};
			value = std::move(back);          // ok -> error: destroy
		}

		CHECK(value.is_error());
		CHECK(tracked::live == live_before);
		//Each round destroys three objects: the branch temporary that carried
		//the value in, the object the target held when it was rebuilt, and the
		//moved-from object left inside the source result.
		CHECK(tracked::destroyed == destroyed_before + 3 * iterations);
	}

	//6. the void specialisation follows the same rules for its error payload
	{
		cepo::result<void, tracked> a(cepo::result_error<tracked>(10));
		cepo::result<void, tracked> b(cepo::result_error<tracked>(11));
		const tracked* address = &a.unwrap_error();
		const int live_before = tracked::live;
		tracked::assigned = 0;

		a = std::move(b);
		CHECK(a.unwrap_error().payload == 11);
		CHECK(&a.unwrap_error() == address);
		CHECK(tracked::assigned == 1);
		CHECK(tracked::live == live_before);

		tracked::throw_on_move_assign = true;
		cepo::result<void, tracked> c(cepo::result_error<tracked>(12));
		const int live_before_c = tracked::live;
		c = std::move(a);
		tracked::throw_on_move_assign = false;
		CHECK(c.is_exceptional());
		CHECK(tracked::live == live_before_c - 1);
	}

	//7. the error branch assigns in place too: a throwing assignment destroys the
	//target's error object exactly once and records the original exception
	{
		cepo::result<int, tracked> a{cepo::result_error<tracked>(20)};
		cepo::result<int, tracked> b{cepo::result_error<tracked>(21)};
		const int live_before = tracked::live;
		const int destroyed_before = tracked::destroyed;

		tracked::throw_on_move_assign = true;
		a = std::move(b);
		tracked::throw_on_move_assign = false;

		CHECK(a.is_exceptional());
		CHECK(tracked::live == live_before - 1);
		CHECK(tracked::destroyed == destroyed_before + 1);
		CHECK(b.is_error());
		CHECK(b.unwrap_error().payload == 21);	//the source is untouched

		//the recorded exception is the one the assignment threw
		CHECK(a.get_exception() != nullptr);
		try
		{
			std::rethrow_exception(a.get_exception());
			CHECK(false);
		}
		catch (const std::runtime_error& e)
		{
			CHECK(std::string(e.what()) == "move assign");
		}
	}

	//8. exceptional on either side: an exceptional target contributes no
	//payload to destroy, and an exceptional source shares its exception
	{
		tracked::throw_on_move_ctor = true;
		tracked_result exceptional_target{cepo::result_value<tracked>(30)};
		tracked::throw_on_move_ctor = false;
		CHECK(exceptional_target.is_exceptional());

		tracked_result source{cepo::result_value<tracked>(31)};
		const int live_before = tracked::live;
		const int destroyed_before = tracked::destroyed;

		exceptional_target = std::move(source);
		CHECK(exceptional_target.is_ok());
		CHECK(exceptional_target.unwrap_value().payload == 31);
		CHECK(tracked::live == live_before + 1);		//the new payload
		CHECK(tracked::destroyed == destroyed_before);

		//ok <- exceptional: the payload is destroyed once, the exception shared
		tracked::throw_on_move_ctor = true;
		tracked_result exceptional_source{cepo::result_value<tracked>(32)};
		tracked::throw_on_move_ctor = false;
		std::exception_ptr shared = exceptional_source.get_exception();

		const int live_before_flip = tracked::live;
		const int destroyed_before_flip = tracked::destroyed;

		exceptional_target = std::move(exceptional_source);
		CHECK(exceptional_target.is_exceptional());
		CHECK(exceptional_target.get_exception() == shared);
		CHECK(exceptional_source.is_exceptional());
		CHECK(exceptional_source.get_exception() == shared);
		CHECK(tracked::live == live_before_flip - 1);
		CHECK(tracked::destroyed == destroyed_before_flip + 1);

		//exceptional <- exceptional: no payload anywhere, nothing destroyed
		tracked::throw_on_move_ctor = true;
		tracked_result other_exceptional{cepo::result_value<tracked>(33)};
		tracked::throw_on_move_ctor = false;
		std::exception_ptr other = other_exceptional.get_exception();

		const int live_before_share = tracked::live;
		const int destroyed_before_share = tracked::destroyed;

		exceptional_target = std::move(other_exceptional);
		CHECK(exceptional_target.is_exceptional());
		CHECK(exceptional_target.get_exception() == other);
		CHECK(tracked::live == live_before_share);
		CHECK(tracked::destroyed == destroyed_before_share);
	}

	//9. the same source used twice: the moved-from object is still a normal
	//object, so nothing is leaked or destroyed twice
	{
		tracked_result source{cepo::result_value<tracked>(40)};
		tracked_result target{cepo::result_value<tracked>(41)};
		const int live_before = tracked::live;

		target = std::move(source);
		CHECK(target.is_ok());
		target = std::move(source);		//again, from the moved-from source
		CHECK(target.is_ok());
		CHECK(tracked::live == live_before);
	}

	//10. failing repeatedly: each round destroys one object and the target
	//can be restored every time
	{
		tracked_result victim{cepo::result_value<tracked>(50)};
		tracked_result donor{cepo::result_value<tracked>(51)};
		const int baseline = tracked::live;

		for (int i = 0; i < 3; ++i)
		{
			const int live_before = tracked::live;
			const int destroyed_before = tracked::destroyed;

			tracked::throw_on_move_assign = true;
			victim = std::move(donor);
			tracked::throw_on_move_assign = false;

			CHECK(victim.is_exceptional());
			CHECK(tracked::live == live_before - 1);
			CHECK(tracked::destroyed == destroyed_before + 1);
			CHECK(donor.is_ok());

			tracked_result restore{cepo::result_value<tracked>(60 + i)};
			victim = std::move(restore);
			CHECK(victim.is_ok());
			//the restore temporary still holds its moved-from object here
			CHECK(tracked::live == baseline + 1);
		}
		CHECK(tracked::live == baseline);	//the temporaries are gone again
	}

	std::printf("live=%d destroyed=%d  (live must be 0)\n", tracked::live, tracked::destroyed);
	CHECK(tracked::live == 0);
	std::printf("assign_lifetime: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
