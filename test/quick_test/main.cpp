#include "cepo/variant.hpp"
#include "cepo/variant/storage.hpp"
#include <cstdio>
#include <type_traits>
#include <vector>

struct ff
{
	void operator()(int){};
};

struct fff : ff
{
	using ff::operator();
	void operator()(long){};
};

struct i : fff
{
	using fff::operator();
};

auto main() -> int
{
	static_assert(std::is_trivially_copyable<cepo::impl::variant_storage<std::vector<int>>>::value, "");
}
