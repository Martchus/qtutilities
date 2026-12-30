#include "./utils.h"

#include <QtCore/qglobal.h>

void qml_register_types_QtUtilities();

///! \cond
inline void initResources()
{
    Q_INIT_RESOURCE(qmake_QtUtilities);
}
///! \endcond

namespace QtUtilities {

/*!
 * \brief Initializes the Qt Quick utilities (registers QML types and resources).
 * \remarks
 * When downstream libraries or applications use the %QtUtilities QML module purely from QML (via `import QtUtilities`),
 * no C++ symbols from this library are directly referenced. Consequently, linkers using `--as-needed` (the default on
 * many Linux distributions such as Arch Linux) discard the shared library from the `DT_NEEDED` section.
 * Calling this function creates an explicit symbol reference so the dynamic linker keeps the dependency, and ensures
 * that QML type registration and module resources are properly initialized (which is also essential when linking statically).
 */
void initQuick()
{
    qml_register_types_QtUtilities();
    initResources();
}

} // namespace QtUtilities
