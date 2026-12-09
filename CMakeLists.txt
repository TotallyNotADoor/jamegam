cmake_minimum_required(VERSION 3.22)

if(NOT DEFINED PROJECT_NAME)
    get_filename_component(PROJECT_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
endif()

project(${PROJECT_NAME} CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(JSON_BuildTests OFF CACHE BOOL "" FORCE)
set(JSON_Install OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

add_subdirectory(nicetea)

add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE nicetea)

if(PLATFORM STREQUAL "Web")
	 set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".html")

	 target_link_options(${PROJECT_NAME} PRIVATE
		  "-sUSE_GLFW=3"
		  "-sASYNCIFY"
		  "--shell-file" "${CMAKE_SOURCE_DIR}/raylib/src/minshell.html"
	 )
elseif(PLATFORM STREQUAL "Desktop")
	 if(WIN32)
		  target_link_libraries(${PROJECT_NAME} PRIVATE winmm opengl32)
	 endif()
endif()
