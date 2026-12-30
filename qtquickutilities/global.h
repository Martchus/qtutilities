// Created via CMake from template global.h.in
// WARNING! Any changes to this file will be overwritten by the next CMake run!

#ifndef QT_QUICK_UTILITIES_GLOBAL
#define QT_QUICK_UTILITIES_GLOBAL

#include "qtquickutilities-definitions.h"
#include <c++utilities/application/global.h>

#ifdef QT_QUICK_UTILITIES_STATIC
#define QT_QUICK_UTILITIES_EXPORT
#define QT_QUICK_UTILITIES_IMPORT
#elif defined(QT_QUICK_UTILITIES_BUILDING)
#define QT_QUICK_UTILITIES_EXPORT CPP_UTILITIES_GENERIC_LIB_EXPORT
#define QT_QUICK_UTILITIES_IMPORT CPP_UTILITIES_GENERIC_LIB_IMPORT
#else
#define QT_QUICK_UTILITIES_EXPORT CPP_UTILITIES_GENERIC_LIB_IMPORT
#define QT_QUICK_UTILITIES_IMPORT CPP_UTILITIES_GENERIC_LIB_IMPORT
#endif

/*!
 * \def QT_QUICK_UTILITIES_EXPORT
 * \brief Marks the symbol to be exported by the qtquickutilities library.
 */

/*!
 * \def QT_QUICK_UTILITIES_IMPORT
 * \brief Marks the symbol to be imported from the qtquickutilities library.
 */

#endif // QT_QUICK_UTILITIES_GLOBAL
