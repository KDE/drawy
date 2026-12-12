// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QList>
#include <QObject>
#include <QPixmap>
#include <QPointF>
#include <memory>

#include "tools/tool.hpp"
class ApplicationContext;
class Item;
class QDragEnterEvent;
class QDragMoveEvent;
class QInputMethodEvent;
class QKeyEvent;
class QMouseEvent;
class QNativeGestureEvent;
class QTabletEvent;
class QTimer;
class QWheelEvent;

class Controller : public QObject
{
    Q_OBJECT

public:
    explicit Controller(ApplicationContext *context, QObject *parent = nullptr);
    ~Controller() override;

    void mousePressed(QMouseEvent *event);
    void mouseMoved(QMouseEvent *event);
    void mouseReleased(QMouseEvent *event);
    void mouseDoubleClick(QMouseEvent *event);
    void mouseTripleClick(QMouseEvent *event);
    void keyPressed(QKeyEvent *event);
    void keyReleased(QKeyEvent *event);
    void inputMethodInvoked(QInputMethodEvent *event);
    void inputMethodQueryInvoked(Qt::InputMethodQuery query, QVariant *value);
    void tablet(QTabletEvent *event);
    void wheel(QWheelEvent *event);
    void nativeGesture(QNativeGestureEvent *event);
    void leave(QEvent *event);
    void dragEnter(QDragEnterEvent *event);
    void dragMove(QDragMoveEvent *event);
    void dragLeave();
    void drop();
    void applicationStateChanged(Qt::ApplicationState state);

private:
    void renderZoom();
    void zoomAt(const QPoint &pos, int delta);
    ApplicationContext *const m_context;
    qint64 m_lastTime{};
    qint64 m_lastClickTime{};
    int m_clickCount{}; // for double/triple clicks

    QTimer *const m_zoomTimer;
    QPixmap m_zoomPixmap{};
    QPointF m_zoomPixmapOffsetPos{};
    QPointF m_zoomLastPos{};
    int m_zoomDelta{0};

    QList<std::shared_ptr<Item>> m_droppedItems;

    bool m_mouseMoved{false};
    bool m_movingWithMiddleClick{false};
    bool m_spacePanActive{false};
    Tool::Type m_spacePanPreviousTool{Tool::Type::Selection};

    bool m_usingStylusEraser{false};
    Tool::Type m_stashedTool{Tool::Type::Eraser};

    bool m_zoomInProgress{false};
    qreal m_pinchAccumulator{0.0};
};
