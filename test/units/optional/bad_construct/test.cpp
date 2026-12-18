//A value constructor requires T to be constructible from the argument.
#include "cepo/optional.hpp"

int main()
{
	cepo::optional<int> invalid("text");
	return 0;
}
