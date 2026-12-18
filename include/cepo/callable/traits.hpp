//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_CALLABLE_TRAITS_HPP
#define CEPO_CALLABLE_TRAITS_HPP

#include "cepo/callable/has_unique_call_operator.hpp"
#include "cepo/callable/t_tags.hpp"
#include "cepo/configs/namespace_macro.hpp"
#include "cepo/utility/type_pack.hpp"
#include <cstddef>
#include <type_traits>

//Not considering noexcept compatibility for C++17 for now.

//callable_traits matches the type you pass exactly. For an expression type
//with top-level cv or reference qualifiers, pass the stripped type yourself,
//or use the callable_traits_of convenience alias at the end of this header.
CEPO_IMPL_NAMESPACE_START;

template<typename... Ts>
struct callable_traits {};

/*For base function type*/
template<typename Ret, typename... Args>
struct callable_traits<Ret(Args...)>
{
	//category
	static constexpr bool is_c_style_variadic_function = false;
	static constexpr bool is_pointer_to_function = false;
	static constexpr bool is_pointer_to_member_function = false;

	//qualifiers
	static constexpr bool is_const_qualified = false;
	static constexpr bool is_volatile_qualified = false;
	static constexpr bool is_ref_qualified = false;
	static constexpr bool is_lvalue_ref_qualified = false;
	static constexpr bool is_rvalue_ref_qualified = false;
	
	using fixed_arg_types = type_pack<Args...>;

	static constexpr std::size_t fixed_arg_count = fixed_arg_types::size;

	template<std::size_t index>
	using arg_type_at = typename fixed_arg_types::template at<index>;

	using return_type = Ret;
};

/*For abominable function type*/
//only-cv qualified
template<typename Ret, typename... Args>
struct callable_traits<Ret(Args...) const>
	: callable_traits<Ret(Args...)>
{
	static constexpr bool is_const_qualified = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args...) volatile>
	: callable_traits<Ret(Args...)>
{
	static constexpr bool is_volatile_qualified = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args...) const volatile>
	: callable_traits<Ret(Args...) const>
{
	static constexpr bool is_volatile_qualified = true;
};

//lvalue-ref qualified
template<typename Ret, typename... Args>
struct callable_traits<Ret(Args...) &>
	: callable_traits<Ret(Args...)>
{
	static constexpr bool is_ref_qualified = true;
	static constexpr bool is_lvalue_ref_qualified = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args...) const &>
	: callable_traits<Ret(Args...) const>
{
	static constexpr bool is_ref_qualified = true;
	static constexpr bool is_lvalue_ref_qualified = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args...) volatile &>
	: callable_traits<Ret(Args...) volatile>
{
	static constexpr bool is_ref_qualified = true;
	static constexpr bool is_lvalue_ref_qualified = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args...) const volatile &>
	: callable_traits<Ret(Args...) const volatile>
{
	static constexpr bool is_ref_qualified = true;
	static constexpr bool is_lvalue_ref_qualified = true;
};

//rvalue-ref qualified
template<typename Ret, typename... Args>
struct callable_traits<Ret(Args...) &&>
	: callable_traits<Ret(Args...)>
{
	static constexpr bool is_ref_qualified = true;
	static constexpr bool is_rvalue_ref_qualified = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args...) const &&>
	: callable_traits<Ret(Args...) const>
{
	static constexpr bool is_ref_qualified = true;
	static constexpr bool is_rvalue_ref_qualified = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args...) volatile &&>
	: callable_traits<Ret(Args...) volatile>
{
	static constexpr bool is_ref_qualified = true;
	static constexpr bool is_rvalue_ref_qualified = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args...) const volatile &&>
	: callable_traits<Ret(Args...) const volatile>
{
	static constexpr bool is_ref_qualified = true;
	static constexpr bool is_rvalue_ref_qualified = true;
};

/*For c-style variadic function type*/
template<typename Ret, typename... Args>
struct callable_traits<Ret(Args..., ...)>
	: callable_traits<Ret(Args...)>
{
	static constexpr bool is_c_style_variadic_function = true;
};

