/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "mcpservermanager.hpp"
#include "config-drawy.hpp"
#include "drawy_mcp_server_debug.h"
#include "drawyglobalconfig.h"
#include "mcpserver/addpage/addpagetool.hpp"
#include "mcpserver/getcurrentfilename/getcurrentfilenametool.hpp"
#include "mcpserver/getpagecount/getpagecounttool.hpp"
#include "mcpserver/removepage/removepagetool.hpp"
#include "mcpserver/renamepage/renamepagetool.hpp"
#include <KConfigGroup>
#include <KLocalizedString>
#include <KSharedConfig>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerUtils>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolSettings>

using namespace Qt::Literals::StringLiterals;
McpServerManager::McpServerManager(ApplicationContext *context, QObject *parent)
    : TextAutoGenerateTextMcpProtocolCore::McpProtocolServerProtocolManager{
          TextAutoGenerateTextMcpProtocolCore::McpProtocolPlugin::TransportType::StreamableHttp,
          parent}
    , mApplicationContext(context)
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolImplementation serverInfo;
    serverInfo.setName(u"drawy_mcp_protocol"_s);
    serverInfo.setVersion(QStringLiteral(DRAWY_VERSION));
    setServerInfo(serverInfo);
    setInstructions(i18n("Manage drawings from Drawy"));

    connect(this, &McpServerManager::logMessage, this, [](const QString &message) {
        qCDebug(DRAWY_MCP_SERVER_LOG) << message;
    });

    addTool(std::make_unique<GetCurrentFileNameTool>(mApplicationContext));
    addTool(std::make_unique<GetPageCountTool>(mApplicationContext));
    addTool(std::make_unique<AddPageTool>(mApplicationContext));
    addTool(std::make_unique<RemovePageTool>(mApplicationContext));
    addTool(std::make_unique<RenamePageTool>(mApplicationContext));
}

McpServerManager::~McpServerManager() = default;

void McpServerManager::reloadConfig()
{
    if (isRunning()) {
        stop();
    }
    if (!DrawyGlobalConfig::self()->enableMcpServer()) {
        return;
    }
    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerUtils::loadSettings(KSharedConfig::openConfig(),
                                                                              this,
                                                                              [this](const TextAutoGenerateTextMcpProtocolCore::McpProtocolSettings &settings) {
                                                                                  startServer(settings);
                                                                              });
}

void McpServerManager::startServer(const TextAutoGenerateTextMcpProtocolCore::McpProtocolSettings &settings)
{
    // Token is read asynchronously: configuration can have changed in the meantime
    if (!DrawyGlobalConfig::self()->enableMcpServer()) {
        return;
    }
    if (isRunning()) {
        stop();
    }
    if (!settings.hasValidServerUrl()) {
        qCWarning(DRAWY_MCP_SERVER_LOG) << "MCP server settings are invalid";
        return;
    }
    // Same keys as McpProtocolServerUtils::saveSettings()
    const KConfigGroup group(KSharedConfig::openConfig(), u"Local Server"_s);
    if (settings.authToken().isEmpty() && group.readEntry("HasAuthToken", false)) {
        qCWarning(DRAWY_MCP_SERVER_LOG) << "Authentication token can not be read: MCP server is not started";
        return;
    }
    setSettings(settings);
    start();
}

#include "moc_mcpservermanager.cpp"
