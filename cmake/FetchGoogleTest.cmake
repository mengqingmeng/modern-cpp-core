# cmake/FetchGoogleTest.cmake（官方推荐写法）
include(FetchContent)
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.18.0
    # 防止 gtest 覆盖父项目的编译选项
    FIND_PACKAGE_ARGS NAMES GTest
)
FetchContent_MakeAvailable(googletest)

# Windows 下让 gtest 用父项目的运行时库设置
if(MSVC)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
endif()
