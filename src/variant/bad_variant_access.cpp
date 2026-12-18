//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#include "cepo/variant/bad_variant_access.hpp"
#include "cepo/configs/namespace_macro.hpp"

CEPO_NAMESPACE_START;

const char* bad_variant_access::what() const noexcept
{
	return "cepo::bad_variant_access: variant does not hold the requested alternative";
}

CEPO_NAMESPACE_END;
