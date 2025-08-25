cmake_minimum_required(VERSION 3.10)

project(CrowCppApi)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES "src/*.cpp")

find_package(fmt CONFIG REQUIRED)
find_package(Crow CONFIG REQUIRED)
find_package(Boost COMPONENTS system thread REQUIRED)

add_executable(CrowCppApi ${SOURCES})

target_include_directories(CrowCppApi PRIVATE src)

target_compile_definitions(CrowCppApi PRIVATE PROJECT_SOURCE_DIR="${PROJECT_SOURCE_DIR}")

target_link_libraries(CrowCppApi
	PRIVATE
	fmt::fmt
	Crow::Crow
	Boost::system
	Boost::thread
)

