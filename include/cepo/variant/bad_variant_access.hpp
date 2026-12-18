//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_BAD_VARIANT_ACCESS_HPP
#define CEPO_VARIANT_BAD_VARIANT_ACCESS_HPP

#include "cepo/configs/namespace_macro.hpp"
#include <exception>

CEPO_NAMESPACE_START;

class bad_variant_access : public std::exception
{
public:
	bad_variant_access() noexcept = default;
	bad_variant_access(const bad_variant_access&) noexcept = default;
	bad_variant_access(bad_variant_access&&) noexcept = default;
	bad_variant_access& operator=(const bad_variant_access&) noexcept = default;
	bad_variant_access& operator=(bad_variant_access&&) noexcept = default;
	~bad_variant_access() noexcept override = default;

	const char* what() const noexcept override;
};

CEPO_NAMESPACE_END;

#endif //CEPO_VARIANT_BAD_VARIANT_ACCESS_HPP
