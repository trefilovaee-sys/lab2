cmake_minimum_required(VERSION 3.10)

if(POLICY CMP0167)
    cmake_policy(SET CMP0167 OLD)
endif()

set(PATCH_VERSION "1" CACHE INTERNAL "Patch version")
set(PROJECT_VESRION 0.0.${PATCH_VERSION})

project(helloworld VERSION ${PROJECT_VESRION})

if(NOT DEFINED VCPKG_TARGET_TRIPLET)
    set(Boost_NO_BOOST_CMAKE ON)
    set(Boost_NO_WARN_NEW_VERSIONS ON)
endif()
find_package(Boost COMPONENTS unit_test_framework REQUIRED)

configure_file(version.h.in version.h)

add_executable(helloworld_cli main.cpp)
add_library(helloworld lib.cpp)
add_executable(test_version test_version.cpp)

add_library(ip_filter_lib ip_filter_lib.cpp)
add_executable(ip_filter ip_filter.cpp)
add_executable(test_ip_filter test_ip_filter.cpp)

set_target_properties(helloworld_cli helloworld test_version ip_filter_lib ip_filter test_ip_filter PROPERTIES
    CXX_STANDARD 14
    CXX_STANDARD_REQUIRED ON
)
target_include_directories(helloworld
    PRIVATE "${CMAKE_BINARY_DIR}"
)

target_link_libraries(helloworld_cli PRIVATE
    helloworld
)
target_link_libraries(test_version PRIVATE
    Boost::unit_test_framework
    helloworld
)
target_link_libraries(ip_filter PRIVATE
    ip_filter_lib
)
target_link_libraries(test_ip_filter PRIVATE
    Boost::unit_test_framework
    ip_filter_lib
)

if (MSVC)
    target_compile_options(helloworld_cli PRIVATE /W4)
    target_compile_options(helloworld PRIVATE /W4)
    target_compile_options(test_version PRIVATE /W4)
    target_compile_options(ip_filter_lib PRIVATE /W4)
    target_compile_options(ip_filter PRIVATE /W4)
    target_compile_options(test_ip_filter PRIVATE /W4)
else ()
    target_compile_options(helloworld_cli PRIVATE -Wall -Wextra -pedantic -Werror)
    target_compile_options(helloworld PRIVATE -Wall -Wextra -pedantic -Werror)
    target_compile_options(test_version PRIVATE -Wall -Wextra -pedantic -Werror)
    target_compile_options(ip_filter_lib PRIVATE -Wall -Wextra -pedantic -Werror)
    target_compile_options(ip_filter PRIVATE -Wall -Wextra -pedantic -Werror)
    target_compile_options(test_ip_filter PRIVATE -Wall -Wextra -pedantic -Werror)
endif()

install(TARGETS helloworld_cli RUNTIME DESTINATION bin)

set(CPACK_GENERATOR DEB)
set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
set(CPACK_PACKAGE_CONTACT example@example.com)
include(CPack)

enable_testing()
add_test(test_version test_version)
add_test(test_ip_filter test_ip_filter)