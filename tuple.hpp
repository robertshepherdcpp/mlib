#pragma once

#include <cstddef>     // std::size_t
#include <type_traits> // std::decay_t
#include <utility>     // std::forward

#include "get.hpp"     // mlib::get

namespace mlib
{
	template<std::size_t i>
	struct index {};

	template<typename T, typename... Ts>
	struct tuple
	{
		T first{};
		tuple<Ts...> second{};

		constexpr auto operator==(const tuple<T, Ts...>& t) const
		{
			return first == t.first && second == t.second;
		}

		constexpr auto operator==(const auto&) const
		{
			return false;
		}

		template <std::size_t I>
		constexpr decltype(auto) operator[](index<I>)
		{
			return mlib::get<I>(*this);
		}

		template <std::size_t I>
		constexpr decltype(auto) operator[](index<I>) const
		{
			return mlib::get<I>(*this);
		}
	};

	template<typename T>
	struct tuple<T>
	{
		T first{};

		constexpr auto operator==(const tuple<T>& t) const
		{
			return first == t.first;
		}

		constexpr auto operator==(const auto&) const
		{
			return false;
		}

		template <std::size_t I>
		constexpr decltype(auto) operator[](index<I>)
		{
			return mlib::get<I>(*this);
		}

		template <std::size_t I>
		constexpr decltype(auto) operator[](index<I>) const
		{
			return mlib::get<I>(*this);
		}
	};

	template<typename Type>
	constexpr auto make_tuple(Type&& type)
	{
		return tuple<std::decay_t<Type>>{ std::forward<Type>(type) };
	}

	template<typename Head, typename... Tail>
	constexpr auto make_tuple(Head&& head, Tail&&... tail)
	{
		return tuple<std::decay_t<Head>, std::decay_t<Tail>...>{
			std::forward<Head>(head),
			make_tuple(std::forward<Tail>(tail)...)
		};
	}

	template< int I, typename T >
	struct tuple_element;

	template< int I, typename Head, typename... Tail >
	struct tuple_element<I, tuple<Head, Tail...>> : tuple_element<I - 1, tuple<Tail...>>
	{
	};

	template< typename Head, typename... Tail >
	struct tuple_element<0, tuple<Head, Tail...>>
	{
		using type = Head;
	};

	template<int I, typename T>
	using tuple_element_t = typename tuple_element<I, T>::type;
} // namespace mlib