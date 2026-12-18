//A visitor must be callable for every alternative with the matching value
//category. This visitor only accepts const std::string&, so it cannot handle
//the first alternative int& and visit must reject the call.
#include "cepo/variant.hpp"

#include <string>

struct string_only
{
	int operator()(const std::string&) const { return 0; }
};

int main()
{
	cepo::variant<int, std::string> value(1);
	cepo::visit(string_only(), value);
	return 0;
}
