add_library(MYSTL
    redBlackTree.cc
)


add_executable(STL_TESTS
    redBlackTreeTests.cc
)

target_link_libraries(STL_TESTS
    MYSTL
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(STL_TESTS)
