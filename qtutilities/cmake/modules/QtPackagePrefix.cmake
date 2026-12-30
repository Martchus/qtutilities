# allow switching the Qt and KDE Frameworks version
if (NOT DEFAULT_QT_PACKAGE_PREFIX)
    set(DEFAULT_QT_PACKAGE_PREFIX Qt5)
endif ()
if (NOT DEFAULT_KF_PACKAGE_PREFIX)
    set(DEFAULT_KF_PACKAGE_PREFIX KF5)
endif ()
set(QT_PACKAGE_PREFIX
    "${DEFAULT_QT_PACKAGE_PREFIX}"
    CACHE STRING "specifies the prefix for Qt packages")
set(KF_PACKAGE_PREFIX
    "${DEFAULT_KF_PACKAGE_PREFIX}"
    CACHE STRING "specifies the prefix for KDE Frameworks packages")
set(QT_MAJOR_VERSION 5)
if (QT_PACKAGE_PREFIX MATCHES ".*Qt([0-9]+).*")
    set(QT_MAJOR_VERSION "${CMAKE_MATCH_1}")
endif ()
set(KF_MAJOR_VERSION 5)
if (KF_PACKAGE_PREFIX MATCHES ".*KF([0-9]+).*")
    set(KF_MAJOR_VERSION "${CMAKE_MATCH_1}")
endif ()
