#pragma once

#include <cstddef> // std::size_t

#include "tuple.hpp" // mlib::tuple
#include "get.hpp"   // mlib::get

namespace mlib
{
	template<auto to_find, typename T>
	constexpr auto find_helper(const mlib::tuple<T>& tup) -> bool
	{
		return mlib::get<0>(tup) == to_find;
	}

	template<auto to_find, typename T, typename... Ts>
	constexpr auto find_helper(const mlib::tuple<T, Ts...>& tup) -> bool
	{
		if (mlib::get<0>(tup) == to_find)
		{
			return true;
		}
		else
		{
			return find_helper<to_find>(tup.second);
		}
	}

	template<auto to_find, typename... Ts>
	constexpr auto find(const mlib::tuple<Ts...>& t) -> bool
	{
		return find_helper<to_find>(t);
	}
} // namespace mlib