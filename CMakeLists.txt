cmake_minimum_required(VERSION 3.21)
project(ghost_trap LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

if(NOT EXISTS "${CMAKE_SOURCE_DIR}/lib/SFML/CMakeLists.txt")
    message(FATAL_ERROR "Copy your working SFML 2 folder into ghost_trap/lib/SFML")
endif()

add_subdirectory(lib/SFML)

add_executable(ghost_trap
    main.cpp
    src/game_system.cpp
    src/entity.cpp
    src/ghost.cpp
    src/portal.cpp
    src/grid.cpp
    src/wall.cpp
    src/pathfinding.cpp
    src/scenes.cpp
)

target_include_directories(ghost_trap PRIVATE
    include
    lib/SFML/include
)

target_link_libraries(ghost_trap PRIVATE
    sfml-graphics
    sfml-audio
    sfml-window
    sfml-system
)

# Copy the text asset next to the executable.
add_custom_command(TARGET ghost_trap POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/assets"
    "$<TARGET_FILE_DIR:ghost_trap>/assets"
)

# Keep the DLL fix that worked in Visual Studio.
if(WIN32)
    add_custom_command(TARGET ghost_trap POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:ghost_trap>
            $<TARGET_FILE_DIR:ghost_trap>
        COMMAND_EXPAND_LISTS
    )
endif()

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    PROPERTY VS_STARTUP_PROJECT ghost_trap)
