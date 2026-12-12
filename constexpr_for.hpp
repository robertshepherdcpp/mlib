#pragma once

#include <cstddef>
#include <utility>

namespace mlib
{
    struct with_indexes {};

    template<std::size_t Count>
    struct sequence
    {
        static constexpr std::size_t size = Count;

        constexpr auto operator()(auto&& loop_operation) const
        {
            [&]<std::size_t... Is>(std::index_sequence<Is...>)
            {
                (((void)Is, loop_operation()), ...);
            }(std::make_index_sequence<Count>{});
        }

        template<std::size_t... indexes>
        constexpr auto operator()(auto&& loop_operation, std::index_sequence<indexes...>) const
        {
            (loop_operation(indexes), ...);
        }
    };

    template<auto Val, auto condition, auto operation, std::size_t Count = 0>
    constexpr auto make_sequence_impl()
    {
        if constexpr (condition(Val))
        {
            return make_sequence_impl<operation(Val), condition, operation, Count + 1>();
        }
        else
        {
            return sequence<Count>{};
        }
    }

    template<auto Val, auto condition, auto operation>
    constexpr auto make_sequence()
    {
        return make_sequence_impl<Val, condition, operation, 0>();
    }

    template<auto Val, auto condition, auto operation>
    struct constexpr_for
    {
        constexpr constexpr_for(auto&& loop_operation)
        {
            constexpr auto s = make_sequence<Val, condition, operation>();
            s(std::forward<decltype(loop_operation)>(loop_operation));
        }

        constexpr constexpr_for(auto&& loop_operation, with_indexes)
        {
            constexpr auto s = make_sequence<Val, condition, operation>();
            s(std::forward<decltype(loop_operation)>(loop_operation), std::make_index_sequence<decltype(s)::size>{});
        }
    };
} // namespace mlib