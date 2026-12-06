//Must not compile: E has to be an object type, void is rejected by the
//static_assert in cepo::result and in cepo::result_error.
#include "cepo/result.hpp"
#include "cepo/result/branches.hpp"

auto main() -> int
{
	cepo::result<int, void> r = cepo::result_error<void>();
	(void)r;
	return 0;
}
