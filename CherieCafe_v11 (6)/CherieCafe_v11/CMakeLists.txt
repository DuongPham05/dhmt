cmake_minimum_required(VERSION 3.10)
project(CherieCafe VERSION 11.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- Find packages ----
find_package(OpenGL REQUIRED)

# Try to locate GLUT / freeglut
find_package(GLUT QUIET)
if(NOT GLUT_FOUND)
    # Fallback: pkg-config
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        pkg_check_modules(GLUT freeglut)
    endif()
endif()

# ---- Source files ----
set(SOURCES
    main.cpp
    src/primitives.cpp
    src/camera.cpp
    src/input.cpp
    src/scene.cpp
    src/architecture.cpp
    src/furniture.cpp
    src/lighting.cpp
    src/bar_counter.cpp
    src/decoration.cpp
    src/door.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

# ---- Include directories ----
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${OPENGL_INCLUDE_DIR}
)

if(GLUT_FOUND)
    target_include_directories(${PROJECT_NAME} PRIVATE ${GLUT_INCLUDE_DIRS})
endif()

# ---- Link libraries ----
if(WIN32)
    target_link_libraries(${PROJECT_NAME}
        ${OPENGL_LIBRARIES}
        ${GLUT_LIBRARIES}
    )
elseif(APPLE)
    target_link_libraries(${PROJECT_NAME}
        "-framework OpenGL"
        "-framework GLUT"
    )
else()
    # Linux
    target_link_libraries(${PROJECT_NAME}
        ${OPENGL_LIBRARIES}
        ${GLUT_LIBRARIES}
        GL GLU glut m
    )
endif()

# ---- Compiler warnings ----
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W3)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE
        -Wall -Wextra -Wno-unused-parameter -Wno-unused-variable
    )
endif()

# ---- Output info ----
message(STATUS "CherieCafe v11 – Source files: ${SOURCES}")
