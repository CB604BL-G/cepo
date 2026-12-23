//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_HPP
#define CEPO_VARIANT_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/type_traits/conjunction.hpp"
#include "cepo/type_traits/negation.hpp"
#include "cepo/type_traits/remove_cvref.hpp"
#include "cepo/utility/always_false.hpp"
#include "cepo/variant/access.hpp"
#include "cepo/variant/alternative.hpp"
#include "cepo/variant/bad_variant_access.hpp"
#include "cepo/variant/best_match.hpp"
#include "cepo/variant/copy_construction_base.hpp"
#include "cepo/variant/find_index.hpp"
#include "cepo/variant/get_result.hpp"
#include "cepo/variant/has_unique_types.hpp"
#include "cepo/variant/is_ambiguous.hpp"
#include "cepo/variant/npos.hpp"
#include "cepo/variant/storage.hpp"
#include "cepo/variant/swap_traits.hpp"
#include "cepo/variant/traits.hpp"
#include "cepo/variant/visit_traits.hpp"
#include <cstddef>
#include <new>
#include <type_traits>
#include <utility>

CEPO_NAMESPACE_START;

//CEPO deviates from [variant.assign] for the copy assignment operator.
//In the index() != rhs.index() branch, when the alternative held by rhs
//may throw when copy constructed and may not throw when move constructed
//(!is_nothrow_copy_constructible<Tj> && is_nothrow_move_constructible<Tj>)
//the standard falls back to this->operator=(variant(rhs)): a temporary
//variant is copy constructed, then move assigned into *this, so a throwing
//copy constructor leaves *this untouched.
//CEPO does not take that fallback; it stays in the preceding branch and
//copies in place instead, equivalent to
//this->emplace<j>(*std::get_if<j>(std::addressof(rhs))).
//When that copy constructor throws, the alternative *this holds is
//destroyed first and *this becomes valueless_by_exception instead of
//untouched. Measured with libc++ 21: a throwing copy construction during a
//copy assignment leaves the standard library variant unchanged, while CEPO
//reports is_valueless_by_exception() and index() == variant_npos.
//The last step removes the need for any alternative to provide a move
//constructor or a move assignment operator when a copy assignment runs.
//That conclusion follows from the wording of [variant.assign] alone: the
//fallback is spelled this->operator=(variant(rhs)), which names the move
//assignment operator, so the wording implies one is required for a
//potentially throwing copy constructor.
//It is a reading of the standard document, not a measured property of any
//implementation. With libc++ 21, std::variant still compiles a copy
//assignment for an alternative that is noexcept move constructible, throws
//from its copy constructor and deletes its move assignment operator, so the
//conclusion does not hold there. Where this reading and an implementation
//disagree, the implementation defines what a program may rely on.
//The index() == rhs.index() branch is unchanged: the alternative is copy
//assigned in place.

//Naming: the standard provides valueless_by_exception() on variant, CEPO
//names that query is_valueless_by_exception(): predicates carry the is_
//prefix throughout, as is_trivially_* and the other traits do. The
//valueless_by_exception above names the state itself, not a member function.

namespace impl
{
template<typename T, std::size_t I, bool Found>
struct variant_emplace_by_type;

template<typename T, std::size_t I>
struct variant_emplace_by_type<T, I, true>
{
	template<typename Variant, typename... Args>
	static T& call(Variant& self, Args&&... args)
	{
		return self.template emplace<I>(std::forward<Args>(args)...);
	}
};

template<typename T, std::size_t I>
struct variant_emplace_by_type<T, I, false>
{
	template<typename Variant, typename... Args>
	static T& call(Variant&, Args&&...)
	{
		static_assert(
			always_false<T>::value,
			"cepo::variant::emplace: T is not an alternative of the variant.");
		throw 0;
	}
};
}

template<typename... Ts>
class variant : impl::variant_copy_construction_base<
	impl::variant_traits<Ts...>::copy_construction, Ts...>
{
	static_assert(
		sizeof...(Ts) > 0,
		"cepo::variant: variant must consist of at least one alternative.");

	static_assert(
		conjunction<std::is_object<Ts>...>::value,
		"cepo::variant: variant cannot have a non-object type as an alternative.");

	static_assert(
		conjunction<negation<std::is_array<Ts>>...>::value,
		"cepo::variant: variant cannot have an array type as an alternative.");

	static_assert(
		conjunction<std::is_destructible<Ts>...>::value,
		"cepo::variant: variant cannot have a non-destructible type as an alternative.");

	static_assert(
		impl::variant_has_unique_types<Ts...>::value,
		"cepo::variant: variant cannot have duplicate alternative types.");

private:
	using variant_traits = impl::variant_traits<Ts...>;
	using first_type = typename variant_traits::first_type;

