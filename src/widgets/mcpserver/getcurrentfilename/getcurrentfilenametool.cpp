/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "getcurrentfilenametool.hpp"
#include "context/applicationcontext.hpp"
#include "mcpserver/common/toolutils.hpp"
#include <KLocalizedString>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolTool>

using namespace Qt::Literals::StringLiterals;
GetCurrentFileNameTool::GetCurrentFileNameTool(ApplicationContext *context)
    : ToolBase(context)
{
}

GetCurrentFileNameTool::~GetCurrentFileNameTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool GetCurrentFileNameTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        createTool(u"get_current_filename"_s, i18n("Get Current File Name"), u"Get the name of the file currently opened in Drawy"_s, ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::File);
    return tool;
}

void GetCurrentFileNameTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    if (mApplicationContext->fileNeedsName()) {
        call->finishWithText(i18n("The current drawing has not been saved to a file yet"));
        return;
    }
    call->finishWithText(mApplicationContext->currentFileName());
}
