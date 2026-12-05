#include "cepo/callable/call_result.hpp"
#include "cepo/variant.hpp"
#include "cepo/variant/best_match.hpp"
#include "cepo/variant/find_index.hpp"
#include "cepo/variant/is_ambiguous.hpp"
#include "cepo/variant/npos.hpp"
#include "cepo/variant/storage.hpp"
#include <cstdio>
#include <type_traits>

struct ndc
{
	ndc() = delete;
};

auto main() -> int
{
	cepo::variant<const long, int> v = 12UL;
}
