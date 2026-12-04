//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_STORAGE_HPP
#define CEPO_VARIANT_STORAGE_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/variant/math_helper.hpp"

CEPO_IMPL_NAMESPACE_START;

template<typename... Ts>
union alignas(variant_math_max<alignof(Ts)...>::value)
variant_storage
{
	unsigned char bytes[variant_math_max<sizeof(Ts)...>::value];

	constexpr variant_storage() noexcept = default;
	constexpr variant_storage(const variant_storage&) noexcept = default;
	constexpr variant_storage(variant_storage&&) noexcept = default;
	variant_storage& operator=(const variant_storage&) noexcept = default;
	variant_storage& operator=(variant_storage&&) noexcept = default;
	~variant_storage() noexcept = default;
};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_STORAGE_HPP
