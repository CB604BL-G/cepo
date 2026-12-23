//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_ACCESS_HPP
#define CEPO_VARIANT_ACCESS_HPP

#include "cepo/configs/namespace_macro.hpp"

CEPO_IMPL_NAMESPACE_START;

struct variant_access
{
	template<typename V>
	static auto get_address(V& v) noexcept -> decltype(v.variant_raw_address())
	{
		return v.variant_raw_address();
	}
};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_ACCESS_HPP
