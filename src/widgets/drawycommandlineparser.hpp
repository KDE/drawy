/*
 * SPDX-FileCopyrightText: 2025 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include "config-drawy.hpp"
#include "libdrawywidgets_export.h"
#include <QString>
#include <cstdint>
class QCommandLineParser;
class LIBDRAWYWIDGETS_EXPORT DrawyCommandLineParser
{
public:
    enum class OptionParser : uint8_t {
        FullScreen = 0,
        Debug,
#if HAVE_KUSERFEEDBACK
        FeedBack,
#endif
#if !HAVE_TEXT_AUTOGENERATE_MCP_PROTOCOL
        SelfTest,
#endif
    };
    explicit DrawyCommandLineParser(QCommandLineParser *parser);
    ~DrawyCommandLineParser() = default;

    [[nodiscard]] static QString optionParserFromEnum(OptionParser e);

private:
    void initializeCommandLine(QCommandLineParser *parser);
};
