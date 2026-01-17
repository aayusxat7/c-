cmake_minimum_required(VERSION 3.16)
project(FailFirst VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# Enable automatic UI compilation
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Include directories
include_directories(app)

# Source files
set(SOURCES
    app/UI.cpp
    app/ChallengeEngine.cpp
    app/Validator.cpp
    app/HintSystem.cpp
    app/ProgressTracker.cpp
    app/LocalStorageManager.cpp
    main.cpp
)

# Header files
set(HEADERS
    app/UI.h
    app/Theme.h
    app/ChallengeEngine.h
    app/Validator.h
    app/HintSystem.h
    app/ProgressTracker.h
    app/LocalStorageManager.h
)

# Create executable
add_executable(FailFirst ${SOURCES} ${HEADERS})

# Link Qt6 libraries
target_link_libraries(FailFirst Qt6::Core Qt6::Widgets)

# Copy data directory
add_custom_command(TARGET FailFirst POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/data $<TARGET_FILE_DIR:FailFirst>/data
    COMMENT "Copying data directory"
)

# Copy logo file
add_custom_command(TARGET FailFirst POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
            ${CMAKE_SOURCE_DIR}/fail_first.jpg $<TARGET_FILE_DIR:FailFirst>/fail_first.jpg
    COMMENT "Copying logo file"
)

# Compiler-specific optimizations
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(FailFirst PRIVATE -Wall -Wextra -O2)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(FailFirst PRIVATE /W4 /O2)
endif()

# Create user directory in build directory
add_custom_command(TARGET FailFirst POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
    $<TARGET_FILE_DIR:FailFirst>/user
)

# Installation & Packaging
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION .
)

install(DIRECTORY data/ DESTINATION data)
install(DIRECTORY user/ DESTINATION user)
install(FILES fail_first.jpg DESTINATION .)

# Linux Desktop Integration (Optional but professional)
if(UNIX AND NOT APPLE)
    install(FILES fail_first.jpg DESTINATION share/icons/hicolor/256x256/apps RENAME fail-first.jpg)
    install(FILES FailFirst.desktop DESTINATION share/applications)
endif()
