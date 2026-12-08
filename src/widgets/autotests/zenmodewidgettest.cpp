// SPDX-FileCopyrightText: 2026 Pixel Storm <ujjwal.opensource@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "zenmodewidgettest.hpp"
#include "dialog/general/configuregeneralwidget.hpp"
#include "dialog/general/zenmodewidget.hpp"
#include <QCheckBox>
#include <QStandardPaths>
#include <QTest>

QTEST_MAIN(ZenModeWidgetTest)

ZenModeWidgetTest::ZenModeWidgetTest(QObject *parent)
    : QObject{parent}
{
    QStandardPaths::setTestModeEnabled(true);
}

void ZenModeWidgetTest::shouldKeepOneOptionChecked()
{
    ConfigureGeneralWidget w;
    w.load();

    const auto zenModeWidget{w.findChild<ZenModeWidget *>()};
    QVERIFY(zenModeWidget);

    const auto checkBoxes{zenModeWidget->findChildren<QCheckBox *>()};
    QCOMPARE(checkBoxes.size(), 4);

    for (const auto checkBox : checkBoxes) {
        QVERIFY(checkBox->isChecked());
    }

    for (qsizetype i{0}; i < checkBoxes.size() - 1; ++i) {
        checkBoxes.at(i)->click();
        QVERIFY(!checkBoxes.at(i)->isChecked());
    }

    checkBoxes.last()->click();
    QVERIFY(checkBoxes.last()->isChecked());
}

#include "moc_zenmodewidgettest.cpp"
