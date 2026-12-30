cmake_minimum_required(VERSION 3.17.0 FATAL_ERROR)

# meta data
set(META_PROJECT_NAME qtutilities)
set(META_APP_AUTHOR "Martchus")
set(META_APP_URL "https://github.com/${META_APP_AUTHOR}/${META_PROJECT_NAME}")
set(META_VERSION_MAJOR 6)
set(META_VERSION_MINOR 25)
set(META_VERSION_PATCH 0)
set(META_APP_VERSION ${META_VERSION_MAJOR}.${META_VERSION_MINOR}.${META_VERSION_PATCH})
set(META_GUI_OPTIONAL ON)

project(${META_PROJECT_NAME})

# configure package suffix and namespace
set(CONFIGURATION_PACKAGE_SUFFIX
    ""
    CACHE STRING "sets the suffix for find_package() calls to packages configured via c++utilities")
set(PACKAGE_NAMESPACE
    ""
    CACHE STRING "sets the namespace (prefix) for find_package() calls to packages configured via c++utilities")
if (PACKAGE_NAMESPACE)
    set(PACKAGE_NAMESPACE_PREFIX "${PACKAGE_NAMESPACE}-")
endif ()

# find c++utilities
set(CPP_UTILITIES_REQUIRED_VERSION 5.39.0)
find_package(${PACKAGE_NAMESPACE_PREFIX}c++utilities${CONFIGURATION_PACKAGE_SUFFIX} ${CPP_UTILITIES_REQUIRED_VERSION}
             REQUIRED)

# allow including CMake modules from c++utilities and own project directory
set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/qtutilities/cmake/modules" "${CPP_UTILITIES_MODULE_DIRS}" "${CMAKE_MODULE_PATH}")

include(ExportVariables)
include(QtPackagePrefix)

# configure whether setup tools are enabled
option(
    SETUP_TOOLS
    "enables setup tools; needs c++utilities built with USE_LIBARCHIVE option; makes likely sense to disable when distributing via a package"
    OFF)

# add main qtutilities library and tools (core utilities and tools plus optionally Qt Widgets based utilities)
add_subdirectory(qtutilities)
export_project_variables(qtutilities QT_UTILITIES)

# add qtquickutilities when compiling against Qt 6 (provides QtUtilities QML module with Qt Quick components)
if (QT_MAJOR_VERSION GREATER_EQUAL 6)
    add_subdirectory(qtquickutilities)
    export_project_variables(qtquickutilities QT_QUICK_UTILITIES)
endif ()
