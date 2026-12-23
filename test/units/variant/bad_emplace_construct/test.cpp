//emplace<I> requires the selected alternative to be constructible from the
//given arguments. target only accepts one int, so two ints must be rejected.
#include "cepo/variant.hpp"

struct target
{
	explicit target(int) {}
};

int main()
{
	cepo::variant<int, target> value(1);
	value.emplace<target>(1, 2);
	return 0;
}
