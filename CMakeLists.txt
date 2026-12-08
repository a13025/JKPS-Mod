cmake_minimum_required(VERSION 3.16)
set(CMAKE_CXX_STANDARD 17)

project(JKPS-Mod CXX)

if (WIN32)
    enable_language(RC)
endif()

file(GLOB PROJECT_SOURCE_DIR "Source")
include_directories(${PROJECT_SOURCE_DIR})

file(GLOB_RECURSE SRC_SOURCES "Source/*.cpp")
file(GLOB_RECURSE SRC_HEADERS "Headers/*.hpp")

add_executable(${PROJECT_NAME} ${SRC_SOURCES} ${SRC_HEADERS})

target_compile_options(
	${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    
    -Wcast-align
    -Wcast-qual
    -Wconversion
    -Wctor-dtor-privacy
    -Wenum-compare
    -Wnon-virtual-dtor
    -Wold-style-cast
    -Woverloaded-virtual
    -Wredundant-decls
    -Wsign-conversion
    -Wsign-promo
)

# Chinese UI strings in the source are UTF-8 encoded
if (MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
endif()

# Release-only size trimming for MinGW/GCC: one section per function/data so the
# linker can drop unreachable code, and strip symbols from the final executable.
# Debug builds keep their symbols and default section layout.
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE
        "$<$<CONFIG:Release>:-ffunction-sections>"
        "$<$<CONFIG:Release>:-fdata-sections>"
    )
    target_link_options(${PROJECT_NAME} PRIVATE
        "$<$<CONFIG:Release>:-Wl,--gc-sections>"
        "$<$<CONFIG:Release>:-s>"
    )
endif()



target_compile_definitions(${PROJECT_NAME} PRIVATE COMPILE_FLAGS)
target_compile_definitions(${PROJECT_NAME} PUBLIC PROGRAM_VERSION="0.6.0")

find_package(Threads)

# The release is a single static exe, so always resolve the static SFML variant
# (both CMake's FindSFML module and SFML's own config package honour this flag).
if (WIN32)
    set(SFML_STATIC_LIBRARIES TRUE)
endif()
find_package(SFML 2.5 COMPONENTS system window graphics REQUIRED)

target_link_libraries(${PROJECT_NAME} sfml-system sfml-window sfml-graphics ${CMAKE_THREAD_LIBS_INIT})

# Windows GUI subsystem (no console window) and a statically linked runtime
if (WIN32)
    target_link_options(${PROJECT_NAME} PRIVATE -mwindows -static)
    target_link_libraries(${PROJECT_NAME} sfml-main)
    target_sources(${PROJECT_NAME} PRIVATE Resources/JKPS.rc)
endif()