	using base = impl::variant_copy_construction_base<
		variant_traits::copy_construction, Ts...>;

	using member_table = impl::variant_special_member_table<Ts...>;

	using base::get_address;
	using base::set_index;

	void* variant_raw_address() noexcept { return get_address(); }
	const void* variant_raw_address() const noexcept { return get_address(); }

	friend struct impl::variant_access;

	template<typename T>
	T* get_address_as() noexcept { return static_cast<T*>(get_address()); }

	template<typename T>
	const T* get_address_as() const noexcept { return static_cast<const T*>(get_address()); }

	void swap_impl(variant& other)
	{
		if (this == &other)
			return;

		if (is_valueless_by_exception())
		{
			if (other.is_valueless_by_exception())
				return;

			const std::size_t other_index = other.index();
			member_table::move_constructors[other_index](
				get_address(), other.get_address());
			set_index(other_index);
			other.set_index(variant_npos);
			member_table::destructors[other_index](other.get_address());
			return;
		}

		if (other.is_valueless_by_exception())
		{
			const std::size_t this_index = index();
			member_table::move_constructors[this_index](
				other.get_address(), get_address());
			other.set_index(this_index);
			set_index(variant_npos);
			member_table::destructors[this_index](get_address());
			return;
		}

		const std::size_t this_index = index();
		const std::size_t other_index = other.index();
		if (this_index == other_index)
		{
			impl::variant_swap_call<
				impl::variant_swap_traits<Ts...>::swappable,
				impl::variant_swap_traits<Ts...>::nothrow,
				Ts...
			>::apply(this_index, get_address(), other.get_address());
			return;
		}

		impl::variant_storage<Ts...> temporary;
		member_table::move_constructors[this_index](
			&temporary, get_address());
		try
		{
			set_index(variant_npos);
			member_table::destructors[this_index](get_address());
			member_table::move_constructors[other_index](
				get_address(), other.get_address());
			set_index(other_index);
			other.set_index(variant_npos);
			member_table::destructors[other_index](other.get_address());
			member_table::move_constructors[this_index](
				other.get_address(), &temporary);
			other.set_index(this_index);
		}
		catch (...)
		{
			member_table::destructors[this_index](&temporary);
			throw;
		}
		member_table::destructors[this_index](&temporary);
	}

public:
	template<
		typename RawType = typename std::remove_cv<first_type>::type,
		typename std::enable_if<
			std::is_default_constructible<RawType>::value,
			bool
		>::type = true>
	variant()
		noexcept(std::is_nothrow_default_constructible<RawType>::value)
	{
		new (get_address()) RawType();
		set_index(0);
	}

	template<
		typename T,
		typename RawType = typename remove_cvref<T>::type,
		typename BestMatch = typename impl::best_match<T, Ts...>::type,
		typename BestMatchType = typename BestMatch::type,
		typename BestMatchRawType = typename std::remove_cv<BestMatchType>::type,
		typename std::enable_if<
			not std::is_same<RawType, variant>::value,
			bool
		>::type = true,
		typename std::enable_if<
			not impl::variant_is_ambiguous<BestMatchType, Ts...>::value,
			bool
		>::type = true,
		typename std::enable_if<
			std::is_constructible<BestMatchRawType, T>::value,
			bool
		>::type = true>
	variant(T&& value)
		noexcept(std::is_nothrow_constructible<BestMatchRawType, T>::value)
	{
		new (get_address()) BestMatchRawType(std::forward<T>(value));
		set_index(BestMatch::index);
	}

	template<
		typename T,
		typename RawType = typename remove_cvref<T>::type,
		typename BestMatch = typename impl::best_match<T, Ts...>::type,
		typename BestMatchType = typename BestMatch::type,
		typename BestMatchRawType = typename std::remove_cv<BestMatchType>::type,
		typename std::enable_if<
			not std::is_same<RawType, variant>::value,
			bool
		>::type = true,
		typename std::enable_if<
			not impl::variant_is_ambiguous<BestMatchType, Ts...>::value,
			bool
		>::type = true,
		typename std::enable_if<
			std::is_constructible<BestMatchRawType, T>::value and
			std::is_assignable<BestMatchType&, T>::value,
			bool
		>::type = true>
	variant& operator=(T&& value)
		noexcept(
			std::is_nothrow_constructible<BestMatchRawType, T>::value and
			std::is_nothrow_assignable<BestMatchType&, T>::value and
			std::is_nothrow_destructible<base>::value)
	{
		if (index() != BestMatch::index)
		{
			if (not is_valueless_by_exception())
			{
				member_table::destructors[index()](get_address());
				set_index(variant_npos);
			}
			
			new (get_address()) BestMatchRawType(std::forward<T>(value));
			set_index(BestMatch::index);
		}
		else
			*static_cast<BestMatchRawType*>(get_address()) = std::forward<T>(value);

		return *this;
	}

