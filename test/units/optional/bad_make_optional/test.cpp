//make_optional<T>(args...) requires T to be constructible from those args.
#include "cepo/optional.hpp"

struct target
{
	explicit target(int) {}
};

int main()
{
	cepo::optional<target> value = cepo::make_optional<target>(1, 2);
	return value.has_value() ? 0 : 1;
}
