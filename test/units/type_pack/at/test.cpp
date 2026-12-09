//at<I> names the I-th type of the pack. An index outside the pack is a
//substitution failure, so a probe can report the miss instead of failing the
//compilation, and a far out of range index must not walk the pack at all.
//
//The probe uses overload resolution rather than cepo::void_t: void_t has its
//own item, and an item must not lean on another component under test, or a
//single fault would fail both and point at neither.
#include "cepo/utility/type_pack.hpp"

#include <cstddef>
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

template<typename Pack, std::size_t index>
auto probe(int) -> decltype(
	static_cast<typename Pack::template at<index>*>(nullptr),
	std::true_type{});

template<typename Pack, std::size_t index>
std::false_type probe(...);

template<typename Pack, std::size_t index>
struct has_at : decltype(probe<Pack, index>(0)) {};

using pack = cepo::type_pack<int, char, long>;

int main()
{
	CHECK((std::is_same<pack::at<0>, int>::value));
	CHECK((std::is_same<pack::at<1>, char>::value));
	CHECK((std::is_same<pack::at<2>, long>::value));

	CHECK((has_at<pack, 0>::value));
	CHECK((has_at<pack, 2>::value));
	CHECK((!has_at<pack, 3>::value));
	CHECK((!has_at<cepo::type_pack<>, 0>::value));

	//The range test happens before the recursion, so a large index is
	//rejected instead of instantiated a thousand levels deep.
	CHECK((!has_at<pack, 1000>::value));

	std::printf("type_pack.at: ok\n");
	return g_fail ? 1 : 0;
}
