//callable_traits rejects types that are not callable signatures or classes
//with a unique operator().
#include "cepo/callable/traits.hpp"

static_assert(sizeof(cepo::callable_traits<int>) > 0, "force instantiation");

int main()
{
	return 0;
}
