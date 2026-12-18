//arg_type_at forwards to the strict at interface of callable_traits.
#include "cepo/callable/arg_type_at.hpp"

using bad = cepo::arg_type_at<int(int), 1>;

int main()
{
	return 0;
}
