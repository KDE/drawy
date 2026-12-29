/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include "mcpserver/common/toolbase.hpp"

class GetCurrentFileNameTool : public ToolBase
{
public:
    explicit GetCurrentFileNameTool(ApplicationContext *context);
    ~GetCurrentFileNameTool() override;

    [[nodiscard]] TextAutoGenerateTextMcpProtocolCore::McpProtocolTool definition() const override;

private:
    void doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call) override;
};
