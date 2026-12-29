/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "toolbase.hpp"
#include "context/applicationcontext.hpp"
#include "drawyglobalconfig.h"
#include "page/pagemanager.hpp"
#include <KLocalizedString>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolArguments>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

ToolBase::ToolBase(ApplicationContext *context)
    : mApplicationContext(context)
{
}

ToolBase::~ToolBase() = default;

bool ToolBase::askModify() const
{
    return DrawyGlobalConfig::self()->askModify();
}

int ToolBase::pageIndexFromArguments(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call) const
{
    const auto position = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolArguments::integer(call->arguments().value(u"page"_s));
    const auto count = mApplicationContext->pageManager()->pages().count();
    if (!position || *position < 1 || *position > count) {
        call->finishWithText(i18n("Invalid page: a position between 1 and %1 is expected", QString::number(count)), true);
        return -1;
    }
    return static_cast<int>(*position - 1);
}
