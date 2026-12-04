#include "cepo/callable/call_result.hpp"
#include "cepo/variant.hpp"
#include "cepo/variant/best_match.hpp"
#include "cepo/variant/storage.hpp"
#include <cstdio>
#include <type_traits>

struct ndc
{
	ndc() = delete;
};

auto main() -> int
{
	using overloads = cepo::impl::variant_overloads<int, bool, char, int>;
	using result = cepo::call_result<overloads, int>::type;

	static_assert(std::is_same<result, int>::value, "");
}
