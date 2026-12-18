//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_CALLABLE_ARG_LIST_HPP
#define CEPO_CALLABLE_ARG_LIST_HPP

#include "cepo/configs/namespace_macro.hpp"
#include <cstddef>

CEPO_IMPL_NAMESPACE_START;

//A boolean flag without a member type: inheriting std::integral_constant would
//leak its own `type` into try_at and break SFINAE detection.
template<bool Value>
struct arg_list_try_at_flag
{
	static constexpr bool value = Value;
};

template<bool Value>
constexpr bool arg_list_try_at_flag<Value>::value;

CEPO_IMPL_NAMESPACE_END;

CEPO_NAMESPACE_START;

template<typename... Args>
class arg_list
{
private:
	template<std::size_t leftover, typename Head, typename... Tail>
	struct at_impl
	{
		using type = typename at_impl<leftover - 1, Tail...>::type;
	};

	template<typename Head, typename... Tail>
	struct at_impl<0, Head, Tail...>
	{
		using type = Head;
	};

	//Used to prevent excessive instantiation.
	template<std::size_t index, bool valid = (index < sizeof...(Args))>
	struct at_helper
	{
		using type = void;
	};

	template<std::size_t index>
	struct at_helper<index, true>
	{
		using type = typename at_impl<index, Args...>::type;
	};

	//try_at keeps the probing capability that at deliberately drops: an
	//out-of-range index has value == false and no member type, so it can be
	//used in SFINAE detection without triggering a static assertion.
	template<std::size_t index, bool Valid = (index < sizeof...(Args))>
	struct try_at_impl : impl::arg_list_try_at_flag<false>
	{};

	template<std::size_t index>
	struct try_at_impl<index, true> : impl::arg_list_try_at_flag<true>
	{
		using type = typename at_impl<index, Args...>::type;
	};

public:
	static constexpr std::size_t size = sizeof...(Args);

	template<std::size_t index>
	struct at
	{
		static_assert(
			index < sizeof...(Args),
			"cepo::arg_list::at: out of range");

		using type = typename at_helper<index>::type;
	};

	template<std::size_t index>
	struct try_at : try_at_impl<index>
	{};
};

#if not defined(__cpp_inline_variables)
template<typename... Args>
constexpr std::size_t arg_list<Args...>::size;
#endif //not defined(__cpp_inline_variables)

CEPO_NAMESPACE_END;

#endif //CEPO_CALLABLE_ARG_LIST_HPP
