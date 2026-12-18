//callable_traits and callable_traits_of classify function types, abominable
//function types, function pointers, member-function pointers and functors with
//a unique operator(), including qualifiers, argument types and class types.
#include "cepo/callable/arg_type_at.hpp"
#include "cepo/callable/traits.hpp"

#include <cstdio>
#include <type_traits>

namespace
{
	struct object
	{
		int method(int) const &
		{
			return 0;
		}
	};

	struct functor
	{
		int operator()(char) const
		{
			return 0;
		}
	};

	using plain_function = int(int, char);
	using variadic_function = int(int, ...);
	using function_pointer = long(*)(short);
	using member_pointer = int (object::*)(int) const &;
	using abominable = int(int) const volatile &&;

	template<typename T>
	auto class_type_probe(int) -> decltype(
		static_cast<typename cepo::callable_traits<T>::class_type*>(nullptr),
		std::true_type{});

	template<typename T>
	std::false_type class_type_probe(...);

	template<typename T>
	struct has_class_type : decltype(class_type_probe<T>(0))
	{};
}

static_assert(cepo::callable_traits<plain_function>::fixed_arg_count == 2,
	"two fixed arguments");
static_assert(!cepo::callable_traits<plain_function>::is_c_style_variadic_function,
	"plain function");
static_assert(!cepo::callable_traits<plain_function>::is_pointer_to_function,
	"not a function pointer");
static_assert(!cepo::callable_traits<plain_function>::is_pointer_to_member_function,
	"not a member pointer");
static_assert(std::is_same<
	cepo::callable_traits<plain_function>::arg_type_at<0>, int>::value,
	"first argument type");
static_assert(std::is_same<
	cepo::callable_traits<plain_function>::arg_type_at<1>, char>::value,
	"second argument type");
static_assert(std::is_same<
	cepo::arg_type_at<plain_function, 0>, int>::value,
	"arg_type_at alias");
static_assert(std::is_same<
	cepo::callable_traits<plain_function>::return_type, int>::value,
	"return type");
static_assert(!has_class_type<plain_function>::value,
	"plain functions have no class type member");

static_assert(cepo::callable_traits<variadic_function>::is_c_style_variadic_function,
	"C-style variadic function");
static_assert(cepo::callable_traits<function_pointer>::is_pointer_to_function,
	"function pointer");
static_assert(!cepo::callable_traits<function_pointer>::is_pointer_to_member_function,
	"function pointer is not a member pointer");

static_assert(cepo::callable_traits<member_pointer>::is_pointer_to_member_function,
	"member function pointer");
static_assert(cepo::callable_traits<member_pointer>::is_const_qualified,
	"const-qualified member function");
static_assert(cepo::callable_traits<member_pointer>::is_ref_qualified,
	"ref-qualified member function");
static_assert(cepo::callable_traits<member_pointer>::is_lvalue_ref_qualified,
	"lvalue-ref-qualified member function");
static_assert(!cepo::callable_traits<member_pointer>::is_rvalue_ref_qualified,
	"not rvalue-ref-qualified");
static_assert(std::is_same<
	cepo::callable_traits<member_pointer>::class_type, object>::value,
	"class type");
static_assert(std::is_same<
	cepo::callable_traits<member_pointer>::return_type, int>::value,
	"member return type");

static_assert(cepo::callable_traits<abominable>::is_const_qualified,
	"abominable const");
static_assert(cepo::callable_traits<abominable>::is_volatile_qualified,
	"abominable volatile");
static_assert(cepo::callable_traits<abominable>::is_ref_qualified,
	"abominable ref");
static_assert(cepo::callable_traits<abominable>::is_rvalue_ref_qualified,
	"abominable rvalue ref");

static_assert(cepo::callable_traits<functor>::is_pointer_to_member_function,
	"functor is classified through operator()");
static_assert(std::is_same<
	cepo::callable_traits<functor>::class_type, functor>::value,
	"functor class type");
static_assert(std::is_same<
	cepo::callable_traits_of<const functor&>::class_type, functor>::value,
	"callable_traits_of strips top-level cv and reference");
static_assert(std::is_same<
	cepo::callable_traits_of<int (&)(char)>::return_type, int>::value,
	"callable_traits_of accepts function references");

int main()
{
	std::printf("traits: ok\n");
	return 0;
}
