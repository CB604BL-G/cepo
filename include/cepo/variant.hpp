//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_HPP
#define CEPO_VARIANT_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/type_traits/conjunction.hpp"
#include "cepo/type_traits/remove_cvref.hpp"
#include "cepo/variant/best_match.hpp"
#include "cepo/variant/copy_construction_base.hpp"
#include "cepo/variant/is_ambiguous.hpp"
#include "cepo/variant/npos.hpp"
#include "cepo/variant/traits.hpp"
#include <cstddef>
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
		conjunction<std::is_destructible<Ts>...>::value,
		"cepo::variant: variant cannot have a non-destructible type as an alternative.");

private:
	using variant_traits = impl::variant_traits<Ts...>;
	using first_type = typename variant_traits::first_type;

	using base = impl::variant_copy_construction_base<
		variant_traits::copy_construction, Ts...>;

	using member_table = impl::variant_special_member_table<Ts...>;

	using base::get_address;
	using base::set_index;

	template<typename T>
	T* get_address_as() noexcept { return static_cast<T*>(get_address()); }

	template<typename T>
	const T* get_address_as() const noexcept { return static_cast<const T*>(get_address()); }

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

	using base::is_valueless_by_exception;
	using base::index;
};

CEPO_NAMESPACE_END;

#endif //CEPO_VARIANT_HPP
