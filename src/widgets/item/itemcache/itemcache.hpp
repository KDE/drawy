// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <memory>
#include <unordered_map>
class Item;
class QPainter;
class QPointF;
class QRectF;
class CacheGrid;
class ApplicationContext;
class ItemCache
{
public:
    explicit ItemCache(ApplicationContext *context);
    ~ItemCache() = default;

    void drawCached(QPainter &painter, const std::shared_ptr<Item> &item, const QRectF &queryRegion, const QPointF &offset);
    void clearItemCache(const std::shared_ptr<Item> &item);
    void clear();

private:
    std::unordered_map<std::shared_ptr<Item>, std::unique_ptr<CacheGrid>> m_cacheGrids;
    ApplicationContext *const mApplicationContext;
};
