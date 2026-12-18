//The object overload requires T to be constructible from the arguments.
#include "cepo/memory/make_unique.hpp"

struct no_default
{
	explicit no_default(int) {}
};

int main()
{
	auto value = cepo::make_unique<no_default>();
	return value == nullptr ? 1 : 0;
}
