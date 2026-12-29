/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "pagetoolstest.hpp"
#include "context/applicationcontext.hpp"
#include "drawyglobalconfig.h"
#include "mcpserver/addpage/addpagetool.hpp"
#include "mcpserver/getpagecount/getpagecounttool.hpp"
#include "mcpserver/removepage/removepagetool.hpp"
#include "mcpserver/renamepage/renamepagetool.hpp"
#include "page/page.hpp"
#include "page/pagemanager.hpp"
#include <QJsonArray>
#include <QJsonObject>
#include <QSignalSpy>
#include <QStandardPaths>
#include <QTest>
#include <QWidget>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

QTEST_MAIN(PageToolsTest)
using namespace Qt::Literals::StringLiterals;
using TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall;

namespace
{
struct Result {
    QString text;
    bool isError = false;
};

Result callTool(ToolBase &tool, const QMap<QString, QJsonValue> &arguments = {})
{
    McpProtocolServerToolCall call(1, u"tool"_s, arguments);
    const QSignalSpy spy(&call, &McpProtocolServerToolCall::resultReady);
    tool.call(&call);
    if (spy.count() != 1) {
        return {u"no answer"_s, true};
    }
    const QJsonObject result = spy.at(0).at(0).toJsonObject();
    return {result["content"_L1].toArray().at(0)["text"_L1].toString(), result["isError"_L1].toBool()};
}
}

PageToolsTest::PageToolsTest(QObject *parent)
    : QObject{parent}
{
    QStandardPaths::setTestModeEnabled(true);
}

PageToolsTest::~PageToolsTest() = default;

void PageToolsTest::initTestCase()
{
    DrawyGlobalConfig::self()->setAskModify(false);
    // IconManager doesn't support several contexts
    mParentWidget = std::make_unique<QWidget>();
    mContext = new ApplicationContext(mParentWidget.get());
}

void PageToolsTest::cleanupTestCase()
{
    mParentWidget.reset();
}

void PageToolsTest::init()
{
    auto page = new Page(mContext);
    page->setName(Page::defaultName(0));
    mContext->pageManager()->setPages({page});
    mContext->setCurrentFileModified(false);
}

void PageToolsTest::shouldAddPage()
{
    // GIVEN
    GetPageCountTool countTool(mContext);
    AddPageTool addTool(mContext);
    QCOMPARE(callTool(countTool).text, u"count: 1\n1: Page 1 [current]"_s);

    // WHEN
    const Result named = callTool(addTool, {{u"name"_s, u"foo"_s}});
    const Result unnamed = callTool(addTool);

    // THEN
    QVERIFY(!named.isError);
    QVERIFY(!unnamed.isError);
    QCOMPARE(callTool(countTool).text, u"count: 3\n1: Page 1\n2: foo\n3: Page 3 [current]"_s);
    QVERIFY(mContext->currentFileModified());
}

void PageToolsTest::shouldRenamePage()
{
    // GIVEN
    RenamePageTool renameTool(mContext);

    // WHEN
    const Result renamed = callTool(renameTool, {{u"page"_s, 1}, {u"name"_s, u"bar"_s}});
    const Result emptyName = callTool(renameTool, {{u"page"_s, 1}, {u"name"_s, u"  "_s}});

    // THEN
    QVERIFY(!renamed.isError);
    QVERIFY(emptyName.isError);
    QCOMPARE(mContext->pageManager()->currentName(), u"bar"_s);
    QVERIFY(mContext->currentFileModified());
}

void PageToolsTest::shouldRemovePage()
{
    // GIVEN
    GetPageCountTool countTool(mContext);
    AddPageTool addTool(mContext);
    RemovePageTool removeTool(mContext);
    callTool(addTool, {{u"name"_s, u"foo"_s}});
    callTool(addTool, {{u"name"_s, u"bar"_s}});

    // WHEN
    const Result result = callTool(removeTool, {{u"page"_s, 2}});

    // THEN
    QVERIFY(!result.isError);
    QCOMPARE(callTool(countTool).text, u"count: 2\n1: Page 1\n2: bar [current]"_s);

    // WHEN removing the current page
    callTool(removeTool, {{u"page"_s, 2}});

    // THEN
    QCOMPARE(callTool(countTool).text, u"count: 1\n1: Page 1 [current]"_s);
}

void PageToolsTest::shouldNotRemoveLastPage()
{
    // GIVEN
    RemovePageTool removeTool(mContext);

    // WHEN
    const Result result = callTool(removeTool, {{u"page"_s, 1}});

    // THEN
    QVERIFY(result.isError);
    QCOMPARE(mContext->pageManager()->pages().count(), 1);
}

void PageToolsTest::shouldRejectInvalidPage_data()
{
    QTest::addColumn<QJsonValue>("page");
    QTest::newRow("missing") << QJsonValue(QJsonValue::Undefined);
    QTest::newRow("zero") << QJsonValue(0);
    QTest::newRow("too big") << QJsonValue(3);
    QTest::newRow("not a number") << QJsonValue(u"foo"_s);
}

void PageToolsTest::shouldRejectInvalidPage()
{
    QFETCH(QJsonValue, page);

    // GIVEN
    AddPageTool addTool(mContext);
    RemovePageTool removeTool(mContext);
    RenamePageTool renameTool(mContext);
    callTool(addTool);

    // WHEN
    const Result removed = callTool(removeTool, {{u"page"_s, page}});
    const Result renamed = callTool(renameTool, {{u"page"_s, page}, {u"name"_s, u"foo"_s}});

    // THEN
    QVERIFY(removed.isError);
    QVERIFY(renamed.isError);
    QCOMPARE(mContext->pageManager()->pages().count(), 2);
    QCOMPARE(mContext->pageManager()->currentName(), u"Page 2"_s);
}

#include "moc_pagetoolstest.cpp"
