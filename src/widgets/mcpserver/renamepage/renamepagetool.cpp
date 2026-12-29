/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "renamepagetool.hpp"
#include "context/applicationcontext.hpp"
#include "mcpserver/common/toolutils.hpp"
#include "page/pagemanager.hpp"
#include <KLocalizedString>
#include <QJsonObject>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolTool>

using namespace Qt::Literals::StringLiterals;
RenamePageTool::RenamePageTool(ApplicationContext *context)
    : ToolBase(context)
{
}

RenamePageTool::~RenamePageTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool RenamePageTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        createTool(u"rename_page"_s,
                   i18n("Rename Page"),
                   u"Rename a page (tab)"_s,
                   ToolKind::Modify,
                   QMap<QString, QJsonObject>{{u"page"_s, schemaProperty(u"integer"_s, u"Position of the page, starting at 1 (see get_page_count)"_s)},
                                              {u"name"_s, schemaProperty(u"string"_s, u"New page name"_s)}},
                   {u"page"_s, u"name"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::Page);
    return tool;
}

void RenamePageTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const int index = pageIndexFromArguments(call);
    if (index == -1) {
        return;
    }
    const QString name = call->arguments().value(u"name"_s).toString().trimmed();
    if (name.isEmpty()) {
        call->finishWithText(i18n("Missing page name"), true);
        return;
    }
    mApplicationContext->pageManager()->renamePage(index, name);
    call->finishWithText(i18n("Page %1 renamed to \"%2\"", QString::number(index + 1), name));
}
