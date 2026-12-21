/* Copyright C 2013 Klaralvdalens Datakonsult AB KDAB
 * Copyright (C) 2026 The Qt Company Ltd.
 *
 * SPDX-License-Identifier: LicenseRef-Qt-Commercial OR GPL-3.0-only WITH Qt-GPL-exception-1.0
*/

#include "update.h"

#include "constants.h"

#include <QSet>

using namespace KDUpdater;

namespace {

const QSet<QString> &standardElements()
{
    static const QSet<QString> elements = {
        QInstaller::scName,
        QInstaller::scDisplayName,
        QInstaller::scDescription,
        QInstaller::scVersion,
        QInstaller::scInheritVersion,
        QInstaller::scReleaseDate,
        QInstaller::scDefault,
        QInstaller::scVirtual,
        QInstaller::scDependencies,
        QInstaller::scAutoDependOn,
        QInstaller::scSortingPriority,
        QInstaller::scUpdateText,
        QInstaller::scEssential,
        QInstaller::scForcedInstallation,
        QInstaller::scForcedUpdate,
        QInstaller::scReplaces,
        QInstaller::scDownloadableArchives,
        QInstaller::scRequiresAdminRights,
        QInstaller::scCheckable,
        QInstaller::scExpandedByDefault,
        QInstaller::scNewComponent,
        QInstaller::scUserInterfaces,
        QInstaller::scTranslations,
        QInstaller::scScriptTag,
        QInstaller::scLicenses,
        QInstaller::scOperations,
        QInstaller::scTreeName,
        QInstaller::scCompressedSize,
        QInstaller::scUncompressedSize,
        QInstaller::scSHA1,
        QInstaller::scContentSha1
    };
    return elements;
}

}

/*!
   \inmodule kdupdater
   \class KDUpdater::Update
   \brief Represents a single update.

   The KDUpdater::Update class contains information about an update. It is created by KDUpdater::UpdateFinder
   corresponding to the update.

   The constructor of the KDUpdater::Update class is made protected, because it can be instantiated only by
   KDUpdater::UpdateFinder (which is a friend class). The destructor however is public.
*/

/*!
    \fn KDUpdater::Update::packageSource() const

    Returns the package source.
*/

/*!
   \internal
*/
Update::Update(const QInstaller::PackageSource &packageSource, const UpdateInfo &updateInfo)
    : m_packageSource(packageSource)
    , m_updateInfo(updateInfo)
{
}

/*!
   Returns the data specified by \a name, or an invalid \a defaultValue if the
   data does not exist.
*/
QVariant Update::data(const QString &name, const QVariant &defaultValue) const
{
    return m_updateInfo.data.value(name, defaultValue);
}

QMap<QString, QString> Update::customData() const
{
    QMap<QString, QString> result;
    for (const auto &[key, value] : m_updateInfo.data.asKeyValueRange()) {
        if (value.typeId() == QMetaType::QString && !standardElements().contains(key))
            result.insert(key, value.toString());
    }
    return result;
}
