// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "quadtree.hpp"

#include "drawy_debug.h"
#include <algorithm>
#include <utility>

#include <QPainter>
#include <QSet>

QuadTree::QuadTree(QRectF region, int capacity)
    : m_boundingBox{region}
    , m_capacity{capacity}
{
    if (!m_orderedList) {
        m_orderedList = std::make_shared<OrderedList>();
    }
}

QuadTree::QuadTree(QRectF region, int capacity, std::shared_ptr<OrderedList> orderedList)
    : m_boundingBox{region}
    , m_capacity{capacity}
    , m_orderedList(std::move(orderedList))
{
}

QuadTree::~QuadTree()
{
    qCDebug(DRAWY_LOG) << "Object deleted: QuadTree";
}

void QuadTree::subdivide()
{
    const double x{m_boundingBox.x()};
    const double y{m_boundingBox.y()};
    const double halfWidth{m_boundingBox.width() / 2};
    const double halfHeight{m_boundingBox.height() / 2};

    const QRectF topLeftRect{x, y, halfWidth, halfHeight};
    const QRectF topRightRect{x + halfWidth, y, halfWidth, halfHeight};
    const QRectF bottomRightRect{x + halfWidth, y + halfHeight, halfWidth, halfHeight};
    const QRectF bottomLeftRect{x, y + halfHeight, halfWidth, halfHeight};

    m_topLeft = std::make_unique<QuadTree>(topLeftRect, m_capacity, m_orderedList);
    m_topRight = std::make_unique<QuadTree>(topRightRect, m_capacity, m_orderedList);
    m_bottomRight = std::make_unique<QuadTree>(bottomRightRect, m_capacity, m_orderedList);
    m_bottomLeft = std::make_unique<QuadTree>(bottomLeftRect, m_capacity, m_orderedList);
}

void QuadTree::insertItem(const std::shared_ptr<Item> &item, bool updateOrder)
{
    expand(item->boundingBox().topLeft());
    expand(item->boundingBox().topRight());
    expand(item->boundingBox().bottomRight());
    expand(item->boundingBox().bottomLeft());
    insert(item, updateOrder);
}

bool QuadTree::insert(const std::shared_ptr<Item> &item, bool updateOrder)
{
    if (!m_boundingBox.intersects(item->boundingBox())) {
        return false;
    }

    if (m_items.size() < m_capacity) {
        m_items.push_back(item);

        if (updateOrder) {
            m_orderedList->insert(item);
        }

        return true;
    }

    // subdivide if not already subdivided
    if (m_topLeft == nullptr) {
        subdivide();
    }

    bool inserted = false;
    if (m_topLeft->insert(item, updateOrder)) {
        inserted = true;
    }
    if (m_topRight->insert(item, updateOrder)) {
        inserted = true;
    }
    if (m_bottomRight->insert(item, updateOrder)) {
        inserted = true;
    }
    if (m_bottomLeft->insert(item, updateOrder)) {
        inserted = true;
    }

    return inserted;
}

void QuadTree::deleteItem(const std::shared_ptr<Item> &item, bool updateOrder)
{
    if (!m_boundingBox.intersects(item->boundingBox())) {
        return;
    }

    auto it = std::find(m_items.begin(), m_items.end(), item);
    if (it != m_items.end()) {
        m_items.erase(it);

        if (updateOrder) {
            m_orderedList->remove(item);
        }

        return;
    }

    // If the node is subdivided, attempt to delete the item from children
    if (m_topLeft) {
        m_topLeft->deleteItem(item, updateOrder);
        m_topRight->deleteItem(item, updateOrder);
        m_bottomLeft->deleteItem(item, updateOrder);
        m_bottomRight->deleteItem(item, updateOrder);
    }
}

void QuadTree::clear()
{
    m_items.clear();
    m_orderedList->clear();

    if (m_topLeft != nullptr) {
        m_topLeft->clear();
        m_topRight->clear();
        m_bottomRight->clear();
        m_bottomLeft->clear();
    }
}

void QuadTree::reorder(QList<ItemPtr> &items) const
{
    std::sort(items.begin(), items.end(), [&](const auto &firstItem, const auto &secondItem) {
        return m_orderedList->zIndex(firstItem) < m_orderedList->zIndex(secondItem);
    });
}

void QuadTree::deleteItems(const QRectF &boundingBox)
{
    if (!m_boundingBox.intersects(boundingBox)) {
        return;
    }

    for (int i = 0; i < m_items.size();) {
        if (boundingBox.intersects(m_items[i]->boundingBox())) {
            m_items.erase(m_items.begin() + i);
            m_orderedList->remove(m_items[i]);
        } else {
            i++;
        }
    }

    if (m_topLeft) {
        m_topLeft->deleteItems(boundingBox);
        m_topRight->deleteItems(boundingBox);
        m_bottomRight->deleteItems(boundingBox);
        m_bottomLeft->deleteItems(boundingBox);
    }
}

QList<std::shared_ptr<Item>> QuadTree::getAllItems(bool excludeLocked) const
{
    auto uniqueItems{getAllUniqueItems(excludeLocked)};

    auto uniqueItemList{QList<std::shared_ptr<Item>>{uniqueItems.begin(), uniqueItems.end()}};
    reorder(uniqueItemList);

    return uniqueItemList;
}

