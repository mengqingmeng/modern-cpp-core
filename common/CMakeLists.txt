add_library(
    common STATIC
    src/timer.cpp
    src/print.cpp
)

# 使用此静态库时，不用再指定头文件路径，CMake会自动添加include目录
target_include_directories(common PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
# 指定编译器特性，CMake会自动为使用此库的目标添加编译器选项
target_compile_features(common PUBLIC cxx_std_20)