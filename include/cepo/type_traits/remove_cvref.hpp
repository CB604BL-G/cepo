//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_TYPE_TRAITS_REMOVE_CVREF_HPP
#define CEPO_TYPE_TRAITS_REMOVE_CVREF_HPP

#include "cepo/configs/namespace_macro.hpp"
#include <type_traits>

CEPO_NAMESPACE_START;

template<typename T>
struct remove_cvref
	: std::remove_cv<
		typename std::remove_reference<T>::type>
{};

CEPO_NAMESPACE_END;

#endif //CEPO_TYPE_TRAITS_REMOVE_CVREF_HPP