//only-cv qualified
template<typename Ret, typename... Args>
struct callable_traits<Ret(Args..., ...) const>
	: callable_traits<Ret(Args...) const>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args..., ...) volatile>
	: callable_traits<Ret(Args...) volatile>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args..., ...) const volatile>
	: callable_traits<Ret(Args...) const volatile>
{
	static constexpr bool is_c_style_variadic_function = true;
};

//lvalue-ref qualified
template<typename Ret, typename... Args>
struct callable_traits<Ret(Args..., ...) &>
	: callable_traits<Ret(Args...) &>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args..., ...) const &>
	: callable_traits<Ret(Args...) const &>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args..., ...) volatile &>
	: callable_traits<Ret(Args...) volatile &>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args..., ...) const volatile &>
	: callable_traits<Ret(Args...) const volatile &>
{
	static constexpr bool is_c_style_variadic_function = true;
};

//rvalue-ref qualified
template<typename Ret, typename... Args>
struct callable_traits<Ret(Args..., ...) &&>
	: callable_traits<Ret(Args...) &&>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args..., ...) const &&>
	: callable_traits<Ret(Args...) const &&>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args..., ...) volatile &&>
	: callable_traits<Ret(Args...) volatile &&>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(Args..., ...) const volatile &&>
	: callable_traits<Ret(Args...) const volatile &&>
{
	static constexpr bool is_c_style_variadic_function = true;
};

/*For pointer to function type*/
//the type cannot be with any function-qualifiers
template<typename Ret, typename... Args>
struct callable_traits<Ret(*)(Args...)>
	: callable_traits<Ret(Args...)>
{
	static constexpr bool is_pointer_to_function = true;
};

template<typename Ret, typename... Args>
struct callable_traits<Ret(*)(Args..., ...)>
	: callable_traits<Ret(*)(Args...)>
{
	static constexpr bool is_c_style_variadic_function = true;
};

/*For pointer to member function type*/
template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args...)>
	: callable_traits<Ret(Args...)>
{
	static constexpr bool is_pointer_to_member_function = true;
	using class_type = T;
};

//only-cv qualified
template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args...) const>
	: callable_traits<Ret(Args...) const>
{
	static constexpr bool is_pointer_to_member_function = true;
	using class_type = T;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args...) volatile>
	: callable_traits<Ret(Args...) volatile>
{
	static constexpr bool is_pointer_to_member_function = true;
	using class_type = T;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args...) const volatile>
	: callable_traits<Ret(Args...) const volatile>
{
	static constexpr bool is_pointer_to_member_function = true;
	using class_type = T;
};

//lvalue-ref qualified
template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args...) &>
	: callable_traits<Ret(Args...) &>
{
	static constexpr bool is_pointer_to_member_function = true;
	using class_type = T;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args...) const &>
	: callable_traits<Ret(Args...) const &>
{
	static constexpr bool is_pointer_to_member_function = true;
	using class_type = T;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args...) volatile &>
	: callable_traits<Ret(Args...) volatile &>
{
	static constexpr bool is_pointer_to_member_function = true;
	using class_type = T;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args...) const volatile &>
	: callable_traits<Ret(Args...) const volatile &>
{
	static constexpr bool is_pointer_to_member_function = true;
	using class_type = T;
};

//rvalue-ref qualified
template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args...) &&>
	: callable_traits<Ret(Args...) &&>
{
	static constexpr bool is_pointer_to_member_function = true;
	using class_type = T;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args...) const &&>
	: callable_traits<Ret(Args...) const &&>
{
	static constexpr bool is_pointer_to_member_function = true;
	using class_type = T;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args...) volatile &&>
	: callable_traits<Ret(Args...) volatile &&>
{
	static constexpr bool is_pointer_to_member_function = true;
	using class_type = T;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args...) const volatile &&>
	: callable_traits<Ret(Args...) const volatile &&>
{
	static constexpr bool is_pointer_to_member_function = true;
	using class_type = T;
};

