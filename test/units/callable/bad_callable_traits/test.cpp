//callable_traits rejects types that are not callable signatures or classes
//with a unique operator().
#include "cepo/callable/traits.hpp"

static_assert(sizeof(typename cepo::callable_traits<int>::return_type) > 0,
	"non-callable traits have no return_type");

int main()
{
	return 0;
}
