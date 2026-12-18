//arg_list provides size and strict at, plus the SFINAE-friendly try_at: an
//out-of-range try_at reports value == false and has no member type.
#include "cepo/callable/arg_list.hpp"

#include <cstdio>
#include <type_traits>

namespace
{
	template<typename...>
	struct make_void
	{
		using type = void;
	};

	template<typename... Ts>
	using void_t = typename make_void<Ts...>::type;

	template<typename T, typename = void>
	struct has_type : std::false_type
	{};

	template<typename T>
	struct has_type<T, void_t<typename T::type>> : std::true_type
	{};

	using list = cepo::arg_list<int, char, long>;
	using empty_list = cepo::arg_list<>;
}

static_assert(list::size == 3, "size");
static_assert(empty_list::size == 0, "empty size");
static_assert(std::is_same<list::at<0>, std::integral_constant<
	std::size_t, 0>>::value == false, "at is not an integral constant");
static_assert(std::is_same<list::at<0>::type, int>::value, "at 0");
static_assert(std::is_same<list::at<1>::type, char>::value, "at 1");
static_assert(std::is_same<list::at<2>::type, long>::value, "at 2");
static_assert(list::try_at<0>::value, "try_at 0 valid");
static_assert(list::try_at<2>::value, "try_at 2 valid");
static_assert(!list::try_at<3>::value, "try_at 3 invalid");
static_assert(!empty_list::try_at<0>::value, "empty try_at invalid");
static_assert(std::is_same<list::try_at<1>::type, char>::value,
	"try_at member type");
static_assert(has_type<list::try_at<2>>::value, "valid try_at has type");
static_assert(!has_type<list::try_at<3>>::value,
	"invalid try_at has no member type");

int main()
{
	std::printf("arg_list: ok\n");
	return 0;
}
