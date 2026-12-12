// SPDX-FileCopyrightText: 2026 Pixel Storm <ujjwal.opensource@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "zenmodewidget.hpp"
#include <QVBoxLayout>

#include "drawyglobalconfig.h"
#include <KLocalizedString>
#include <QCheckBox>
#include <QLabel>

ZenModeWidget::ZenModeWidget(QWidget *parent)
    : ConfigGroupInterface{parent, i18n("Hide in Zen mode")}
    , m_hideToolbar{new QCheckBox{i18n("Toolbar"), this}}
    , m_hideMenuAndFile{new QCheckBox{i18n("Menu and file controls"), this}}
    , m_hideZoomAndPage{new QCheckBox{i18n("Zoom and page controls"), this}}
    , m_hidePropertyBar{new QCheckBox{i18n("Property bar"), this}}
    , m_message{new QLabel{i18n("There must be at least one option checked for Zen mode to work."), this}}
{
    auto policy{m_message->sizePolicy()};
    policy.setRetainSizeWhenHidden(true);
    m_message->setSizePolicy(policy);
    m_message->hide();

    m_layout->addWidget(m_hideToolbar);
    m_layout->addWidget(m_hideMenuAndFile);
    m_layout->addWidget(m_hideZoomAndPage);
    m_layout->addWidget(m_hidePropertyBar);
    m_layout->addWidget(m_message);

    for (auto checkBox : {m_hideToolbar, m_hideMenuAndFile, m_hideZoomAndPage, m_hidePropertyBar}) {
        connect(checkBox, &QCheckBox::toggled, this, [this, checkBox](bool checked) {
            keepOneChecked(checkBox, checked);
        });
    }
}

void ZenModeWidget::keepOneChecked(QCheckBox *changed, bool checked)
{
    if (checked) {
        m_message->hide();
        return;
    }
    if (m_hideToolbar->isChecked() || m_hideMenuAndFile->isChecked() || m_hideZoomAndPage->isChecked() || m_hidePropertyBar->isChecked()) {
        return;
    }
    changed->setChecked(true);
    m_message->show();
}

void ZenModeWidget::save()
{
    DrawyGlobalConfig::self()->setHideToolbar(m_hideToolbar->isChecked());
    DrawyGlobalConfig::self()->setHideMenuAndFile(m_hideMenuAndFile->isChecked());
    DrawyGlobalConfig::self()->setHideZoomAndPage(m_hideZoomAndPage->isChecked());
    DrawyGlobalConfig::self()->setHidePropertyBar(m_hidePropertyBar->isChecked());
    DrawyGlobalConfig::self()->save();
}

void ZenModeWidget::load()
{
    m_hideToolbar->setChecked(DrawyGlobalConfig::self()->hideToolbar());
    m_hideMenuAndFile->setChecked(DrawyGlobalConfig::self()->hideMenuAndFile());
    m_hideZoomAndPage->setChecked(DrawyGlobalConfig::self()->hideZoomAndPage());
    m_hidePropertyBar->setChecked(DrawyGlobalConfig::self()->hidePropertyBar());
}

#include "moc_zenmodewidget.cpp"
