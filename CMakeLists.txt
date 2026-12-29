cmake_minimum_required(VERSION 3.17.0 FATAL_ERROR)

# meta data
set(META_PROJECT_NAME qtutilities)
set(META_PROJECT_VARNAME QT_UTILITIES)
set(META_APP_NAME "Qt Utilities")
set(META_APP_AUTHOR "Martchus")
set(META_APP_URL "https://github.com/${META_APP_AUTHOR}/${META_PROJECT_NAME}")
set(META_APP_DESCRIPTION
    "Common Qt related C++ classes and routines used by my applications such as dialogs, widgets and models")
set(META_VERSION_MAJOR 6)
set(META_VERSION_MINOR 25)
set(META_VERSION_PATCH 0)
set(META_APP_VERSION ${META_VERSION_MAJOR}.${META_VERSION_MINOR}.${META_VERSION_PATCH})
set(META_GUI_OPTIONAL ON)
set(META_HAS_QUICK_GUI ON)
set(META_USE_QQC2 ON)

# link explicitly against Qt Gui
list(APPEND ADDITIONAL_QT_MODULES Gui)

project(${META_PROJECT_NAME})

# add project files
set(HEADER_FILES
    misc/xmlparsermacros.h
    misc/undefxmlparsermacros.h
    misc/trylocker.h
    misc/adoptlocker.h
    misc/dialogutils.h
    misc/disablewarningsmoc.h
    misc/desktoputils.h
    misc/conversion.h
    misc/compat.h
    settingsdialog/qtsettings.h
    setup/updater.h
    models/checklistmodel.h
    resources/qtconfigarguments.h
    resources/resources.h
    resources/importplugin.h)
set(SRC_FILES
    misc/dialogutils.cpp
    misc/desktoputils.cpp
    settingsdialog/qtsettings.cpp
    setup/updater.cpp
    models/checklistmodel.cpp
    resources/qtconfigarguments.cpp
    resources/resources.cpp)

set(WIDGETS_HEADER_FILES
    aboutdialog/aboutdialog.h
    enterpassworddialog/enterpassworddialog.h
    settingsdialog/optioncategory.h
    settingsdialog/optioncategoryfiltermodel.h
    settingsdialog/optioncategorymodel.h
    settingsdialog/optionpage.h
    settingsdialog/settingsdialog.h
    widgets/buttonoverlay.h
    widgets/clearcombobox.h
    widgets/clearlineedit.h
    widgets/clearplaintextedit.h
    widgets/clearspinbox.h
    widgets/iconbutton.h
    widgets/pathselection.h
    paletteeditor/paletteeditor.h
    paletteeditor/colorbutton.h
    misc/recentmenumanager.h)
set(WIDGETS_SRC_FILES
    aboutdialog/aboutdialog.cpp
    enterpassworddialog/enterpassworddialog.cpp
    settingsdialog/optioncategory.cpp
    settingsdialog/optioncategoryfiltermodel.cpp
    settingsdialog/optioncategorymodel.cpp
    settingsdialog/optionpage.cpp
    settingsdialog/settingsdialog.cpp
    widgets/buttonoverlay.cpp
    widgets/clearcombobox.cpp
    widgets/clearlineedit.cpp
    widgets/clearplaintextedit.cpp
    widgets/clearspinbox.cpp
    widgets/iconbutton.cpp
    widgets/pathselection.cpp
    paletteeditor/paletteeditor.cpp
    paletteeditor/colorbutton.cpp
    misc/recentmenumanager.cpp)
set(WIDGETS_UI_FILES
    aboutdialog/aboutdialog.ui
    enterpassworddialog/enterpassworddialog.ui
    settingsdialog/settingsdialog.ui
    settingsdialog/qtappearanceoptionpage.ui
    settingsdialog/qtlanguageoptionpage.ui
    settingsdialog/qtenvoptionpage.ui
    paletteeditor/paletteeditor.ui)
set(WIDGETS_RES_FILES resources/qtutilsicons.qrc)
set(QT_TESTS)
set(CMAKE_MODULE_FILES
    cmake/modules/QtConfig.cmake
    cmake/modules/QtGuiConfig.cmake
    cmake/modules/QtPackagePrefix.cmake
    cmake/modules/QtLinkage.cmake
    cmake/modules/QtWebViewProviderConfig.cmake
    cmake/modules/QtJsProviderConfig.cmake
    cmake/modules/QtUtilitiesIcons.cmake)
set(CMAKE_TEMPLATE_FILES cmake/templates/qtconfig.h.in cmake/templates/webviewdefs.h.in cmake/templates/webviewincludes.h.in
                         cmake/templates/jsdefs.h.in cmake/templates/jsincludes.h.in)

