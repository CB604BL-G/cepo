//variant::swap requires every alternative to be move-constructible and
//swappable. immovable has neither operation, so calling the member swap must
//fail the compile-time constraint.
#include "cepo/variant.hpp"

struct immovable
{
	immovable() {}
	immovable(const immovable&) = delete;
	immovable(immovable&&) = delete;
	immovable& operator=(const immovable&) = delete;
	immovable& operator=(immovable&&) = delete;
};

int main()
{
	cepo::variant<immovable, int> lhs;
	cepo::variant<immovable, int> rhs(1);
	lhs.swap(rhs);
	return 0;
}