	variant(const variant& other) noexcept(noexcept(base(other))) = default;
	variant(variant&& other) noexcept(noexcept(base(std::move(other)))) = default;
	variant& operator=(const variant& other)
		noexcept(noexcept(base::operator=(other))) = default;
	variant& operator=(variant&& other)
		noexcept(noexcept(base::operator=(std::move(other)))) = default;
	~variant() noexcept(std::is_nothrow_destructible<base>::value) = default;

	template<typename T, typename... Args>
	T& emplace(Args&&... args)
	{
		constexpr std::size_t I = impl::variant_find_index<T, Ts...>::index;
		return impl::variant_emplace_by_type<
			T, I, I != variant_npos
		>::call(*this, std::forward<Args>(args)...);
	}

	template<std::size_t I, typename... Args>
	typename variant_alternative<I, variant>::type& emplace(Args&&... args)
	{
		using alternative_type = typename variant_alternative<I, variant>::type;
		using raw_type = typename std::remove_cv<alternative_type>::type;

		static_assert(
			std::is_constructible<raw_type, Args...>::value,
			"cepo::variant::emplace: the alternative is not constructible from these arguments.");

		const std::size_t old_index = index();
		if (old_index != variant_npos)
		{
			set_index(variant_npos);
			member_table::destructors[old_index](get_address());
		}

		new (get_address()) raw_type(std::forward<Args>(args)...);
		set_index(I);
		return *static_cast<raw_type*>(get_address());
	}

	void swap(variant& other)
		noexcept(impl::variant_swap_traits<Ts...>::nothrow)
	{
		static_assert(
			impl::variant_swap_traits<Ts...>::swappable,
			"cepo::variant::swap: every alternative must be move-constructible and swappable.");
		swap_impl(other);
	}

	using base::is_valueless_by_exception;
	using base::index;
};

template<typename T, typename... Ts>
bool holds_alternative(const variant<Ts...>& v) noexcept
{
	constexpr std::size_t I = impl::variant_find_index<T, Ts...>::index;
	static_assert(
		I != variant_npos,
		"cepo::holds_alternative: T is not an alternative of the variant.");
	return v.index() == I;
}

template<std::size_t I, typename... Ts>
typename variant_alternative<I, variant<Ts...>>::type&
get(variant<Ts...>& v)
{
	if (v.index() != I)
		throw bad_variant_access();

	using alternative_type = typename variant_alternative<I, variant<Ts...>>::type;
	return *static_cast<alternative_type*>(impl::variant_access::get_address(v));
}

template<std::size_t I, typename... Ts>
typename variant_alternative<I, const variant<Ts...>>::type&
get(const variant<Ts...>& v)
{
	if (v.index() != I)
		throw bad_variant_access();

	using alternative_type =
		typename variant_alternative<I, const variant<Ts...>>::type;
	return *static_cast<alternative_type*>(impl::variant_access::get_address(v));
}

template<std::size_t I, typename... Ts>
typename variant_alternative<I, variant<Ts...>>::type&&
get(variant<Ts...>&& v)
{
	if (v.index() != I)
		throw bad_variant_access();

	using alternative_type = typename variant_alternative<I, variant<Ts...>>::type;
	return static_cast<alternative_type&&>(
		*static_cast<alternative_type*>(impl::variant_access::get_address(v)));
}

template<std::size_t I, typename... Ts>
typename variant_alternative<I, const variant<Ts...>>::type&&
get(const variant<Ts...>&& v)
{
	if (v.index() != I)
		throw bad_variant_access();

	using alternative_type =
		typename variant_alternative<I, const variant<Ts...>>::type;
	return static_cast<alternative_type&&>(
		*static_cast<alternative_type*>(impl::variant_access::get_address(v)));
}

template<typename T, typename... Ts>
typename impl::variant_get_result<T, variant<Ts...>>::type&
get(variant<Ts...>& v)
{
	return get<impl::variant_find_index<T, Ts...>::index>(v);
}

template<typename T, typename... Ts>
typename impl::variant_get_result<T, const variant<Ts...>>::type&
get(const variant<Ts...>& v)
{
	return get<impl::variant_find_index<T, Ts...>::index>(v);
}

template<typename T, typename... Ts>
typename impl::variant_get_result<T, variant<Ts...>>::type&&
get(variant<Ts...>&& v)
{
	return get<impl::variant_find_index<T, Ts...>::index>(std::move(v));
}

