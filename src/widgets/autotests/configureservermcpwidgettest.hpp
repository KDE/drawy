/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include <QObject>

class ConfigureServerMcpWidgetTest : public QObject
{
    Q_OBJECT
public:
    explicit ConfigureServerMcpWidgetTest(QObject *parent = nullptr);
    ~ConfigureServerMcpWidgetTest() override = default;

private Q_SLOTS:
    void init();
    void shouldHaveDefaultValues();
    void shouldSaveAndLoadSettings();
    void shouldRestoreToDefaults();
};
