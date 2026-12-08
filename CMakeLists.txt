cmake_minimum_required(VERSION 3.20)
project(AutoUnit VERSION 0.1.0 LANGUAGES CXX)

# ヘッダーの版は手で書く。ここの版とずれたまま出さないよう、構成で止める。
file(READ include/auto_unit/version.h version_header)
foreach(part MAJOR MINOR PATCH)
	if(NOT version_header MATCHES "#define AUTO_UNIT_VERSION_${part} ${PROJECT_VERSION_${part}}[\r\n]")
		message(FATAL_ERROR "include/auto_unit/version.h does not match the project version ${PROJECT_VERSION}")
	endif()
endforeach()

option(AUTO_UNIT_BUILD_TESTS "Build the AutoUnit tests" ${PROJECT_IS_TOP_LEVEL})
option(AUTO_UNIT_BUILD_GENERATOR "Build auto_unit_gen" ON)

add_library(auto_unit INTERFACE)
add_library(auto_unit::auto_unit ALIAS auto_unit)
target_include_directories(auto_unit INTERFACE
	$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
	$<INSTALL_INTERFACE:include>)
target_compile_features(auto_unit INTERFACE cxx_std_20)

if(AUTO_UNIT_BUILD_GENERATOR OR AUTO_UNIT_BUILD_TESTS)
	add_subdirectory(tools)
endif()

if(AUTO_UNIT_BUILD_TESTS)
	enable_testing()
	add_subdirectory(tests)
endif()
