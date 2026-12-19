// SPDX-FileCopyrightText: 2026 Pixel Storm <ujjwal.opensource@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "lefthandedmodewidget.hpp"

#include "drawyglobalconfig.h"
#include <KLocalizedString>
#include <QCheckBox>
#include <QVBoxLayout>

LeftHandedModeWidget::LeftHandedModeWidget(QWidget *parent)
    : ConfigGroupInterface{parent, i18n("Layout")}
    , m_leftHandedMode{new QCheckBox{i18n("Left-handed mode"), this}}
{
    m_leftHandedMode->setToolTip(i18n("Move the property bar and the zoom and page controls to the right."));
    m_layout->addWidget(m_leftHandedMode);
}

void LeftHandedModeWidget::save()
{
    DrawyGlobalConfig::self()->setLeftHandedMode(m_leftHandedMode->isChecked());
    DrawyGlobalConfig::self()->save();
}

void LeftHandedModeWidget::load()
{
    m_leftHandedMode->setChecked(DrawyGlobalConfig::self()->leftHandedMode());
}

#include "moc_lefthandedmodewidget.cpp"
