//index_sequence provides C++11 equivalents of C++14's integer_sequence and
//make_index_sequence. The runtime check expands a generated pack to prove the
//indices are consecutive and usable in ordinary template code.
#include "cepo/utility/index_sequence.hpp"

#include <cstdio>
#include <cstddef>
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

	template<std::size_t... Indices>
	int sum(cepo::index_sequence<Indices...>)
	{
		int total = 0;
		const int expand[] = {0, (total += static_cast<int>(Indices), 0)...};
		(void)expand;
		return total;
	}
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(std::is_same<cepo::make_index_sequence<0>,
	cepo::index_sequence<>>::value, "empty sequence");
static_assert(std::is_same<cepo::make_index_sequence<3>,
	cepo::index_sequence<0, 1, 2>>::value, "three indices");
static_assert(cepo::make_index_sequence<4>::size() == 4, "size()");
static_assert(cepo::index_sequence<5, 6>::size() == 2, "explicit size()");
static_assert(std::is_same<cepo::integer_sequence<int, 1, 2>::value_type,
	int>::value, "value_type");
static_assert(std::is_same<cepo::make_integer_sequence<int, 3>,
	cepo::integer_sequence<int, 0, 1, 2>>::value, "integer sequence");
static_assert(std::is_same<cepo::index_sequence_for<int, char, long>,
	cepo::index_sequence<0, 1, 2>>::value, "index_sequence_for");

int main()
{
	CHECK(sum(cepo::make_index_sequence<0>()) == 0);
	CHECK(sum(cepo::make_index_sequence<1>()) == 0);
	CHECK(sum(cepo::make_index_sequence<5>()) == 10);
	CHECK(sum(cepo::index_sequence_for<int, char, long>()) == 3);

	std::printf("index_sequence: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
