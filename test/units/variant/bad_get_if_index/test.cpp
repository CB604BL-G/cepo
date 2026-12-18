//get_if<I> must reject an out-of-range index when its pointer result type is
//formed, just like get<I> rejects it for the reference result type.
#include "cepo/variant.hpp"

#include <string>

int main()
{
	cepo::variant<int, std::string> value(1);
	(void)cepo::get_if<2>(&value);
	return 0;
}
