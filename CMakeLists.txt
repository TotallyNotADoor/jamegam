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


#utils
file(GLOB_RECURSE UTILS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/utils/*.cpp"
)
if(UTILS_SOURCES)
    add_library(utils STATIC ${UTILS_SOURCES})
    target_include_directories(
    utils PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/utils"
    )
    target_link_libraries(utils PRIVATE
      nicetea
    )
endif()


# music
file(GLOB_RECURSE MUSIC_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/music/*.cpp"
)
if(MUSIC_SOURCES)
    add_library(music STATIC ${MUSIC_SOURCES})
    target_include_directories(
    music PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/music"
    )
    target_link_libraries(music PRIVATE
      nicetea
      $<$<TARGET_EXISTS:utils>:utils>
    )
endif()


# ui
file(GLOB_RECURSE UI_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ui/*.cpp"
)
if(UI_SOURCES)
    add_library(ui STATIC ${UI_SOURCES})
    target_include_directories(
    ui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/ui"
    )
    target_link_libraries(ui PRIVATE
      nicetea
      $<$<TARGET_EXISTS:utils>:utils>
      $<$<TARGET_EXISTS:music>:music>
    )
endif()


# player
file(GLOB_RECURSE PLAYER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/player/*.cpp"
)
if(PLAYER_SOURCES)
    add_library(player STATIC ${PLAYER_SOURCES})
    target_include_directories    (
    player PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/player"
    )
    target_link_libraries(player PRIVATE
      nicetea
      $<$<TARGET_EXISTS:utils>:utils>
      $<$<TARGET_EXISTS:music>:music>
      $<$<TARGET_EXISTS:ui>:ui>
    )
endif()


# objects
file(GLOB_RECURSE OBJECTS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/objects/*.cpp"
)
if(OBJECTS_SOURCES)
    add_library(objects STATIC ${OBJECTS_SOURCES})
    target_include_directories(
    objects PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/objects"
    )
    target_link_libraries(objects PRIVATE
      nicetea
      $<$<TARGET_EXISTS:player>:player>
      $<$<TARGET_EXISTS:utils>:utils>
      $<$<TARGET_EXISTS:music>:music>
   )
endif()


# main.cpp
add_executable(${PROJECT_NAME}
    src/main/main.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    nicetea
    $<$<TARGET_EXISTS:player>:player>
    $<$<TARGET_EXISTS:objects>:objects>
    $<$<TARGET_EXISTS:music>:music>
    $<$<TARGET_EXISTS:utils>:utils>
    $<$<TARGET_EXISTS:ui>:ui>
)

if(PLATFORM STREQUAL "Web")
    set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".html")

    target_link_options(${PROJECT_NAME} PRIVATE
        "-sUSE_GLFW=3"
        "--shell-file" "${CMAKE_SOURCE_DIR}/nicetea/raylib/src/minshell.html"
    )
elseif(PLATFORM STREQUAL "Desktop")
    if(WIN32)
        target_link_libraries(${PROJECT_NAME} PRIVATE winmm opengl32)
    endif()
endif()
