//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_HAS_UNIQUE_TYPES_HPP
#define CEPO_VARIANT_HAS_UNIQUE_TYPES_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/type_traits/conjunction.hpp"
#include "cepo/type_traits/negation.hpp"
#include <type_traits>

CEPO_IMPL_NAMESPACE_START;

template<typename... Ts>
struct variant_has_unique_types : std::true_type {};

template<typename T, typename... Ts>
struct variant_has_unique_types<T, Ts...>
	: conjunction<
		negation<std::is_same<T, Ts>>...,
		variant_has_unique_types<Ts...>>
{};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_HAS_UNIQUE_TYPES_HPP
