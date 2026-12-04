//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_MATH_HELPER_HPP
#define CEPO_VARIANT_MATH_HELPER_HPP

#include "cepo/configs/namespace_macro.hpp"
#include <cstddef>

CEPO_IMPL_NAMESPACE_START;

template<std::size_t... ns>
struct variant_math_max;

template<>
struct variant_math_max<>
{
	static constexpr std::size_t value = 1;
};

template<std::size_t n, std::size_t... ns>
struct variant_math_max<n, ns...>
{
private:
	static constexpr std::size_t rest = variant_math_max<ns...>::value;

public:
	static constexpr std::size_t value = n > rest ? n : rest;
};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_MATH_HELPER_HPP
