//Array elements must be default constructible because new T[]() value-
//initializes every element.
#include "cepo/memory/make_unique.hpp"

struct no_default
{
	no_default() = delete;
	explicit no_default(int) {}
};

int main()
{
	auto value = cepo::make_unique<no_default[3]>();
	return value == nullptr ? 1 : 0;
}
