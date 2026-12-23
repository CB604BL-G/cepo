//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_CALLABLE_CALL_RESULT_HPP
#define CEPO_CALLABLE_CALL_RESULT_HPP

#include "cepo/callable/call_category_macros.hpp"
#include "cepo/callable/is_callable.hpp"
#include "cepo/configs/namespace_macro.hpp"
#include "cepo/type_traits/bool_constant.hpp"
#include "cepo/utility/priority_tag.hpp"

#define BASIC_CALL(F, Args) \
	CEPO_CALLABLE_CALL_CATEGORY_EXPR_BASIC_CALL(F, Args)

#define POINTER_TO_MEMBER_CALL_BY_OBJECT(F, Obj, Args) \
	CEPO_CALLABLE_CALL_CATEGORY_EXPR_POINTER_TO_MEMBER_CALL_BY_OBJECT(F, Obj, Args)

#define POINTER_TO_MEMBER_CALL_BY_POINTER(F, Ptr, Args) \
	CEPO_CALLABLE_CALL_CATEGORY_EXPR_POINTER_TO_MEMBER_CALL_BY_POINTER(F, Ptr, Args)

CEPO_IMPL_NAMESPACE_START;

//A non-callable expression reports value == false and a void sentinel type.
//The sentinel keeps call_result usable in detection idioms; use value (or
//cepo::is_callable) to tell it apart from a genuine void-returning call.
template<bool Callable, typename F, typename... Args>
struct call_result : bool_constant<Callable>
{
	using type = void;
};

template<typename F, typename... Args>
struct call_result<true, F, Args...> : bool_constant<true>
{
private:
	template<typename F_T, typename... Args_T>
	static auto test(priority_tag<2>) ->
		decltype(BASIC_CALL(F_T, Args_T));

	template<typename F_O, typename Obj, typename... Args_O>
	static auto test(priority_tag<1>) ->
		decltype(POINTER_TO_MEMBER_CALL_BY_OBJECT(F_O, Obj, Args_O));

	template<typename F_P, typename Ptr, typename... Args_P>
	static auto test(priority_tag<0>) ->
		decltype(POINTER_TO_MEMBER_CALL_BY_POINTER(F_P, Ptr, Args_P));

public:
	using type = decltype(test<F, Args...>(priority_tag<2>{}));
};

CEPO_IMPL_NAMESPACE_END;

CEPO_NAMESPACE_START;

template<typename F, typename... Args>
struct call_result
	: impl::call_result<is_callable<F, Args...>::value, F, Args...>
{};

CEPO_NAMESPACE_END;

#undef BASIC_CALL
#undef POINTER_TO_MEMBER_CALL_BY_OBJECT
#undef POINTER_TO_MEMBER_CALL_BY_POINTER

#endif //CEPO_CALLABLE_CALL_RESULT_HPP
