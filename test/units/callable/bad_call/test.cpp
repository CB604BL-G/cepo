//cepo::call has no overload for a non-callable object.
#include "cepo/callable/call.hpp"

struct non_callable
{};

int main()
{
	cepo::call(non_callable());
	return 0;
}
