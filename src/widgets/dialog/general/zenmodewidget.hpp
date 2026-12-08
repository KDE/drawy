// SPDX-FileCopyrightText: 2026 Pixel Storm <ujjwal.opensource@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "dialog/configgroupinterface.hpp"
#include "libdrawywidgets_private_export.h"

class QCheckBox;
class QLabel;

class LIBDRAWYWIDGETS_TESTS_EXPORT ZenModeWidget : public ConfigGroupInterface
{
    Q_OBJECT
public:
    explicit ZenModeWidget(QWidget *parent = nullptr);

    void save() override;
    void load() override;

private:
    void keepOneChecked(QCheckBox *changed, bool checked);

    QCheckBox *const m_hideToolbar;
    QCheckBox *const m_hideMenuAndFile;
    QCheckBox *const m_hideZoomAndPage;
    QCheckBox *const m_hidePropertyBar;
    QLabel *const m_message;
};
