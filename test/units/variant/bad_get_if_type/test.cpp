//get_if<T> uses the same exact alternative lookup as get<T>. An unrelated
//type must be rejected when the return type is formed.
#include "cepo/variant.hpp"

#include <string>

int main()
{
	cepo::variant<int, std::string> value(1);
	(void)cepo::get_if<long>(&value);
	return 0;
}
