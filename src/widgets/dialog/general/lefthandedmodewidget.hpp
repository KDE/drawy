// SPDX-FileCopyrightText: 2026 Pixel Storm <ujjwal.opensource@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "dialog/configgroupinterface.hpp"
#include "libdrawywidgets_private_export.h"

class QCheckBox;

class LIBDRAWYWIDGETS_TESTS_EXPORT LeftHandedModeWidget : public ConfigGroupInterface
{
    Q_OBJECT
public:
    explicit LeftHandedModeWidget(QWidget *parent = nullptr);

    void save() override;
    void load() override;

private:
    QCheckBox *const m_leftHandedMode;
};
