//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_DESTRUCTION_BASE_HPP
#define CEPO_VARIANT_DESTRUCTION_BASE_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/type_traits/conjunction.hpp"
#include "cepo/variant/npos.hpp"
#include "cepo/variant/special_member_table.hpp"
#include "cepo/variant/storage.hpp"
#include <cstddef>
#include <new>					// IWYU pragma: keep
#include <type_traits>

CEPO_IMPL_NAMESPACE_START;

template<bool trivially_destructible, typename... Ts>
class variant_destruction_base;

#define CEPO_IMPL_VARIANT_DESTRUCTION_BASE(is_trivially_destructible, destructor)				\
template<typename... Ts>																		\
class variant_destruction_base<is_trivially_destructible, Ts...>								\
{																								\
private:																						\
	variant_storage<Ts...> storage;																\
	std::size_t type_index = variant_npos;														\
																								\
	using member_table = variant_special_member_table<Ts...>;									\
																								\
protected:																						\
	void* get_address() noexcept { return &storage; }											\
	const void* get_address() const noexcept { return &storage; }								\
																								\
	template<typename T>																		\
	T* get_address_as() noexcept { return reinterpret_cast<T*>(&storage); }						\
																								\
	template<typename T>																		\
	const T* get_address_as() const noexcept { return reinterpret_cast<const T*>(&storage); }	\
																								\
	void set_index(std::size_t idx) noexcept { type_index = idx; }								\
																								\
public:																							\
	variant_destruction_base() noexcept = default;												\
	variant_destruction_base(const variant_destruction_base&) noexcept = default;				\
	variant_destruction_base(variant_destruction_base&&) noexcept = default;					\
	variant_destruction_base& operator=(const variant_destruction_base&) noexcept = default;	\
	variant_destruction_base& operator=(variant_destruction_base&&) noexcept = default;			\
																								\
	std::size_t index() const noexcept { return type_index; }									\
	bool is_valueless_by_exception() const noexcept { return index() == variant_npos; }			\
																								\
	destructor																					\
}

#define CEPO_IMPL_VARIANT_DESTRUCTOR_NON_TRIVIAL							\
	~variant_destruction_base()												\
		noexcept(conjunction<std::is_nothrow_destructible<Ts>...>::value)	\
	{																		\
		if (not is_valueless_by_exception())								\
			member_table::destructors[index()](&storage);					\
	}

#define CEPO_IMPL_VARIANT_DESTRUCTOR_TRIVIAL \
	~variant_destruction_base() noexcept = default;

CEPO_IMPL_VARIANT_DESTRUCTION_BASE(false, CEPO_IMPL_VARIANT_DESTRUCTOR_NON_TRIVIAL);

CEPO_IMPL_VARIANT_DESTRUCTION_BASE(true, CEPO_IMPL_VARIANT_DESTRUCTOR_TRIVIAL);

#undef CEPO_IMPL_VARIANT_DESTRUCTOR_NON_TRIVIAL
#undef CEPO_IMPL_VARIANT_DESTRUCTOR_TRIVIAL

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_DESTRUCTION_BASE_HPP
