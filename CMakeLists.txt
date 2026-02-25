cmake_minimum_required(VERSION 3.24)

project(stringmanip C)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(stringmanip STATIC stringmanip.c stringmanip.h)

if(MSVC)
  target_compile_options(stringmanip PRIVATE /W4 /WX)
else()
  target_compile_options(stringmanip PRIVATE -Wall -Wextra -Wpedantic)
endif()


# Add the directory with the header files for stringmanip. Make this PUBLIC
# so that those are exposed upstream. This is importans if some upstream
# item wants to use stringmanip.h directly.
target_include_directories(stringmanip PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})


# TODO: Use CTest
add_executable(stringmanip_test test.c)
target_link_libraries(stringmanip_test stringmanip)

if(MSVC)
  target_compile_options(stringmanip_test PRIVATE /W4 /WX)
else()
    target_compile_options(stringmanip_test PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Install directory C:/Program Files (x86)/stringmanip/lib.
install(TARGETS stringmanip ARCHIVE DESTINATION lib)
install(FILES stringmanip.h DESTINATION include)
