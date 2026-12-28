/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include "libdrawywidgets_private_export.h"
#include <QWidget>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolSettings>
#include <optional>
namespace TextAutoGenerateTextMcpProtocolWidgets
{
class McpProtocolServerConfigureWidget;
}
class QCheckBox;
class LIBDRAWYWIDGETS_TESTS_EXPORT ConfigureServerMcpWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ConfigureServerMcpWidget(QWidget *parent = nullptr);
    ~ConfigureServerMcpWidget() override;

    void save();
    void load();
    void restoreToDefaults();

private:
    QCheckBox *const mEnabled;
    QCheckBox *const mConfirmModify;
    TextAutoGenerateTextMcpProtocolWidgets::McpProtocolServerConfigureWidget *const mMcpProtocolServerConfigureWidget;
    std::optional<TextAutoGenerateTextMcpProtocolCore::McpProtocolSettings> mLoadedSettings;
};
