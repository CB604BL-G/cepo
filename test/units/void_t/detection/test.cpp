//void_t is a probe rather than a plain alias: an ill-formed argument has to
//become a substitution failure, and every argument in the pack takes part,
//not just the first one.
#include "cepo/utility/void_t.hpp"

#include <cstdio>
#include <type_traits>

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
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

struct with_member
{
	using member = int;
};

struct two_members
{
	using first = int;
	using second = char;
};

struct only_first
{
	using first = int;
};

template<typename T, typename = void>
struct has_member : std::false_type {};

template<typename T>
struct has_member<T, cepo::void_t<typename T::member>> : std::true_type {};

template<typename T, typename = void>
struct has_both : std::false_type {};

template<typename T>
struct has_both<T, cepo::void_t<typename T::first, typename T::second>>
	: std::true_type {};

int main()
{
	CHECK((has_member<with_member>::value));
	CHECK((!has_member<int>::value));
	CHECK((!has_member<only_first>::value));

	//Both parameters must be substituted, otherwise has_both would accept a
	//type that only carries the first one.
	CHECK((has_both<two_members>::value));
	CHECK((!has_both<only_first>::value));

	CHECK((std::is_same<cepo::void_t<>, void>::value));
	CHECK((std::is_same<cepo::void_t<int>, void>::value));
	CHECK((std::is_same<cepo::void_t<int, void, char>, void>::value));

	std::printf("void_t.detection: ok\n");
	return g_fail ? 1 : 0;
}
