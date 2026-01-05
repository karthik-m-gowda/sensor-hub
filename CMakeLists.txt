cmake_minimum_required(VERSION 3.16)
project(sensor_hub C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)
#set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

#---------------spdlog(logging)---------------------
FetchContent_Declare(
	spdlog
	GIT_REPOSITORY https://github.com/gabime/spdlog.git
	GIT_TAG v1.13.0
	)

FetchContent_MakeAvailable(spdlog)

#---------------yaml-cpp(configuration)-------------
find_package(yaml-cpp REQUIRED)

#-------------Drivers  (C Layer) ------------------

add_library(drivers STATIC
	drivers/temp_driver.c
	)

target_include_directories(drivers PUBLIC
	${PROJECT_SOURCE_DIR}/include
	)

#------------- Sensor Abstractions ----------------
add_library(core_sensors
	core/sensors/TempSensor.cpp
	)

target_link_libraries(core_sensors
	PRIVATE drivers
	)

add_library(core_manager
	core/SensorManager.cpp
	)

target_link_libraries(core_manager
	PRIVATE 
	 core_sensors
	 spdlog::spdlog
	)

add_library(core_config core/ConfigLoader.cpp)

target_link_libraries(core_config
       	PUBLIC yaml-cpp)

target_include_directories(core_config 
	PUBLIC 
	${PROJECT_SOURCE_DIR})
add_subdirectory(apps/hubd)
