#pragma once

#include "error_code.hpp"
#include "error_type.hpp"

#include <expected>

namespace status {
    using ec    = error_code;
    using error = error_type<error_code>;

    template <typename T>
    using result = std::expected<T, error>;

    template <typename T, typename EC>
    using result_type = std::expected<T, error_type<EC>>;
}