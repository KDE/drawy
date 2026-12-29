/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include <QObject>
#include <memory>
class ApplicationContext;
class QWidget;

class PageToolsTest : public QObject
{
    Q_OBJECT
public:
    explicit PageToolsTest(QObject *parent = nullptr);
    ~PageToolsTest() override;
private Q_SLOTS:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void shouldAddPage();
    void shouldRenamePage();
    void shouldRemovePage();
    void shouldNotRemoveLastPage();
    void shouldRejectInvalidPage_data();
    void shouldRejectInvalidPage();

private:
    std::unique_ptr<QWidget> mParentWidget;
    ApplicationContext *mContext = nullptr;
};
