#include <cassert>
#include <concepts>
#include <cstdint>
#include <cstdlib>
#include <expected>
#include <type_traits>
#include <utility>
#include <variant>

class error1
{
public:
    auto propagate() noexcept -> std::unexpected<error1> { return std::unexpected(*this); }
};

class error2
{
public:
    auto propagate() noexcept -> std::unexpected<error2> { return std::unexpected(*this); }
};

template <typename... Err>
class error_variant
{
public:
    template <typename E>
        requires(std::same_as<std::remove_cvref_t<E>, Err> || ...)
    constexpr error_variant(E&& err) noexcept
        : m_errors(std::forward<E>(err))
    {
    }

    auto propagate() const noexcept -> std::unexpected<error_variant>
    {
        return std::unexpected<Err...>(*this);
    }

    template <typename Self, typename Visitor>
    constexpr auto visit(this Self&& self, Visitor&& v) noexcept -> decltype(auto)
    {
        return std::forward<Self>(self).m_errors.visit(std::forward<Visitor>(v));
    }

private:
    std::variant<Err...> m_errors;
};

namespace {
    auto func1() noexcept -> std::expected<void, error1> { return {}; }

    auto func2() noexcept -> std::expected<void, error2> { return {}; }

    auto func() noexcept -> std::expected<void, error_variant<error1, error2>>
    {
        auto f1 = func1();
        auto f2 = func2();

        if (!f1) { return f1.error().propagate(); }
        if (!f2) { return f2.error().propagate(); }

        return {};
    }
}

auto main() -> std::int32_t
{
    auto _ = func();
    return EXIT_SUCCESS;
}