set(TS_FILES
    translations/${META_PROJECT_NAME}_zh_CN.ts
    translations/${META_PROJECT_NAME}_de_DE.ts
    translations/${META_PROJECT_NAME}_ru_RU.ts
    translations/${META_PROJECT_NAME}_ja_JP.ts
    translations/${META_PROJECT_NAME}_fr_FR.ts
    translations/${META_PROJECT_NAME}_pt_BR.ts
    translations/${META_PROJECT_NAME}_en_US.ts)

set(DOC_FILES README.md)

set(SCRIPT_FILES scripts/required_icons.sh)

# allow including CMake modules from own project directory
set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules" "${CMAKE_MODULE_PATH}")

# determine Qt version based on the package prefix
include(QtPackagePrefix)

# configure whether setup tools are enabled
option(
    SETUP_TOOLS
    "enables setup tools; needs c++utilities built with USE_LIBARCHIVE option; makes likely sense to disable when distributing via a package"
    OFF)

# configure whether to compile utilities for Qt Quick
if (QT_MAJOR_VERSION GREATER_EQUAL 6)
    set(DEFAULT_QUICK_GUI ON)
else ()
    set(DEFAULT_QUICK_GUI OFF)
endif ()
option(QUICK_GUI_WIDGETS_DIALOGS "enables Qt Widgets based dialogs for the Qt Quick GUI" OFF)
if (QUICK_GUI_WIDGETS_DIALOGS)
    list(APPEND ADDITIONAL_HEADER_FILES quick/widgetsdialogs.h)
else ()

endif ()
option(QUICK_GUI "enables/disables building the Qt Quick GUI: yes or no (default)" ${DEFAULT_QUICK_GUI})

# find c++utilities
set(CPP_UTILITIES_REQUIRED_VERSION 5.39.0)
set(CONFIGURATION_PACKAGE_SUFFIX
    ""
    CACHE STRING "sets the suffix for find_package() calls to packages configured via c++utilities")
set(PACKAGE_NAMESPACE
    ""
    CACHE STRING "sets the namespace (prefix) for find_package() calls to packages configured via c++utilities")
if (PACKAGE_NAMESPACE)
    set(PACKAGE_NAMESPACE_PREFIX "${PACKAGE_NAMESPACE}-")
endif ()
find_package(${PACKAGE_NAMESPACE_PREFIX}c++utilities${CONFIGURATION_PACKAGE_SUFFIX} ${CPP_UTILITIES_REQUIRED_VERSION}
             REQUIRED)
use_cpp_utilities()

# configure platform specific capslock detection for enterpassworddialog.cpp
if (WIN32)
    set(HAVE_PLATFORM_SPECIFIC_CAPSLOCK_DETECTION ON)
elseif (NOT ANDROID AND NOT APPLE)
    include(3rdParty)
    use_package(TARGET_NAME X11::X11 PACKAGE_NAME X11 OPTIONAL)
    if (TARGET X11::X11)
        set_property(
            SOURCE enterpassworddialog/enterpassworddialog.cpp
            APPEND
            PROPERTY COMPILE_DEFINITIONS X_AVAILABLE)
        set(HAVE_PLATFORM_SPECIFIC_CAPSLOCK_DETECTION ON)
    endif ()
endif ()
option(CAPSLOCK_DETECTION "enables capslock detection" ${HAVE_PLATFORM_SPECIFIC_CAPSLOCK_DETECTION})
if (CAPSLOCK_DETECTION)
    if (NOT HAVE_PLATFORM_SPECIFIC_CAPSLOCK_DETECTION)
        message(FATAL_ERROR "No backend for capslock detection found (WinAPI or X11 must be provided)")
    endif ()
    set_property(
        SOURCE enterpassworddialog/enterpassworddialog.cpp
        APPEND
        PROPERTY COMPILE_DEFINITIONS ${META_PROJECT_VARNAME}_PLATFORM_SPECIFIC_CAPSLOCK_DETECTION)
endif ()

# configure support for D-Bus notifications
if (UNIX
    AND NOT APPLE
    AND NOT ANDROID)
    set(ENABLE_DBUS_NOTIFICATIONS_BY_DEFAULT ON)
else ()
    set(ENABLE_DBUS_NOTIFICATIONS_BY_DEFAULT OFF)
