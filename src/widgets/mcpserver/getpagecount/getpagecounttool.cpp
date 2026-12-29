/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "getpagecounttool.hpp"
#include "context/applicationcontext.hpp"
#include "mcpserver/common/toolutils.hpp"
#include "page/page.hpp"
#include "page/pagemanager.hpp"
#include <KLocalizedString>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolTool>

using namespace Qt::Literals::StringLiterals;
GetPageCountTool::GetPageCountTool(ApplicationContext *context)
    : ToolBase(context)
{
}

GetPageCountTool::~GetPageCountTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool GetPageCountTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        createTool(u"get_page_count"_s,
                   i18n("Get Page Count"),
                   u"Get the number of pages (tabs) of the current drawing, with the position and the name of each page"_s,
                   ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::Page);
    return tool;
}

void GetPageCountTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const auto pageManager = mApplicationContext->pageManager();
    const QList<Page *> pages = pageManager->pages();
    QStringList entries;
    entries.reserve(pages.count() + 1);
    entries.append(u"count: %1"_s.arg(pages.count()));
    for (int i = 0; i < pages.count(); ++i) {
        QString entry = u"%1: %2"_s.arg(QString::number(i + 1), pages.at(i)->name());
        if (i == pageManager->currentPage()) {
            entry += u" [current]";
        }
        entries.append(entry);
    }
    call->finishWithText(entries.join(u'\n'));
}
