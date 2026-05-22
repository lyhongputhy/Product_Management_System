cmake_minimum_required(VERSION 3.14)
project(ProductManagementSystem)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)


FetchContent_Declare(
  xlnt
  GIT_REPOSITORY https://github.com/tfussell/xlnt.git
  GIT_TAG        master
)
FetchContent_MakeAvailable(xlnt)


FetchContent_Declare(
  tabulate
  GIT_REPOSITORY https://github.com/p-ranav/tabulate.git
  GIT_TAG        master
)
FetchContent_MakeAvailable(tabulate)


add_executable(ProductManagementSystem
    main.cpp
    src/Product.cpp
    src/ExcelUtils.cpp
    src/MenuUtils.cpp
)

target_include_directories(ProductManagementSystem PRIVATE include)

target_link_libraries(ProductManagementSystem PRIVATE xlnt tabulate)

add_custom_command(TARGET ProductManagementSystem POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/build/_deps/xlnt-build/source/Release/xlnt.dll"
        $<TARGET_FILE_DIR:ProductManagementSystem>
)
