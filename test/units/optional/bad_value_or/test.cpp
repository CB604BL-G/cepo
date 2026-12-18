//value_or is removed when the fallback cannot be converted to T.
#include "cepo/optional.hpp"

struct unrelated
{
};

int main()
{
	cepo::optional<int> value;
	(void)value.value_or(unrelated());
	return 0;
}
