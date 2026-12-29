/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "addpagetool.hpp"
#include "context/applicationcontext.hpp"
#include "context/uicontext.hpp"
#include "keybindings/actionmanager.hpp"
#include "mcpserver/common/toolutils.hpp"
#include "page/pagemanager.hpp"
#include <KLocalizedString>
#include <QJsonObject>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolTool>

using namespace Qt::Literals::StringLiterals;
AddPageTool::AddPageTool(ApplicationContext *context)
    : ToolBase(context)
{
}

AddPageTool::~AddPageTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool AddPageTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        createTool(u"add_page"_s,
                   i18n("Add Page"),
                   u"Add an empty page (tab) after the current one and make it current"_s,
                   ToolKind::Modify,
                   QMap<QString, QJsonObject>{{u"name"_s, schemaProperty(u"string"_s, u"Page name; default name if omitted"_s)}});
    ToolUtils::addToolMeta(tool, ToolUtils::Page);
    return tool;
}

void AddPageTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    mApplicationContext->uiContext()->actionManager()->addPage(call->arguments().value(u"name"_s).toString().trimmed());
    const auto pageManager = mApplicationContext->pageManager();
    call->finishWithText(i18n("Page \"%1\" added at position %2", pageManager->currentName(), QString::number(pageManager->currentPage() + 1)));
}
