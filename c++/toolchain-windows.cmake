set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

# Use the system MinGW compilers
set(CMAKE_C_COMPILER x86_64-w64-mingw32-gcc)
set(CMAKE_CXX_COMPILER x86_64-w64-mingw32-g++)
set(CMAKE_RC_COMPILER x86_64-w64-mingw32-windres)

# Set the root of the Windows environment
set(CMAKE_FIND_ROOT_PATH /usr/x86_64-w64-mingw32 /home/aayusx/c++/qt6_win/6.6.3/mingw_64)

# Adjust the search behavior
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

# Qt-specific settings
# Point to the host Qt installation for tools
set(QT_HOST_PATH /home/aayusx/c++/qt6_host_tools/6.6.3/gcc_64)

# Force the tools to be the host ones - CACHE FORCE is key
set(QT_MOC_EXECUTABLE /home/aayusx/c++/qt6_host_tools/6.6.3/gcc_64/bin/moc CACHE FILEPATH "Path to moc" FORCE)
set(QT_UIC_EXECUTABLE /home/aayusx/c++/qt6_host_tools/6.6.3/gcc_64/bin/uic CACHE FILEPATH "Path to uic" FORCE)
set(QT_RCC_EXECUTABLE /home/aayusx/c++/qt6_host_tools/6.6.3/gcc_64/bin/rcc CACHE FILEPATH "Path to rcc" FORCE)

# Some Qt6 versions use these internal variables
set(__qt_tool_moc_path /home/aayusx/c++/qt6_host_tools/6.6.3/gcc_64/bin/moc CACHE FILEPATH "Path to moc" FORCE)
set(__qt_tool_uic_path /home/aayusx/c++/qt6_host_tools/6.6.3/gcc_64/bin/uic CACHE FILEPATH "Path to uic" FORCE)
set(__qt_tool_rcc_path /home/aayusx/c++/qt6_host_tools/6.6.3/gcc_64/bin/rcc CACHE FILEPATH "Path to rcc" FORCE)

# Point to the Windows Qt installation
set(Qt6_DIR /home/aayusx/c++/qt6_win/6.6.3/mingw_64/lib/cmake/Qt6)
