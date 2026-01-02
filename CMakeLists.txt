cmake_minimum_required(VERSION 3.16)
project(sensor_hub C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)
#set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
	spdlog
	GIT_REPOSITORY https://github.com/gabime/spdlog.git
	GIT_TAG v1.13.0
	)

FetchContent_MakeAvailable(spdlog)

add_subdirectory(apps/hubd)
