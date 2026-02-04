#pragma once

#include "error_code.hpp"
#include "error_type.hpp"

namespace status { using error = error_type<error_code>; }