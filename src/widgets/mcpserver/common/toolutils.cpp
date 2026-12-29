/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/
#include "toolutils.hpp"

#include <KLocalizedString>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolCommonUtils>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolTool>
using namespace Qt::Literals::StringLiterals;

QString ToolUtils::groupTitleFromType(TitleType type)
{
    switch (type) {
    case File:
        return i18n("File");
    case Page:
        return i18n("Page");
    }
    Q_UNREACHABLE();
    return {};
}

QString ToolUtils::groupFromType(TitleType type)
{
    switch (type) {
    case File:
        return u"file"_s;
    case Page:
        return u"page"_s;
    }
    Q_UNREACHABLE();
    return {};
}

void ToolUtils::addToolMeta(TextAutoGenerateTextMcpProtocolCore::McpProtocolTool &tool, TitleType type)
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolCommonUtils::addToolMeta(tool, groupFromType(type), groupTitleFromType(type));
}