template<typename T, typename... Ts>
typename impl::variant_get_result<T, const variant<Ts...>>::type&&
get(const variant<Ts...>&& v)
{
	return get<impl::variant_find_index<T, Ts...>::index>(std::move(v));
}

template<std::size_t I, typename... Ts>
typename variant_alternative<I, variant<Ts...>>::type*
get_if(variant<Ts...>* v) noexcept
{
	if (v == nullptr or v->index() != I)
		return nullptr;

	using alternative_type = typename variant_alternative<I, variant<Ts...>>::type;
	return static_cast<alternative_type*>(impl::variant_access::get_address(*v));
}

template<std::size_t I, typename... Ts>
typename variant_alternative<I, const variant<Ts...>>::type*
get_if(const variant<Ts...>* v) noexcept
{
	if (v == nullptr or v->index() != I)
		return nullptr;

	using alternative_type =
		typename variant_alternative<I, const variant<Ts...>>::type;
	return static_cast<alternative_type*>(impl::variant_access::get_address(*v));
}

template<typename T, typename... Ts>
typename impl::variant_get_result<T, variant<Ts...>>::type*
get_if(variant<Ts...>* v) noexcept
{
	constexpr std::size_t I = impl::variant_find_index<T, Ts...>::index;
	return get_if<I>(v);
}

template<typename T, typename... Ts>
typename impl::variant_get_result<T, const variant<Ts...>>::type*
get_if(const variant<Ts...>* v) noexcept
{
	constexpr std::size_t I = impl::variant_find_index<T, Ts...>::index;
	return get_if<I>(v);
}

template<typename Visitor, typename... Ts>
typename impl::variant_visit_traits<Visitor, Ts&...>::result_type
visit(Visitor&& visitor, variant<Ts...>& v)
{
	using traits = impl::variant_visit_traits<Visitor, Ts&...>;
	if (v.is_valueless_by_exception())
		throw bad_variant_access();

	return impl::variant_visit_entry<
		traits::valid,
		typename traits::result_type,
		impl::variant_visit_lvalue_policy,
		Visitor,
		Ts...
	>::apply(
		v.index(),
		std::forward<Visitor>(visitor),
		impl::variant_access::get_address(v));
}

template<typename Visitor, typename... Ts>
typename impl::variant_visit_traits<Visitor, const Ts&...>::result_type
visit(Visitor&& visitor, const variant<Ts...>& v)
{
	using traits = impl::variant_visit_traits<Visitor, const Ts&...>;
	if (v.is_valueless_by_exception())
		throw bad_variant_access();

	return impl::variant_visit_entry<
		traits::valid,
		typename traits::result_type,
		impl::variant_visit_const_lvalue_policy,
		Visitor,
		Ts...
	>::apply(
		v.index(),
		std::forward<Visitor>(visitor),
		impl::variant_access::get_address(v));
}

template<typename Visitor, typename... Ts>
typename impl::variant_visit_traits<Visitor, Ts&&...>::result_type
visit(Visitor&& visitor, variant<Ts...>&& v)
{
	using traits = impl::variant_visit_traits<Visitor, Ts&&...>;
	if (v.is_valueless_by_exception())
		throw bad_variant_access();

	return impl::variant_visit_entry<
		traits::valid,
		typename traits::result_type,
		impl::variant_visit_rvalue_policy,
		Visitor,
		Ts...
	>::apply(
		v.index(),
		std::forward<Visitor>(visitor),
		impl::variant_access::get_address(v));
}

template<typename Visitor, typename... Ts>
typename impl::variant_visit_traits<Visitor, const Ts&&...>::result_type
visit(Visitor&& visitor, const variant<Ts...>&& v)
{
	using traits = impl::variant_visit_traits<Visitor, const Ts&&...>;
	if (v.is_valueless_by_exception())
		throw bad_variant_access();

	return impl::variant_visit_entry<
		traits::valid,
		typename traits::result_type,
		impl::variant_visit_const_rvalue_policy,
		Visitor,
		Ts...
	>::apply(
		v.index(),
		std::forward<Visitor>(visitor),
		impl::variant_access::get_address(v));
}

template<typename... Ts>
typename std::enable_if<
	impl::variant_swap_traits<Ts...>::swappable,
	void
>::type swap(variant<Ts...>& lhs, variant<Ts...>& rhs)
	noexcept(impl::variant_swap_traits<Ts...>::nothrow)
{
	lhs.swap(rhs);
}

CEPO_NAMESPACE_END;

#endif //CEPO_VARIANT_HPP
