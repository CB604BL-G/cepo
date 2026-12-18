//integer_sequence requires an integral value type.
#include "cepo/utility/index_sequence.hpp"

using bad = cepo::integer_sequence<decltype(nullptr), nullptr>;
static_assert(bad::size() == 2, "force instantiation");

int main()
{
	return 0;
}
