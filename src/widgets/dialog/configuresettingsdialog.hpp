/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once
#include "config-drawy.hpp"
#include "libdrawywidgets_private_export.h"
#include <KPageDialog>
class ConfigureGeneralWidget;
class ConfigureMiscWidget;
#if HAVE_KUSERFEEDBACK
class ConfigureUserFeedbackWidget;
#endif
class ConfigureInputWidget;
#if HAVE_TEXT_AUTOGENERATE_MCP_PROTOCOL
class ConfigureServerMcpWidget;
#endif
namespace Sonnet
{
class ConfigWidget;
}

class LIBDRAWYWIDGETS_TESTS_EXPORT ConfigureSettingsDialog : public KPageDialog
{
    Q_OBJECT
public:
    explicit ConfigureSettingsDialog(QWidget *parent = nullptr);
    ~ConfigureSettingsDialog() override;

private:
    LIBDRAWYWIDGETS_NO_EXPORT void readConfig();
    LIBDRAWYWIDGETS_NO_EXPORT void writeConfig();
    LIBDRAWYWIDGETS_NO_EXPORT void slotAccepted();
    LIBDRAWYWIDGETS_NO_EXPORT void load();
    LIBDRAWYWIDGETS_NO_EXPORT void slotRestoreDefaults();
    ConfigureGeneralWidget *const mConfigureGeneralWidget;
    ConfigureInputWidget *const mConfigureInputWidget;
    KPageWidgetItem *mConfigureInputWidgetPage = nullptr;
    Sonnet::ConfigWidget *const mSonnetConfigWidget;
    KPageWidgetItem *mSonnetConfigWidgetPage = nullptr;
    KPageWidgetItem *mConfigureGeneralWidgetPage = nullptr;
#if WITH_DBUS
    ConfigureMiscWidget *const mConfigureMiscWidget;
    KPageWidgetItem *mConfigureMiscWidgetPage = nullptr;
#endif
#if HAVE_KUSERFEEDBACK
    KPageWidgetItem *mConfigureUserFeedBackWidgetPage = nullptr;
    ConfigureUserFeedbackWidget *const mConfigureUserFeedBackWidget = nullptr;
#endif
#if HAVE_TEXT_AUTOGENERATE_MCP_PROTOCOL
    ConfigureServerMcpWidget *const mConfigureServerMcpWidget;
    KPageWidgetItem *mConfigureServerMcpWidgetPage = nullptr;
#endif
};
