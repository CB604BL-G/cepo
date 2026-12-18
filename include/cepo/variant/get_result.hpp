//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_GET_RESULT_HPP
#define CEPO_VARIANT_GET_RESULT_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/utility/always_false.hpp"
#include "cepo/variant/alternative.hpp"
#include "cepo/variant/find_index.hpp"
#include "cepo/variant/npos.hpp"
#include <cstddef>

CEPO_IMPL_NAMESPACE_START;

template<typename T, typename Variant, std::size_t I, bool Found>
struct variant_get_result_impl;

template<typename T, typename Variant, std::size_t I>
struct variant_get_result_impl<T, Variant, I, true>
{
	using type = typename variant_alternative<I, Variant>::type;
};

template<typename T, typename Variant, std::size_t I>
struct variant_get_result_impl<T, Variant, I, false>
{
	static_assert(
		always_false<T>::value,
		"cepo::get<T>: T is not an alternative of the variant.");
};

template<typename T, typename Variant>
struct variant_get_result
	: variant_get_result_impl<
		T,
		Variant,
		variant_find_index_in<T, Variant>::index,
		variant_find_index_in<T, Variant>::index != variant_npos>
{};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_GET_RESULT_HPP