endif ()
option(DBUS_NOTIFICATIONS "enables support for D-Bus notifications" ${ENABLE_DBUS_NOTIFICATIONS_BY_DEFAULT})
set(DBUS_NOTIFICATIONS_FILE_NAME misc/dbusnotification)
if (DBUS_NOTIFICATIONS)
    list(APPEND HEADER_FILES ${DBUS_NOTIFICATIONS_FILE_NAME}.h)
    list(APPEND SRC_FILES ${DBUS_NOTIFICATIONS_FILE_NAME}.cpp)
    list(APPEND DBUS_FILES dbus/org.freedesktop.Notifications.xml)
    list(APPEND META_PUBLIC_COMPILE_DEFINITIONS ${META_PROJECT_VARNAME}_SUPPORT_DBUS_NOTIFICATIONS)
    list(APPEND QT_TESTS dbusnotification)
    message(STATUS "D-Bus notifications enabled")
else ()
    list(APPEND EXCLUDED_FILES ${DBUS_NOTIFICATIONS_FILE_NAME}.h ${DBUS_NOTIFICATIONS_FILE_NAME}.cpp)
    message(STATUS "D-Bus notifications disabled")
endif ()

# configure setup tools; if not enabled functions/classes under setup become no-ops
if (SETUP_TOOLS)
    set_property(
        SOURCE setup/updater.cpp setup/signature.cpp tests/setup.cpp
        APPEND
        PROPERTY COMPILE_DEFINITIONS ${META_PROJECT_VARNAME}_SETUP_TOOLS_ENABLED)
    list(APPEND REQUIRED_ICONS install-symbolic info-symbolic system-software-update-symbolic)
    list(APPEND WIDGETS_UI_FILES setup/updateoptionpage.ui)
    list(APPEND QT_TESTS setup)
    list(APPEND ADDITIONAL_QT_MODULES Network Concurrent)
endif ()

if (Network IN_LIST ADDITIONAL_QT_MODULES)
    set(SSL_BACKEND_INFO_BY_DEFAULT ON)
else ()
    set(SSL_BACKEND_INFO_BY_DEFAULT OFF)
endif ()
option(SSL_BACKEND_INFO "enables showing SSL backend info in environment settings" ${SSL_BACKEND_INFO_BY_DEFAULT})
if (SSL_BACKEND_INFO)
    if (NOT Network IN_LIST ADDITIONAL_QT_MODULES)
        list(APPEND ADDITIONAL_QT_MODULES Network)
    endif ()
    set_property(
        SOURCE settingsdialog/qtsettings.cpp
        APPEND
        PROPERTY COMPILE_DEFINITIONS ${META_PROJECT_VARNAME}_SSL_BACKEND_INFO)
endif ()

# include modules to apply configuration
include(BasicConfig)
include(QtGuiConfig)

# configure required icons
include(QtUtilitiesIcons)
set(REQUIRED_ICONS)
if (WIDGETS_GUI)
    list(APPEND REQUIRED_ICONS ${QT_ICONS_SETTINGS} ${QT_ICONS_RECENTMANAGER} ${QT_ICONS_PASSWORD_DIALOG}
         ${QT_ICONS_WIDGETS})
endif ()
if (SETUP_TOOLS)
    list(APPEND REQUIRED_ICONS ${QT_ICONS_SETUP_TOOLS})
endif ()
list(REMOVE_DUPLICATES REQUIRED_ICONS)

# add tools for bundling icons and translating
option(RUST_BASED_TOOLS "enables building of Rust-based tools; needs CMake 3.22.0, Corrosion 0.6 and Cargo/Rust" OFF)
if (RUST_BASED_TOOLS)
    add_subdirectory(icontool)
    add_subdirectory(translator)
else ()
    message(STATUS "Skipping icontool and translator, as RUST_BASED_TOOLS=${RUST_BASED_TOOLS}")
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
        set(QML_SOURCES quick/widgetsdialogs.h quick/widgetsdialogs.cpp)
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
        PROPERTY INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/quick")
endif ()

include(LibraryTarget)
include(Doxygen)
include(ConfigHeader)

# configure test target
if (WIDGETS_GUI)
    list(APPEND QT_TESTS buttonoverlay dialogs)
endif ()
include(TestUtilities)
list(APPEND QT_TEST_LIBRARIES ${CPP_UTILITIES_LIB} ${META_TARGET_NAME})
use_qt_module(LIBRARIES_VARIABLE "QT_TEST_LIBRARIES" PREFIX "${QT_PACKAGE_PREFIX}" MODULE "Test")
foreach (TEST ${QT_TESTS})
    configure_test_target(TEST_NAME "${TEST}_tests" SRC_FILES "tests/${TEST}.cpp" LIBRARIES "${QT_TEST_LIBRARIES}")
endforeach ()
