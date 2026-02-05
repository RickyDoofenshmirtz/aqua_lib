#pragma once

#include <chrono>
#include <print>
#include <ratio>
#include <string_view>

namespace status {
    class timer
    {
    public:
        using clock = std::chrono::high_resolution_clock;

        explicit timer() noexcept
            : m_begin(clock::now())
        {
        }

        [[nodiscard]] static auto construct() noexcept -> timer { return timer{}; }

        [[nodiscard]] auto clone() const noexcept -> timer { return { *this }; }

        void reset() noexcept { m_begin = clock::now(); }

        [[nodiscard]]
        auto elapsed_sec() const noexcept -> double
        {
            return std::chrono::duration_cast<std::chrono::duration<double>>(clock::now() - m_begin)
                .count();
        }

        [[nodiscard]]
        auto elapsed_ms() const noexcept -> double
        {
            return std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(
                       clock::now() - m_begin)
                .count();
        }

        void print_elapsed_sec(std::string_view label = "Elapsed time") const noexcept
        {
            std::println("{}: {:.6f} s", label, elapsed_sec());
        }

        void print_elapsed_ms(std::string_view label = "Elapsed time") const noexcept
        {
            std::println("{}: {:.6f} ms", label, elapsed_ms());
        }

    private:
        std::chrono::time_point<clock> m_begin;
    };
}