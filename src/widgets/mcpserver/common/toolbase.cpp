/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "toolbase.hpp"
#include "drawyglobalconfig.h"

ToolBase::ToolBase(ApplicationContext *context)
    : mApplicationContext(context)
{
}

ToolBase::~ToolBase() = default;

bool ToolBase::askModify() const
{
    return DrawyGlobalConfig::self()->askModify();
}
