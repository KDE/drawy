// SPDX-FileCopyrightText: 2026 Pixel Storm <ujjwal.opensource@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QHBoxLayout>
#include <QWidget>

class ActionManager;
class QAction;
class QToolButton;
class TopRightWidgets : public QWidget
{
    Q_OBJECT
public:
    explicit TopRightWidgets(ActionManager *actionManager, QWidget *parent = nullptr);

    void setFullScreenAction(QAction *action);

private:
    QHBoxLayout *const m_layout;
    QToolButton *m_fullScreenButton{nullptr};
};
