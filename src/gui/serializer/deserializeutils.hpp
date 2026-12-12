/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once
#include "libdrawygui_export.h"
#include <QList>
#include <memory>
class Item;
class QJsonArray;
class QJsonObject;

namespace DeserializeUtils
{
[[nodiscard]] LIBDRAWYGUI_EXPORT QList<std::shared_ptr<Item>> deserializeItems(const QJsonArray &items);
[[nodiscard]] LIBDRAWYGUI_EXPORT std::shared_ptr<Item> deserializeItem(const QJsonObject &itemObj);
}
