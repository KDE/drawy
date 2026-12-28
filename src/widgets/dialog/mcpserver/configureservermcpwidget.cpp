/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "configureservermcpwidget.hpp"
#include "drawyglobalconfig.h"
#include <KLocalizedString>
#include <KSharedConfig>
#include <QCheckBox>
#include <QVBoxLayout>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerUtils>
#include <TextAutoGenerateTextMcpProtocolWidgets/McpProtocolServerConfigureWidget>

using namespace Qt::Literals::StringLiterals;
ConfigureServerMcpWidget::ConfigureServerMcpWidget(QWidget *parent)
    : QWidget{parent}
    , mEnabled(new QCheckBox(i18nc("@option:check", "Enable"), this))
    , mConfirmModify(new QCheckBox(i18nc("@option:check", "Ask confirmation before running tools which modify data"), this))
    , mMcpProtocolServerConfigureWidget(new TextAutoGenerateTextMcpProtocolWidgets::McpProtocolServerConfigureWidget(this))
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);

    mEnabled->setObjectName(u"mEnabled"_s);
    mainLayout->addWidget(mEnabled);

    mConfirmModify->setObjectName(u"mConfirmModify"_s);
    mConfirmModify->setEnabled(false);
    mainLayout->addWidget(mConfirmModify);

    mMcpProtocolServerConfigureWidget->setObjectName(u"mMcpProtocolServerConfigureWidget"_s);
    mMcpProtocolServerConfigureWidget->setEnabled(false);
    mainLayout->addWidget(mMcpProtocolServerConfigureWidget);
    mainLayout->addStretch(1);

    connect(mEnabled, &QCheckBox::toggled, mConfirmModify, &QCheckBox::setEnabled);
    connect(mEnabled,
            &QCheckBox::toggled,
            mMcpProtocolServerConfigureWidget,
            &TextAutoGenerateTextMcpProtocolWidgets::McpProtocolServerConfigureWidget::setEnabled);
}

ConfigureServerMcpWidget::~ConfigureServerMcpWidget() = default;

void ConfigureServerMcpWidget::save()
{
    // Don't remove the stored token when it's not loaded yet or can't be read
    if (const auto settings = mMcpProtocolServerConfigureWidget->settings(); mLoadedSettings && settings != *mLoadedSettings) {
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerUtils::saveSettings(KSharedConfig::openConfig(), settings);
        mLoadedSettings = settings;
    }
    DrawyGlobalConfig::self()->setEnableMcpServer(mEnabled->isChecked());
    DrawyGlobalConfig::self()->setAskModify(mConfirmModify->isChecked());
    DrawyGlobalConfig::self()->save();
}

void ConfigureServerMcpWidget::load()
{
    mEnabled->setChecked(DrawyGlobalConfig::self()->enableMcpServer());
    mConfirmModify->setChecked(DrawyGlobalConfig::self()->askModify());
    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerUtils::loadSettings(KSharedConfig::openConfig(),
                                                                              this,
                                                                              [this](const TextAutoGenerateTextMcpProtocolCore::McpProtocolSettings &settings) {
                                                                                  mMcpProtocolServerConfigureWidget->setSettings(settings);
                                                                                  mLoadedSettings = mMcpProtocolServerConfigureWidget->settings();
                                                                              });
}

void ConfigureServerMcpWidget::restoreToDefaults()
{
    const bool bUseDefaults = DrawyGlobalConfig::self()->useDefaults(true);
    mEnabled->setChecked(DrawyGlobalConfig::self()->enableMcpServer());
    mConfirmModify->setChecked(DrawyGlobalConfig::self()->askModify());
    DrawyGlobalConfig::self()->useDefaults(bUseDefaults);

    TextAutoGenerateTextMcpProtocolCore::McpProtocolSettings settings;
    settings.setServerUrl(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerUtils::defaultServerUrl());
    mMcpProtocolServerConfigureWidget->setSettings(settings);
}

#include "moc_configureservermcpwidget.cpp"
