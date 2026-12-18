//emplace requires T to be constructible from the forwarded arguments.
#include "cepo/optional.hpp"

struct target
{
	explicit target(int) {}
};

int main()
{
	cepo::optional<target> value(cepo::in_place, 1);
	value.emplace(1, 2);
	return 0;
}