/*For c-style variadic pointer to member function type*/
template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args..., ...)>
	: callable_traits<Ret(T::*)(Args...)>
{
	static constexpr bool is_c_style_variadic_function = true;
};

//only-cv qualified
template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args..., ...) const>
	: callable_traits<Ret(T::*)(Args...) const>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args..., ...) volatile>
	: callable_traits<Ret(T::*)(Args...) volatile>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args..., ...) const volatile>
	: callable_traits<Ret(T::*)(Args...) const volatile>
{
	static constexpr bool is_c_style_variadic_function = true;
};

//lvalue-ref qualified
template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args..., ...) &>
	: callable_traits<Ret(T::*)(Args...) &>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args..., ...) const &>
	: callable_traits<Ret(T::*)(Args...) const &>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args..., ...) volatile &>
	: callable_traits<Ret(T::*)(Args...) volatile &>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args..., ...) const volatile &>
	: callable_traits<Ret(T::*)(Args...) const volatile &>
{
	static constexpr bool is_c_style_variadic_function = true;
};

//rvalue-ref qualified
template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args..., ...) &&>
	: callable_traits<Ret(T::*)(Args...) &&>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args..., ...) const &&>
	: callable_traits<Ret(T::*)(Args...) const &&>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args..., ...) volatile &&>
	: callable_traits<Ret(T::*)(Args...) volatile &&>
{
	static constexpr bool is_c_style_variadic_function = true;
};

template<typename T, typename Ret, typename... Args>
struct callable_traits<Ret(T::*)(Args..., ...) const volatile &&>
	: callable_traits<Ret(T::*)(Args...) const volatile &&>
{
	static constexpr bool is_c_style_variadic_function = true;
};

/*For class types with operator() (functors, lambdas, etc.)*/
template<typename F>
struct callable_traits<F>
	: callable_traits<
		typename std::conditional<std::is_class<F>::value,
			impl::is_class_type, impl::is_not_class_type
		>::type,
		F>
{};

template<typename F>
struct callable_traits<impl::is_class_type, F>
	: callable_traits<
		typename std::conditional<
			has_unique_call_operator<F>::value,
			is_with_a_unique_call_operator, is_not_with_a_unique_call_operator
		>::type,
		F>
{};

template<typename F>
struct callable_traits<impl::is_with_a_unique_call_operator, F>
	: callable_traits<decltype(&F::operator())>
{};

/*The following are all out-of-class definitions*/
#if not defined(__cpp_inline_variables)

/*For base function type*/
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...)>::is_c_style_variadic_function;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...)>::is_pointer_to_function;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...)>::is_pointer_to_member_function;

template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...)>::is_const_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...)>::is_volatile_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...)>::is_ref_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...)>::is_lvalue_ref_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...)>::is_rvalue_ref_qualified;

template<typename Ret, typename... Args>
constexpr std::size_t callable_traits<Ret(Args...)>::fixed_arg_count;

/*For abominable function type*/
//only-cv qualified
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) const>::is_const_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) volatile>::is_volatile_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) const volatile>::is_volatile_qualified;

//lvalue-ref qualified
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) &>::is_ref_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) &>::is_lvalue_ref_qualified;

template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) const &>::is_ref_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) const &>::is_lvalue_ref_qualified;

template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) volatile &>::is_ref_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) volatile &>::is_lvalue_ref_qualified;

template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) const volatile &>::is_ref_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) const volatile &>::is_lvalue_ref_qualified;

//rvalue-ref qualified
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) &&>::is_ref_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) &&>::is_rvalue_ref_qualified;

template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) const &&>::is_ref_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) const &&>::is_rvalue_ref_qualified;

template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) volatile &&>::is_ref_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) volatile &&>::is_rvalue_ref_qualified;

template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) const volatile &&>::is_ref_qualified;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args...) const volatile &&>::is_rvalue_ref_qualified;

/*For c-style variadic function type*/
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args..., ...)>::is_c_style_variadic_function;

