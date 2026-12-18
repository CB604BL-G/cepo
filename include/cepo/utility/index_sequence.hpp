//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_UTILITY_INDEX_SEQUENCE_HPP
#define CEPO_UTILITY_INDEX_SEQUENCE_HPP

#include "cepo/configs/namespace_macro.hpp"
#include <cstddef>
#include <type_traits>

CEPO_NAMESPACE_START;

template<typename T, T... Values>
struct integer_sequence
{
	static_assert(std::is_integral<T>::value,
		"cepo::integer_sequence: T must be an integral type");

	using value_type = T;

	static constexpr std::size_t size() noexcept
	{
		return sizeof...(Values);
	}
};

template<std::size_t... Indices>
using index_sequence = integer_sequence<std::size_t, Indices...>;

CEPO_NAMESPACE_END;

CEPO_IMPL_NAMESPACE_START;

template<typename Sequence, std::size_t Remaining>
struct make_index_sequence_impl;

template<std::size_t... Indices, std::size_t Remaining>
struct make_index_sequence_impl<index_sequence<Indices...>, Remaining>
	: make_index_sequence_impl<
		index_sequence<Indices..., sizeof...(Indices)>,
		Remaining - 1>
{};

template<std::size_t... Indices>
struct make_index_sequence_impl<index_sequence<Indices...>, 0>
{
	using type = index_sequence<Indices...>;
};

template<typename T, typename Sequence>
struct make_integer_sequence_impl;

template<typename T, std::size_t... Indices>
struct make_integer_sequence_impl<T, index_sequence<Indices...>>
{
	using type = integer_sequence<T, static_cast<T>(Indices)...>;
};

CEPO_IMPL_NAMESPACE_END;

CEPO_NAMESPACE_START;

template<std::size_t Count>
using make_index_sequence =
	typename impl::make_index_sequence_impl<index_sequence<>, Count>::type;

template<typename T, T Count>
using make_integer_sequence = typename impl::make_integer_sequence_impl<
	T,
	make_index_sequence<static_cast<std::size_t>(Count)>
>::type;

template<typename... Ts>
using index_sequence_for = make_index_sequence<sizeof...(Ts)>;

CEPO_NAMESPACE_END;

#endif //CEPO_UTILITY_INDEX_SEQUENCE_HPP
