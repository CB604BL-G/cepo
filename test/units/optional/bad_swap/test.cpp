//swap requires T to be move-constructible and swappable; immovable has neither.
#include "cepo/optional.hpp"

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
	cepo::optional<immovable> lhs;
	cepo::optional<immovable> rhs;
	lhs.swap(rhs);
	return 0;
}
