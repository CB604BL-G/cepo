#include "cepo/callable/has_unique_call_operator.hpp"
#include "cepo/callable/traits.hpp"
#include "cepo/utility/type_pack.hpp"
#include "cepo/variant.hpp"
#include <cstddef>
#include <cstdio>
#include <type_traits>

struct ndc
{
	ndc() = delete;
};

template<typename...>
using void_t = void;

template<typename T>
void_t<typename cepo::callable_traits<T>::class_type>
foo(T&&) {std::puts("1");}

void foo(...) {puts("2");}

struct FF{ void operator()(); };

auto main() -> int
{
	cepo::variant<const long, int> v = 12L;
	using my_pack = cepo::type_pack<int, char>;

	foo([](){});

	static_assert(
		cepo::impl::has_unique_call_operator<FF>::value,"");
}
