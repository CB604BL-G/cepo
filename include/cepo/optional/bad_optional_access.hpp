//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_OPTIONAL_BAD_OPTIONAL_ACCESS_HPP
#define CEPO_OPTIONAL_BAD_OPTIONAL_ACCESS_HPP

#include "cepo/configs/namespace_macro.hpp"
#include <exception>

CEPO_NAMESPACE_START;

class bad_optional_access : public std::exception
{
public:
	bad_optional_access() noexcept = default;
	bad_optional_access(const bad_optional_access&) noexcept = default;
	bad_optional_access(bad_optional_access&&) noexcept = default;
	bad_optional_access& operator=(const bad_optional_access&) noexcept = default;
	bad_optional_access& operator=(bad_optional_access&&) noexcept = default;
	~bad_optional_access() noexcept override = default;

	const char* what() const noexcept override;
};

CEPO_NAMESPACE_END;

#endif //CEPO_OPTIONAL_BAD_OPTIONAL_ACCESS_HPP
