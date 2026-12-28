/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "configureservermcpwidgettest.hpp"
#include "dialog/mcpserver/configureservermcpwidget.hpp"
#include "drawyglobalconfig.h"
#include <KConfigGroup>
#include <KSharedConfig>
#include <QCheckBox>
#include <QLineEdit>
#include <QStandardPaths>
#include <QTest>
#include <QVBoxLayout>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerUtils>
#include <TextAutoGenerateTextMcpProtocolWidgets/McpProtocolServerConfigureWidget>

QTEST_MAIN(ConfigureServerMcpWidgetTest)
using namespace Qt::Literals::StringLiterals;
ConfigureServerMcpWidgetTest::ConfigureServerMcpWidgetTest(QObject *parent)
    : QObject{parent}
{
    QStandardPaths::setTestModeEnabled(true);
}

void ConfigureServerMcpWidgetTest::init()
{
    KSharedConfig::openConfig()->deleteGroup(u"Local Server"_s);
    DrawyGlobalConfig::self()->setDefaults();
    DrawyGlobalConfig::self()->save();
}

void ConfigureServerMcpWidgetTest::shouldHaveDefaultValues()
{
    // GIVEN
    ConfigureServerMcpWidget w;

    // WHEN
    w.load();

    // THEN
    auto mainLayout = w.findChild<QVBoxLayout *>(u"mainLayout"_s);
    QVERIFY(mainLayout);

    auto mEnabled = w.findChild<QCheckBox *>(u"mEnabled"_s);
    QVERIFY(mEnabled);
    QVERIFY(!mEnabled->isChecked());

    auto mConfirmModify = w.findChild<QCheckBox *>(u"mConfirmModify"_s);
    QVERIFY(mConfirmModify);
    QVERIFY(mConfirmModify->isChecked());
    QVERIFY(!mConfirmModify->isEnabled());

    auto configureWidget = w.findChild<TextAutoGenerateTextMcpProtocolWidgets::McpProtocolServerConfigureWidget *>(u"mMcpProtocolServerConfigureWidget"_s);
    QVERIFY(configureWidget);
    QVERIFY(!configureWidget->isEnabled());
    QCOMPARE(configureWidget->settings().serverUrl(), TextAutoGenerateTextMcpProtocolCore::McpProtocolServerUtils::defaultServerUrl());
}

void ConfigureServerMcpWidgetTest::shouldSaveAndLoadSettings()
{
    // GIVEN
    const QUrl url(u"http://127.0.0.1:9876/mcp"_s);
    ConfigureServerMcpWidget w;
    w.load();

    // WHEN
    w.findChild<QCheckBox *>(u"mEnabled"_s)->setChecked(true);
    w.findChild<QCheckBox *>(u"mConfirmModify"_s)->setChecked(false);
    w.findChild<QLineEdit *>(u"mServerUrlLineEdit"_s)->setText(url.toString());
    w.save();

    // THEN
    QVERIFY(DrawyGlobalConfig::self()->enableMcpServer());
    QVERIFY(!DrawyGlobalConfig::self()->askModify());

    ConfigureServerMcpWidget other;
    other.load();
    QVERIFY(other.findChild<QCheckBox *>(u"mEnabled"_s)->isChecked());
    QVERIFY(!other.findChild<QCheckBox *>(u"mConfirmModify"_s)->isChecked());
    auto configureWidget = other.findChild<TextAutoGenerateTextMcpProtocolWidgets::McpProtocolServerConfigureWidget *>(u"mMcpProtocolServerConfigureWidget"_s);
    QVERIFY(configureWidget->isEnabled());
    QCOMPARE(configureWidget->settings().serverUrl(), url);
}

void ConfigureServerMcpWidgetTest::shouldRestoreToDefaults()
{
    // GIVEN
    ConfigureServerMcpWidget w;
    w.load();
    w.findChild<QCheckBox *>(u"mEnabled"_s)->setChecked(true);
    w.findChild<QCheckBox *>(u"mConfirmModify"_s)->setChecked(false);
    w.findChild<QLineEdit *>(u"mServerUrlLineEdit"_s)->setText(u"http://127.0.0.1:9876/mcp"_s);

    // WHEN
    w.restoreToDefaults();

    // THEN
    QVERIFY(!w.findChild<QCheckBox *>(u"mEnabled"_s)->isChecked());
    QVERIFY(w.findChild<QCheckBox *>(u"mConfirmModify"_s)->isChecked());
    auto configureWidget = w.findChild<TextAutoGenerateTextMcpProtocolWidgets::McpProtocolServerConfigureWidget *>(u"mMcpProtocolServerConfigureWidget"_s);
    QCOMPARE(configureWidget->settings().serverUrl(), TextAutoGenerateTextMcpProtocolCore::McpProtocolServerUtils::defaultServerUrl());
}

#include "moc_configureservermcpwidgettest.cpp"
