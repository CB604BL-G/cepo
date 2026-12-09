//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_UTILITY_TYPE_PACK_HPP
#define CEPO_UTILITY_TYPE_PACK_HPP

#include "cepo/configs/namespace_macro.hpp"
#include <cstddef>

CEPO_NAMESPACE_START;

template<typename... Ts>
struct type_pack
{
private:
	template<std::size_t I, bool out_of_range, typename... Xs>
	struct at_impl;

	template<std::size_t I, typename... Xs>
	struct at_impl<I, true, Xs...> {};

	template<std::size_t I, typename X, typename... Xs>
	struct at_impl<I, false, X, Xs...>
		: at_impl<I - 1, false, Xs...>
	{};

	template<typename X, typename... Xs>
	struct at_impl<0, false, X, Xs...>
	{
		using type = X;
	};

	//avoid hard-error
	template<std::size_t I>
	struct at_sfinae
		: at_impl<I, (I >= sizeof...(Ts)), Ts...>
	{};
	
public:
	static constexpr std::size_t size = sizeof...(Ts);

	template<std::size_t index>
	using at = typename at_sfinae<index>::type;
};

#if not defined(__cpp_inline_variables)
template<typename... Ts>
constexpr std::size_t type_pack<Ts...>::size;
#endif //not defined(__cpp_inline_variables)

CEPO_NAMESPACE_END;

#endif //CEPO_UTILITY_TYPE_PACK_HPP
