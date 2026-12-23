//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#include "cepo/optional/bad_optional_access.hpp"
#include "cepo/configs/namespace_macro.hpp"

CEPO_NAMESPACE_START;

const char* bad_optional_access::what() const noexcept
{
	return "cepo::bad_optional_access: optional does not contain a value";
}

CEPO_NAMESPACE_END;
