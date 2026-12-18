//The bounded-array extension takes no constructor arguments.
#include "cepo/memory/make_unique.hpp"

int main()
{
	auto value = cepo::make_unique<int[5]>(3);
	return value == nullptr ? 1 : 0;
}
