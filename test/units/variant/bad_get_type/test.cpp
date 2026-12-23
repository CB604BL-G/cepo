//get<T> only accepts an exact alternative type. long is not an alternative of
//variant<int, std::string>, so the type lookup must fail at compile time.
#include "cepo/variant.hpp"

#include <string>

int main()
{
	cepo::variant<int, std::string> value(1);
	(void)cepo::get<long>(value);
	return 0;
}
