add_executable(test_math test_math.cpp)
target_link_libraries(test_math PRIVATE GTest::gtest_main)
if(APPLE)
    set_property(TARGET test_math APPEND PROPERTY BUILD_RPATH "$<TARGET_FILE_DIR:GTest::gtest_main>")
endif()
gtest_discover_tests(test_math)   # 自动注册每个 test case