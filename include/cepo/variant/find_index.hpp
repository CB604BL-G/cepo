//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_FIND_INDEX_HPP
#define CEPO_VARIANT_FIND_INDEX_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/variant/npos.hpp"
#include <cstddef>
#include <type_traits>

CEPO_NAMESPACE_START;

template<typename... Ts>
class variant;

CEPO_NAMESPACE_END;

CEPO_IMPL_NAMESPACE_START;

template<typename ToFind, bool found, std::size_t index, typename... Ts>
struct variant_find_index_helper;

template<typename ToFind, std::size_t I>
struct variant_find_index_helper<
	ToFind, false, I>
{
	static constexpr std::size_t index = variant_npos;
};


template<typename ToFind, std::size_t I>
struct variant_find_index_helper<
	ToFind, true, I>
{
	static constexpr std::size_t index = I;
};

template<typename ToFind, std::size_t I, typename T, typename... Ts>
struct variant_find_index_helper<
	ToFind, false, I, T, Ts...>
	: variant_find_index_helper<
		ToFind, std::is_same<ToFind, T>::value, I + 1, Ts...>
{};


template<typename ToFind, std::size_t I, typename T, typename... Ts>
struct variant_find_index_helper<
	ToFind, true, I, T, Ts...>
{
	static constexpr std::size_t index = I;
};

template<typename ToFind, typename LeastOne, typename... ATs>
struct variant_find_index
	: variant_find_index_helper<
		ToFind,
		std::is_same<ToFind, LeastOne>::value,
		0, ATs...>
{};

template<typename ToFind, typename Variant>
struct variant_find_index_in;

template<typename ToFind, typename... Ts>
struct variant_find_index_in<ToFind, variant<Ts...>>
	: variant_find_index<ToFind, Ts...>
{};

template<typename ToFind, typename... Ts>
struct variant_find_index_in<ToFind, const variant<Ts...>>
	: variant_find_index<ToFind, Ts...>
{};

template<typename ToFind, typename... Ts>
struct variant_find_index_in<ToFind, volatile variant<Ts...>>
	: variant_find_index<ToFind, Ts...>
{};

template<typename ToFind, typename... Ts>
struct variant_find_index_in<ToFind, const volatile variant<Ts...>>
	: variant_find_index<ToFind, Ts...>
{};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_FIND_INDEX_HPP
