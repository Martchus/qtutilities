cmake_minimum_required(VERSION 3.17.0 FATAL_ERROR)

# meta data
set(META_PROJECT_NAME qtquickutilities)
set(META_PROJECT_VARNAME QT_QUICK_UTILITIES)
set(META_APP_NAME "Qt Quick Utilities")
set(META_APP_DESCRIPTION "Common Qt Quick related C++ classes and routines used by my applications")
set(META_HEADER_ONLY_LIB OFF)
set(META_GUI_OPTIONAL ON)
set(META_HAS_QUICK_GUI ON)
set(META_USE_QQC2 OFF)

# add project files
set(HEADER_FILES utils.h)
set(SRC_FILES utils.cpp)

# configure whether to compile Qt Widgets based dialogs for Qt Quick
option(QUICK_GUI_WIDGETS_DIALOGS "enables Qt Widgets based dialogs for the Qt Quick GUI" OFF)
if (QUICK_GUI_WIDGETS_DIALOGS)
    list(APPEND ADDITIONAL_HEADER_FILES widgetsintegration/widgetsdialogs.h)
    list(APPEND ADDITIONAL_QT_MODULES Widgets)
endif ()

# use c++utilities headers
use_cpp_utilities(ONLY_HEADERS VISIBILITY PUBLIC)

# include modules to apply configuration
include(BasicConfig)
include(QtGuiConfig)
if (NOT QUICK_GUI)
    # skip this library completely if Qt Quick GUI is disabled´
    return()
endif ()

# add further Qt modules (which are not automatically detected)
set(META_PUBLIC_QT_MODULES Core ${ADDITIONAL_QT_MODULES})

# include further modules to apply configuration
include(QtConfig)
include(WindowsResources)

if (QUICK_GUI)
    find_package("${QT_PACKAGE_PREFIX}Qml" "${META_QT_VERSION}")
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)
    set(CMAKE_AUTOUIC ON)
    if (BUILD_SHARED_LIBS)
        set(META_LIBRARY_TYPE SHARED)
        set(PLUGIN_ARG NO_PLUGIN)
    else ()
        set(META_LIBRARY_TYPE STATIC)
        set(PLUGIN_ARG)
    endif ()
    set(QML_SOURCES)
    if (QUICK_GUI_WIDGETS_DIALOGS)
        set(QML_SOURCES widgetsintegration/widgetsdialogs.h widgetsintegration/widgetsdialogs.cpp)
    endif ()
    qt_policy(SET QTP0001 NEW)
    qt_policy(SET QTP0004 NEW)
    qt_add_qml_module(
        ${META_TARGET_NAME}
        URI
        "QtUtilities"
        VERSION
        1.0
        ${META_LIBRARY_TYPE}
        OUTPUT_DIRECTORY
        "${CMAKE_CURRENT_BINARY_DIR}/QtUtilities"
        SOURCES
        ${QML_SOURCES}
        RESOURCE_PREFIX
        "/qt/qml/"
        ${PLUGIN_ARG}
        NO_PLUGIN_OPTIONAL)
    if (NOT BUILD_SHARED_LIBS)
        list(APPEND PUBLIC_LIBRARIES ${META_TARGET_NAME}plugin)
        list(APPEND BUNDLED_TARGETS ${META_TARGET_NAME}plugin ${META_TARGET_NAME}plugin_init)
    endif ()
    get_target_property(REQUIRED_TARGETS "${META_TARGET_NAME}" INTERFACE_LINK_LIBRARIES)
    foreach (REQUIRED_TARGET ${REQUIRED_TARGETS})
        if ("${REQUIRED_TARGET}" MATCHES ".*(${META_TARGET_NAME}_resources_[0-9]+).*")
            list(APPEND BUNDLED_TARGETS "${CMAKE_MATCH_1}")
        endif ()
    endforeach ()
    set_property(
        SOURCE "${CMAKE_CURRENT_BINARY_DIR}/${META_TARGET_NAME}_qmltyperegistrations.cpp"
        APPEND
        PROPERTY INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/widgetsintegration")
endif ()

# add library target (skipping Doxygen and ConfigHeader for now as we currently have no regular source/header files)
include(LibraryTarget)
