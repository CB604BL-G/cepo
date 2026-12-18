//Value assignment requires T to be both constructible and assignable.
#include "cepo/optional.hpp"

struct target
{
	explicit target(int) {}
};

struct unrelated
{
};

int main()
{
	cepo::optional<target> value;
	value = unrelated();
	return 0;
}
