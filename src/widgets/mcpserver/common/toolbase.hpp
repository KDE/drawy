/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerConfirmationTool>
class ApplicationContext;
class ToolBase : public TextAutoGenerateTextMcpProtocolCore::McpProtocolServerConfirmationTool
{
public:
    explicit ToolBase(ApplicationContext *context);
    ~ToolBase() override;

protected:
    [[nodiscard]] bool askModify() const override;

    // Returns index of the "page" argument, or -1 when it's invalid (call is then answered with an error)
    [[nodiscard]] int pageIndexFromArguments(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call) const;

    ApplicationContext *const mApplicationContext;
};
