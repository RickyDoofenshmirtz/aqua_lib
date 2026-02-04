file(GLOB_RECURSE HEAD_FILES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/*)
add_library(lib_aqua ${HEAD_FILES})
target_include_directories(lib_aqua PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
