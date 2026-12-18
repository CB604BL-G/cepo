//Comparison requires the contained types to be comparable by CEPO's
//comparators; a type without operator== has no comparison overload.
#include "cepo/optional.hpp"

struct no_comparison
{
};

int main()
{
	cepo::optional<no_comparison> lhs;
	cepo::optional<no_comparison> rhs;
	return lhs == rhs ? 1 : 0;
}