QSet<std::shared_ptr<Item>> QuadTree::getAllUniqueItems(bool excludeLocked) const
{
    QSet<std::shared_ptr<Item>> curItems;
    for (const auto &item : m_items) {
        if (!excludeLocked || !item->locked()) {
            curItems.insert(item);
        }
    }
    if (m_topLeft != nullptr) {
        curItems += m_topLeft->getAllUniqueItems();
        curItems += m_topRight->getAllUniqueItems();
        curItems += m_bottomRight->getAllUniqueItems();
        curItems += m_bottomLeft->getAllUniqueItems();
    }
    return curItems;
}

const QRectF &QuadTree::boundingBox() const
{
    return m_boundingBox;
}

int QuadTree::size() const
{
    int totalNodes{static_cast<int>(m_items.size())};

    if (m_topLeft) {
        totalNodes += m_topLeft->size();
        totalNodes += m_topRight->size();
        totalNodes += m_bottomRight->size();
        totalNodes += m_bottomLeft->size();
    }
    return totalNodes;
}

void QuadTree::draw(QPainter &painter, const QPointF &offset) const
{
    painter.save();

    const QPen pen{Qt::green};
    painter.setPen(pen);
    painter.drawRect(m_boundingBox.translated(-offset));
    painter.restore();

    if (m_topLeft) {
        m_topLeft->draw(painter, offset);
        m_topRight->draw(painter, offset);
        m_bottomRight->draw(painter, offset);
        m_bottomLeft->draw(painter, offset);
    }
}

void QuadTree::expand(const QPointF &point)
{
    // This function grows the quadtree in size recursively if the
    // point lies outside of it, making it almost infinite!
    if (m_boundingBox.contains(point)) {
        return;
    }

    const double treeW{m_boundingBox.width()};
    const double treeH{m_boundingBox.height()};
    const double x{point.x()};
    const double y{point.y()};
    const QPointF topLeftPoint{m_boundingBox.topLeft()};
    const QPointF bottomRightPoint{m_boundingBox.bottomRight()};

    std::unique_ptr<QuadTree> topLeft{std::make_unique<QuadTree>(m_boundingBox, m_capacity, m_orderedList)};
    std::unique_ptr<QuadTree> topRight{std::make_unique<QuadTree>(m_boundingBox, m_capacity, m_orderedList)};
    std::unique_ptr<QuadTree> bottomRight{std::make_unique<QuadTree>(m_boundingBox, m_capacity, m_orderedList)};
    std::unique_ptr<QuadTree> bottomLeft{std::make_unique<QuadTree>(m_boundingBox, m_capacity, m_orderedList)};
    std::unique_ptr<QuadTree> cur;

    if (x < topLeftPoint.x() || y < topLeftPoint.y()) {
        m_boundingBox.adjust(-treeW, -treeH, 0, 0);

        topLeft->m_boundingBox.translate(-treeW, -treeH);
        topRight->m_boundingBox.translate(0, -treeH);
        bottomLeft->m_boundingBox.translate(-treeW, 0);

        cur = std::move(bottomRight);
    } else if (x > bottomRightPoint.x() || y > bottomRightPoint.y()) {
        m_boundingBox.adjust(0, 0, treeW, treeH);

        topRight->m_boundingBox.translate(treeW, 0);
        bottomRight->m_boundingBox.translate(treeW, treeH);
        bottomLeft->m_boundingBox.translate(0, treeH);

        cur = std::move(topLeft);
    }

    if (m_topLeft) {
        cur->m_topLeft = std::move(m_topLeft);
        cur->m_topRight = std::move(m_topRight);
        cur->m_bottomRight = std::move(m_bottomRight);
        cur->m_bottomLeft = std::move(m_bottomLeft);
    }
    cur->m_items = std::move(m_items);

    if (topLeft == nullptr) {
        topLeft = std::move(cur);
    } else if (bottomRight == nullptr) {
        bottomRight = std::move(cur);
    }

    m_topLeft = std::move(topLeft);
    m_topRight = std::move(topRight);
    m_bottomRight = std::move(bottomRight);
    m_bottomLeft = std::move(bottomLeft);

    // expand recursively
    expand(point);
}

void QuadTree::changeZorder(ItemUtils::ZorderMove move, const ItemPtr &item)
{
    switch (move) {
    case ItemUtils::ZorderMove::BringForward:
        m_orderedList->bringForward(item);
        break;
    case ItemUtils::ZorderMove::SendBackward:
        m_orderedList->sendBackward(item);
        break;
    case ItemUtils::ZorderMove::SendToBack:
        m_orderedList->sendToBack(item);
        break;
    case ItemUtils::ZorderMove::BringToFront:
        m_orderedList->bringToFront(item);
        break;
    }
}

int QuadTree::zIndex(const ItemPtr &item) const
{
    return m_orderedList->zIndex(item);
}

QuadTree::ZorderPosition QuadTree::zorderPosition(const ItemPtr &item) const
{
    const auto orderedPosition = m_orderedList->position(item);
    return {orderedPosition.previousItem, orderedPosition.nextItem};
}

void QuadTree::restoreZorderPosition(const ItemPtr &item, const ZorderPosition &position)
{
    m_orderedList->restorePosition(item, {position.previousItem, position.nextItem});
}

bool QuadTree::canMoveBackwards(const ItemPtr &item) const
{
    return m_orderedList->canMoveBackwards(item);
}

bool QuadTree::canMoveForwards(const ItemPtr &item) const
{
    return m_orderedList->canMoveForwards(item);
}
