add_executable(integral_tests
    test_integration.cpp
)

target_link_libraries(integral_tests PRIVATE
    common
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(integral_tests)
