/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerProtocolManager>
class ApplicationContext;
class McpServerManager : public TextAutoGenerateTextMcpProtocolCore::McpProtocolServerProtocolManager
{
    Q_OBJECT
public:
    explicit McpServerManager(ApplicationContext *context, QObject *parent = nullptr);
    ~McpServerManager() override;

    void reloadConfig();

private:
    void startServer(const TextAutoGenerateTextMcpProtocolCore::McpProtocolSettings &settings);
    ApplicationContext *const mApplicationContext;
};
