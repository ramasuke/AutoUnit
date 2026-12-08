include(FetchContent)
FetchContent_Declare(googletest
	URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

add_executable(auto_unit_tests
	marker_test.cc)
target_include_directories(auto_unit_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(auto_unit_tests PRIVATE auto_unit::auto_unit GTest::gtest_main)
gtest_discover_tests(auto_unit_tests)

add_executable(auto_unit_gen_tests
	gen/options_test.cc)
target_link_libraries(auto_unit_gen_tests PRIVATE auto_unit_gen_lib GTest::gtest_main)
gtest_discover_tests(auto_unit_gen_tests)

foreach(target auto_unit_tests auto_unit_gen_tests)
	if(MSVC)
		target_compile_options(${target} PRIVATE /W4 /WX /utf-8 /permissive-)
	else()
		target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
	endif()
endforeach()
