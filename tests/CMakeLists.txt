add_executable(tests
        libs/doctest/doctest/doctest.h
        tests_ans_dsp_common.cpp
        tests_main.cpp)

target_link_libraries(tests ans_dsp)
target_include_directories(tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/libs/doctest/doctest")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/libs/doctest/scripts/cmake")
include(doctest)

doctest_discover_tests(tests)