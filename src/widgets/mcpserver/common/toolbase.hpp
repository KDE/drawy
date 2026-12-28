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

    ApplicationContext *const mApplicationContext;
};
