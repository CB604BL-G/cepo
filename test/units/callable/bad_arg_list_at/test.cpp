//arg_list::at is strict: an out-of-range index is rejected at compile time.
#include "cepo/callable/arg_list.hpp"

using bad = cepo::arg_list<int>::at<1>::type;

int main()
{
	return 0;
}
