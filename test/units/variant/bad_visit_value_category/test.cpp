//An rvalue visit passes alternatives as rvalues. This visitor only accepts
//non-const lvalue references, so it cannot be called for an rvalue variant and
//the value-category check must reject it.
#include "cepo/variant.hpp"

#include <string>
#include <utility>

struct lvalue_only
{
	int operator()(int&) const { return 0; }
	int operator()(std::string&) const { return 0; }
};

int main()
{
	cepo::variant<int, std::string> value(1);
	cepo::visit(lvalue_only(), std::move(value));
	return 0;
}
