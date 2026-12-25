// SPDX-FileCopyrightText: 2026 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "topwidgets.hpp"
#include "components/frame.hpp"
#include "components/toolbar.hpp"
#include "context/applicationcontext.hpp"
#include "context/uicontext.hpp"
#include "drawyglobalconfig.h"
#include "keybindings/actionmanager.hpp"
#include <QHBoxLayout>
#include <QStyle>
#include <QToolButton>

TopWidgets::TopWidgets(ApplicationContext *context, QWidget *parent)
    : QWidget{parent}
    , m_layout{new QHBoxLayout(this)}
    , m_context(context)
{
    setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
    m_layout->setContentsMargins(0, 0, 0, 0);
    connect(DrawyGlobalConfig::self(), &DrawyGlobalConfig::leftHandedModeChanged, this, &TopWidgets::updateOrder);
}

void TopWidgets::initialize()
{
    auto actionManager{m_context->uiContext()->actionManager()};

    const int iconWidth{style()->pixelMetric(QStyle::PM_ToolBarIconSize)};
    const QSize iconSize{iconWidth, iconWidth};

    // undo/redo controls
    auto undoRedoFrame{new Frame{this}};
    auto undoRedoFrameLayout{new QHBoxLayout{undoRedoFrame}};

    auto undoButton{new QToolButton{undoRedoFrame}};
    undoButton->setAutoRaise(true);
    undoButton->setIconSize(iconSize);
    undoButton->setDefaultAction(actionManager->action(KStandardActions::Undo));

    auto redoButton{new QToolButton{undoRedoFrame}};
    redoButton->setAutoRaise(true);
    redoButton->setIconSize(iconSize);
    redoButton->setDefaultAction(actionManager->action(KStandardActions::Redo));

    undoRedoFrameLayout->addWidget(undoButton);
    undoRedoFrameLayout->addWidget(redoButton);
    m_undoRedoFrame = undoRedoFrame;
    m_isInitialized = true;
    updateOrder();
}

void TopWidgets::updateOrder()
{
    if (!m_isInitialized) {
        return;
    }

    auto toolBar{m_context->uiContext()->toolBar()};
    m_layout->removeWidget(toolBar);
    m_layout->removeWidget(m_undoRedoFrame);

    if (DrawyGlobalConfig::leftHandedMode()) {
        m_layout->addWidget(m_undoRedoFrame);
        m_layout->addWidget(toolBar);
    } else {
        m_layout->addWidget(toolBar);
        m_layout->addWidget(m_undoRedoFrame);
    }
}

bool TopWidgets::isInitialized() const
{
    return m_isInitialized;
}

#include "moc_topwidgets.cpp"
