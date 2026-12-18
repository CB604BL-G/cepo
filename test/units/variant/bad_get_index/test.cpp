//get<I> requires I to name an alternative. Index 2 is out of range for a
//variant with two alternatives, so variant_alternative must reject it.
#include "cepo/variant.hpp"

#include <string>

int main()
{
	cepo::variant<int, std::string> value(1);
	(void)cepo::get<2>(value);
	return 0;
}
