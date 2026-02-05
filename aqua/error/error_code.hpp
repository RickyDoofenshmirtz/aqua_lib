#pragma once

#include <cstdint>

namespace status {
    enum class error_code : std::uint8_t
    {
        overflow,
        division_by_zero,
        empty_resourse,
        exception_thrown,
        invalid_arguments,
        invalid_dimensions,
        invalid_input,
        invalid_operation,
        index_out_of_bound,
        mismatched_length,
        unsupported_arguments,
        unsupported_operation,
        unexpected_zero
    };
}