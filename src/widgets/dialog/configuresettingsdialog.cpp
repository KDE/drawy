/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "configuresettingsdialog.hpp"
#include "general/configuregeneralwidget.hpp"
#include "input/configureinputwidget.hpp"
#include "misc/configuremiscwidget.hpp"
#include <KConfigGroup>
#include <KLocalizedString>
#include <KSharedConfig>
#include <KWindowConfig>
#include <QPushButton>
#include <QWindow>
#include <Sonnet/ConfigWidget>
#if HAVE_KUSERFEEDBACK
#include "userfeedback/configureuserfeedbackwidget.hpp"
#endif
#if HAVE_TEXT_AUTOGENERATE_MCP_PROTOCOL
#include "mcpserver/configureservermcpwidget.hpp"
#endif

namespace
{
const char myConfigGroupName[] = "ConfigureSettingsDialog";
}
using namespace Qt::Literals::StringLiterals;
ConfigureSettingsDialog::ConfigureSettingsDialog(QWidget *parent)
    : KPageDialog(parent)
    , mConfigureGeneralWidget(new ConfigureGeneralWidget(this))
    , mConfigureInputWidget(new ConfigureInputWidget(this))
    , mSonnetConfigWidget(new Sonnet::ConfigWidget(this))
#if WITH_DBUS
    , mConfigureMiscWidget(new ConfigureMiscWidget(this))
#endif
#if HAVE_KUSERFEEDBACK
    , mConfigureUserFeedBackWidget(new ConfigureUserFeedbackWidget(this))
#endif
#if HAVE_TEXT_AUTOGENERATE_MCP_PROTOCOL
    , mConfigureServerMcpWidget(new ConfigureServerMcpWidget(this))
#endif
{
    setWindowTitle(i18nc("@title:window", "Configure Drawy"));
    setFaceType(KPageDialog::List);

    const QString generalPageName = i18n("General");
    mConfigureGeneralWidgetPage = new KPageWidgetItem(mConfigureGeneralWidget, generalPageName);
    mConfigureGeneralWidgetPage->setIcon(QIcon::fromTheme(u"settings-configure"_s));
    addPage(mConfigureGeneralWidgetPage);

    const QString inputPageName = i18n("Input");
    mConfigureInputWidgetPage = new KPageWidgetItem(mConfigureInputWidget, inputPageName);
    mConfigureInputWidgetPage->setIcon(QIcon::fromTheme(u"dialog-input-devices-symbolic"_s));
    addPage(mConfigureInputWidgetPage);

    const QString spellCheckPageName = i18n("Spell Checking");
    mSonnetConfigWidgetPage = new KPageWidgetItem(mSonnetConfigWidget, spellCheckPageName);
    mSonnetConfigWidgetPage->setIcon(QIcon::fromTheme(u"tools-check-spelling"_s));
    addPage(mSonnetConfigWidgetPage);

#if WITH_DBUS
    const QString miscPageName = i18n("Misc");
    mConfigureMiscWidgetPage = new KPageWidgetItem(mConfigureMiscWidget, miscPageName);
    mConfigureMiscWidgetPage->setIcon(QIcon::fromTheme(u"preferences-other"_s));
    addPage(mConfigureMiscWidgetPage);
#endif
#if HAVE_KUSERFEEDBACK
    const QString userFeedBackPageName = i18nc("@title Preferences page name", "User Feedback");
    mConfigureUserFeedBackWidgetPage = new KPageWidgetItem(mConfigureUserFeedBackWidget, userFeedBackPageName);
    mConfigureUserFeedBackWidgetPage->setIcon(QIcon::fromTheme(u"preferences-other"_s));
    addPage(mConfigureUserFeedBackWidgetPage);
#endif
#if HAVE_TEXT_AUTOGENERATE_MCP_PROTOCOL
    const QString serverMcpPageName = i18nc("@title Preferences page name", "MCP Server");
    mConfigureServerMcpWidgetPage = new KPageWidgetItem(mConfigureServerMcpWidget, serverMcpPageName);
    mConfigureServerMcpWidgetPage->setIcon(QIcon::fromTheme(u"preferences-system-network-server"_s));
    addPage(mConfigureServerMcpWidgetPage);
#endif
    buttonBox()->setStandardButtons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel | QDialogButtonBox::RestoreDefaults);

    connect(buttonBox(), &QDialogButtonBox::accepted, this, &ConfigureSettingsDialog::slotAccepted);
    connect(buttonBox()->button(QDialogButtonBox::RestoreDefaults), &QPushButton::clicked, this, &ConfigureSettingsDialog::slotRestoreDefaults);
    readConfig();
    load();
}

ConfigureSettingsDialog::~ConfigureSettingsDialog()
{
    writeConfig();
}

void ConfigureSettingsDialog::readConfig()
{
    create(); // ensure a window is created
    windowHandle()->resize(QSize(800, 600));
    const KConfigGroup group(KSharedConfig::openStateConfig(), QLatin1StringView(myConfigGroupName));
    KWindowConfig::restoreWindowSize(windowHandle(), group);
    resize(windowHandle()->size()); // workaround for QTBUG-40584
}

void ConfigureSettingsDialog::writeConfig()
{
    KConfigGroup group(KSharedConfig::openStateConfig(), QLatin1StringView(myConfigGroupName));
    KWindowConfig::saveWindowSize(windowHandle(), group);
}

void ConfigureSettingsDialog::slotAccepted()
{
    mSonnetConfigWidget->save();
    mConfigureGeneralWidget->save();
    mConfigureInputWidget->save();
#if WITH_DBUS
    mConfigureMiscWidget->save();
#endif
#if HAVE_KUSERFEEDBACK
    mConfigureUserFeedBackWidget->save();
#endif
#if HAVE_TEXT_AUTOGENERATE_MCP_PROTOCOL
    mConfigureServerMcpWidget->save();
#endif
}

void ConfigureSettingsDialog::load()
{
    mConfigureGeneralWidget->load();
    mConfigureInputWidget->load();
#if WITH_DBUS
    mConfigureMiscWidget->load();
#endif
#if HAVE_KUSERFEEDBACK
    mConfigureUserFeedBackWidget->load();
#endif
#if HAVE_TEXT_AUTOGENERATE_MCP_PROTOCOL
    mConfigureServerMcpWidget->load();
#endif
}

void ConfigureSettingsDialog::slotRestoreDefaults()
{
    mConfigureGeneralWidget->restoreToDefaults();
    mConfigureInputWidget->restoreToDefaults();
    mSonnetConfigWidget->slotDefault();
#if WITH_DBUS
    mConfigureMiscWidget->restoreToDefaults();
#endif
#if HAVE_KUSERFEEDBACK
    mConfigureUserFeedBackWidget->restoreToDefaults();
#endif
#if HAVE_TEXT_AUTOGENERATE_MCP_PROTOCOL
    mConfigureServerMcpWidget->restoreToDefaults();
#endif
}

#include "moc_configuresettingsdialog.cpp"
