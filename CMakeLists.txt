cmake_minimum_required(VERSION 3.16)
project(CodeBreaker)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set SFML root directory
set(SFML_ROOT "C:/SFML-3.0.2-windows-gcc-14.2.0-mingw-64-bit/SFML-3.0.2")

# Find SFML - adjust path to your SFML installation
set(SFML_DIR "${SFML_ROOT}/lib/cmake/SFML")
find_package(SFML 3.0 COMPONENTS graphics window system REQUIRED)

# Source files
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Executable
add_executable(CodeBreaker ${SOURCES})

# Link SFML
target_link_libraries(CodeBreaker PRIVATE sfml-graphics sfml-window sfml-system)


# Copy DLLs to output directory (Windows)
if(WIN32)
    add_custom_command(TARGET CodeBreaker POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${SFML_ROOT}/bin"
        $<TARGET_FILE_DIR:CodeBreaker>)
    
    # Create data directory
    add_custom_command(TARGET CodeBreaker POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
        $<TARGET_FILE_DIR:CodeBreaker>/data)
endif()

# Set output directory
set_target_properties(CodeBreaker PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
