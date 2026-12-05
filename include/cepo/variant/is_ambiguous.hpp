//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_IS_AMBIGUOUS_HPP
#define CEPO_VARIANT_IS_AMBIGUOUS_HPP

#include "cepo/configs/namespace_macro.hpp"
#include <cstddef>
#include <type_traits>

CEPO_IMPL_NAMESPACE_START;

template<std::size_t count, typename D, typename... Ts>
struct variant_is_ambiguous_counter;

template<std::size_t count, typename D, typename T, typename... Ts>
struct variant_is_ambiguous_counter<count, D, T, Ts...>
	: variant_is_ambiguous_counter<
		count + std::is_same<
			typename std::remove_cv<D>::type,
			typename std::remove_cv<T>::type
		>::value, D, Ts...>
{};

template<std::size_t count, typename D, typename T>
struct variant_is_ambiguous_counter<count, D, T>
{
	static constexpr bool value =
		(count + std::is_same<
			typename std::remove_cv<D>::type,
			typename std::remove_cv<T>::type
		>::value) > 1;
};

template<typename BestType, typename LeastOne, typename... ATs>
struct variant_is_ambiguous
	: variant_is_ambiguous_counter<0, BestType, LeastOne, ATs...>
{};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_IS_AMBIGUOUS_HPP
