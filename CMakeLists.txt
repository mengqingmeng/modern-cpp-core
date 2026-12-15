cmake_minimum_required(VERSION 3.26)

project(modern-cpp-core VERSION 1.0 LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

# 1. 全局设置只在这里做，子目录不做全局污染
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 4. 添加子目录
add_subdirectory(common)

# 自动发现所有章节
file(GLOB CHAPTER_DIRS
    CONFIGURE_DEPENDS
    LIST_DIRECTORIES true
    RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/ch*"
)
foreach(dir ${CHAPTER_DIRS})
    if(IS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/${dir})
        get_filename_component(chapter ${dir} NAME)
        message(STATUS "Adding chapter: ${chapter}")
        add_subdirectory(${dir})
    endif()
endforeach()

# 3. 添加测试
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    enable_testing()
    include(FetchGoogleTest)
    include(GoogleTest)
    add_subdirectory(tests)
endif()