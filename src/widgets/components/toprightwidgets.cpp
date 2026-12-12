// SPDX-FileCopyrightText: 2026 Pixel Storm <ujjwal.opensource@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "toprightwidgets.hpp"
#include "frame.hpp"
#include "keybindings/actionmanager.hpp"
#include <QAction>
#include <QHBoxLayout>
#include <QIcon>
#include <QStyle>
#include <QToolButton>

using namespace Qt::StringLiterals;
TopRightWidgets::TopRightWidgets(ActionManager *actionManager, QWidget *parent)
    : QWidget{parent}
    , m_layout{new QHBoxLayout{this}}
{
    m_layout->setContentsMargins(0, 0, 0, 0);

    auto frame{new Frame{this}};
    auto frameLayout{new QHBoxLayout{frame}};

    const int iconWidth{style()->pixelMetric(QStyle::PM_ToolBarIconSize)};
    const QSize iconSize{iconWidth, iconWidth};

    auto zenButton{new QToolButton{frame}};
    zenButton->setAutoRaise(true);
    zenButton->setIconSize(iconSize);
    zenButton->setDefaultAction(actionManager->action(ActionManager::Action::ZenMode));

    m_fullScreenButton = new QToolButton{frame};
    m_fullScreenButton->setAutoRaise(true);
    m_fullScreenButton->setIconSize(iconSize);

    frameLayout->addWidget(zenButton);
    frameLayout->addWidget(m_fullScreenButton);

    m_layout->addWidget(frame);
}

void TopRightWidgets::setFullScreenAction(QAction *action)
{
    const auto updateIcon{[this](bool fullScreen) {
        m_fullScreenButton->setIcon(QIcon::fromTheme(fullScreen ? u"view-restore"_s : u"view-fullscreen"_s));
    }};
    updateIcon(action->isChecked());
    m_fullScreenButton->setToolTip(action->iconText());

    connect(m_fullScreenButton, &QToolButton::clicked, action, &QAction::toggle);
    connect(action, &QAction::toggled, this, updateIcon);
}

#include "moc_toprightwidgets.cpp"
