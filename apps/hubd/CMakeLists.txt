add_executable(hubd main.cpp)
target_include_directories(hubd PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(hubd PRIVATE spdlog::spdlog)
