#include <QtCore/qglobal.h>

static_assert(
    QT_VERSION == QT_VERSION_CHECK(IFW_REQUIRED_QT_VERSION_MAJOR, IFW_REQUIRED_QT_VERSION_MINOR, IFW_REQUIRED_QT_VERSION_PATCH),
    "The Qt headers do not have the Qt version that this build requires.");
