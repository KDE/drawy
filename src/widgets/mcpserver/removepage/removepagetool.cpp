/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "removepagetool.hpp"
#include "context/applicationcontext.hpp"
#include "context/uicontext.hpp"
#include "keybindings/actionmanager.hpp"
#include "mcpserver/common/toolutils.hpp"
#include "page/page.hpp"
#include "page/pagemanager.hpp"
#include <KLocalizedString>
#include <QJsonObject>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolTool>

using namespace Qt::Literals::StringLiterals;
RemovePageTool::RemovePageTool(ApplicationContext *context)
    : ToolBase(context)
{
}

RemovePageTool::~RemovePageTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool RemovePageTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        createTool(u"remove_page"_s,
                   i18n("Remove Page"),
                   u"Remove a page (tab) and its content. This can not be undone. The last page can not be removed"_s,
                   ToolKind::Destructive,
                   QMap<QString, QJsonObject>{{u"page"_s, schemaProperty(u"integer"_s, u"Position of the page, starting at 1 (see get_page_count)"_s)}},
                   {u"page"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::Page);
    return tool;
}

void RemovePageTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const int index = pageIndexFromArguments(call);
    if (index == -1) {
        return;
    }
    const QList<Page *> pages = mApplicationContext->pageManager()->pages();
    if (pages.count() == 1) {
        call->finishWithText(i18n("The last page can not be removed"), true);
        return;
    }
    const QString name = pages.at(index)->name();
    mApplicationContext->uiContext()->actionManager()->removePage(index);
    call->finishWithText(i18n("Page \"%1\" removed", name));
}
