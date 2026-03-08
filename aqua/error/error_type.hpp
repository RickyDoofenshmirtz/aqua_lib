#pragma once

#include <expected>
#include <ranges>
#include <source_location>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace status {
    template <typename EC>
    class error_type
    {
    public:
        using error_code = EC;
        using self_type  = error_type<EC>;

        [[nodiscard]]
        static auto construct(
            error_code ec,
            std::string message          = "",
            std::source_location src_loc = std::source_location::current()) noexcept
            -> std::unexpected<self_type>
        {
            return std::unexpected<self_type>(
                self_type{ std::move(ec), std::move(message), src_loc.function_name() });
        }

        [[nodiscard]]
        auto propagate(std::source_location loc = std::source_location::current()) noexcept
            -> std::unexpected<self_type>
        {
            m_trace.emplace_back(loc.function_name());
            return std::unexpected<self_type>(std::move(*this));
        }

        [[nodiscard]]
        auto transform_message(const std::string_view message) noexcept -> self_type&
        {
            if (!m_message.empty()) { m_message += " -> "; }
            m_message += message;
            return *this;
        }

        [[nodiscard]]
        auto transform_and_propagate(
            const std::string_view message,
            std::source_location loc = std::source_location::current()) noexcept
            -> std::unexpected<self_type>
        {
            m_trace.emplace_back(loc.function_name());
            return std::unexpected<self_type>(std::move(transform_message(message)));
        }

        [[nodiscard]] auto code() const noexcept -> const error_code& { return m_ec; }

        [[nodiscard]] auto message() const noexcept -> const std::string& { return m_message; }

        [[nodiscard]]
        auto stack_trace() const noexcept -> std::string
        {
            std::string trace;
            for (const auto& str : m_trace | std::ranges::views::reverse) //
            {
                trace += " \n- ";
                trace += str;
            }
            return trace;
        }

    private:
        explicit error_type(error_code ec, std::string message, std::string_view loc) noexcept
            : m_ec(std::move(ec)), m_message(std::move(message))
        {
            m_trace.emplace_back(loc);
        }

        error_code m_ec;
        std::string m_message;
        std::vector<std::string> m_trace;
    };
} // namespace status