//only-cv qualified
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args..., ...) const>::is_c_style_variadic_function;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args..., ...) volatile>::is_c_style_variadic_function;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args..., ...) const volatile>::is_c_style_variadic_function;

//lvalue-ref qualified
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args..., ...) &>::is_c_style_variadic_function;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args..., ...) const &>::is_c_style_variadic_function;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args..., ...) volatile &>::is_c_style_variadic_function;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args..., ...) const volatile &>::is_c_style_variadic_function;

//rvalue-ref qualified
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args..., ...) &&>::is_c_style_variadic_function;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args..., ...) const &&>::is_c_style_variadic_function;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args..., ...) volatile &&>::is_c_style_variadic_function;
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(Args..., ...) const volatile &&>::is_c_style_variadic_function;

/*For pointer to function type*/
template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(*)(Args...)>::is_pointer_to_function;

template<typename Ret, typename... Args>
constexpr bool callable_traits<Ret(*)(Args..., ...)>::is_c_style_variadic_function;

/*For pointer to member function type*/
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args...)>::is_pointer_to_member_function;

//only-cv qualified
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args...) const>::is_pointer_to_member_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args...) volatile>::is_pointer_to_member_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args...) const volatile>::is_pointer_to_member_function;

//lvalue-ref qualified
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args...) &>::is_pointer_to_member_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args...) const &>::is_pointer_to_member_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args...) volatile &>::is_pointer_to_member_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args...) const volatile &>::is_pointer_to_member_function;

//rvalue-ref qualified
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args...) &&>::is_pointer_to_member_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args...) const &&>::is_pointer_to_member_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args...) volatile &&>::is_pointer_to_member_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args...) const volatile &&>::is_pointer_to_member_function;

/*For c-style variadic pointer to member function type*/
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args..., ...)>::is_c_style_variadic_function;

//only-cv qualified
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args..., ...) const>::is_c_style_variadic_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args..., ...) volatile>::is_c_style_variadic_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args..., ...) const volatile>::is_c_style_variadic_function;

//lvalue-ref qualified
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args..., ...) &>::is_c_style_variadic_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args..., ...) const &>::is_c_style_variadic_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args..., ...) volatile &>::is_c_style_variadic_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args..., ...) const volatile &>::is_c_style_variadic_function;

//rvalue-ref qualified
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args..., ...) &&>::is_c_style_variadic_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args..., ...) const &&>::is_c_style_variadic_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args..., ...) volatile &&>::is_c_style_variadic_function;
template<typename T, typename Ret, typename... Args>
constexpr bool callable_traits<Ret(T::*)(Args..., ...) const volatile &&>::is_c_style_variadic_function;

#endif //not defined(__cpp_inline_variables)

CEPO_IMPL_NAMESPACE_END;

CEPO_NAMESPACE_START;

//class_type is present when the callable carries a class, that is pointer
//to member functions, and class types holding a unique operator(). Its
//value is the class that declares the member function, so a functor that
//inherits operator() reports the base class, while a lambda reports its
//own closure type. It is always an unqualified class type, the cv and
//reference qualifiers of the member function never reach it.
//For plain function types, function pointers, and any type that matches no
//specialization, class_type is absent. The absence is the signal itself,
//there is no sentinel value to compare against, so detection goes through
//a void_t style probe where the missing member is a substitution failure.
//Absence only means this traits does not describe a class, it does not
//tell a non-callable type from a callable one, is_callable answers that.
//Top-level cv and reference qualifiers on the argument are not removed,
//see the note at the top of this file.
template<typename F>
struct callable_traits
	: impl::callable_traits<F>
{};

//Convenience for callables passed as expressions: removes top-level cv and
//reference qualifiers before selecting a specialization. Qualifiers that are
//part of a function type (for example `int(int) const &`) are preserved.
template<typename F>
using callable_traits_of = callable_traits<
	typename std::remove_cv<typename std::remove_reference<F>::type>::type>;

CEPO_NAMESPACE_END;

#endif //CEPO_CALLABLE_TRAITS_HPP
