// SPDX-FileCopyrightText: 2026 Pixel Storm <ujjwal.opensource@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class ZenModeWidgetTest : public QObject
{
    Q_OBJECT
public:
    explicit ZenModeWidgetTest(QObject *parent = nullptr);
    ~ZenModeWidgetTest() override = default;

private Q_SLOTS:
    void shouldKeepOneOptionChecked();
};
