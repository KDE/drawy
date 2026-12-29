// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "actionmanager.hpp"

#include <KActionCollection>
#include <KConfigGroup>
#include <KLocalizedString>
#include <KMessageBox>
#include <KSharedConfig>
#include <KShortcutsDialog>
#include <QApplication>
#include <QClipboard>
#include <QDir>
#include <QFileDialog>
#include <QJsonDocument>
#include <QMimeData>
#include <QPointer>
#include <QXmlStreamWriter>
#include <memory>
#include <utility>

#include "command/alignitemcommand.hpp"
#include "command/commandhistory.hpp"
#include "command/deselectcommand.hpp"
#include "command/groupcommand.hpp"
#include "command/insertitemcommand.hpp"
#include "command/lockcommand.hpp"
#include "command/removeitemcommand.hpp"
#include "command/selectcommand.hpp"
#include "command/ungroupcommand.hpp"
#include "command/zordercommand.hpp"
#include "common/constants.hpp"
#include "customelements/customelementsmanager.hpp"
#include "dialog/configuresettingsdialog.hpp"
#include "drawyglobalconfig.h"
#include "event/event.hpp"
#include "jobs/loadjob.hpp"
#include "jobs/serializejob.hpp"
#include "page/page.hpp"

#include "canvas/canvas.hpp"
#include "components/bottomleftwidgets.hpp"
#include "components/propertybar.hpp"
#include "components/toolbar.hpp"
#include "components/topleftwidgets.hpp"
#include "components/topwidgets.hpp"
#include "context/applicationcontext.hpp"
#include "context/coordinatetransformer.hpp"
#include "context/renderingcontext.hpp"
#include "context/selectioncontext.hpp"
#include "context/spatialcontext.hpp"
#include "context/uicontext.hpp"
#include "data-structures/cachegrid.hpp"
#include "data-structures/quadtree.hpp"
#include "debug/debugdialog.hpp"
#include "drawy_debug.h"
#include "item/itemcache/itemcache.hpp"
#include "jobs/loadjobutil.hpp"
#include "jobs/saveasjob.hpp"
#include "mime/mimemanager.hpp"
#include "page/pagemanager.hpp"
#include "serializer/pngserializer.hpp"
#include "serializer/serializerutils.hpp"
#include "serializer/svgserializer.hpp"
#include "tools/selectiontool/selectiontool.hpp"

#if HAVE_WHATSNEWSNGSUPPORT
#include <TextAddonsWidgets/WhatsNewNgDialog>
#endif

using namespace Qt::StringLiterals;
ActionManager::ActionManager(KActionCollection *actionCollection, ApplicationContext *context)
    : QObject(context)
    , m_context{context}
    , m_actionCollection(actionCollection)
    , m_recentFiles(KStandardAction::openRecent(this, &ActionManager::openRecentFile, actionCollection))
{
    KStandardActions::preferences(this, &ActionManager::configureSettings, actionCollection);
    KStandardActions::openNew(this, &ActionManager::newFile, actionCollection);
    KStandardActions::save(this, &ActionManager::saveCurrentFile, actionCollection);
    KStandardActions::saveAs(this, &ActionManager::saveAsNewFile, actionCollection);
    KStandardActions::open(this, &ActionManager::openFile, actionCollection);
    KStandardActions::undo(this, &ActionManager::undo, actionCollection)->setEnabled(false); // disabled initially
    KStandardActions::redo(this, &ActionManager::redo, actionCollection)->setEnabled(false); // disabled initially
    KStandardActions::copy(this, &ActionManager::copy, actionCollection);
    KStandardActions::paste(this, &ActionManager::paste, actionCollection);
    KStandardActions::zoomIn(this, &ActionManager::zoomIn, actionCollection)->setIcon(QIcon::fromTheme(u"value-increase"_s));
    KStandardActions::zoomOut(this, &ActionManager::zoomOut, actionCollection)->setIcon(QIcon::fromTheme(u"value-decrease"_s));
    KStandardActions::actualSize(this, &ActionManager::zoomReset, actionCollection)->setIcon(QIcon::fromTheme(u"zoom_reset"_s));
    KStandardActions::selectAll(this, &ActionManager::selectAll, actionCollection);

    KStandardActions::keyBindings(this, &ActionManager::configureShortcuts, actionCollection);

    createAction(Action::ExportAsImage,
                 i18nc("@action", "Export as Image"),
                 {QKeySequence(QKeyCombination(Qt::CTRL | Qt::SHIFT, Qt::Key_E))},
                 this,
                 &ActionManager::exportToImage)
        ->setIcon(QIcon::fromTheme(u"document-export"_s));
    createAction(Action::ExportSelectedElementsAsImage, i18nc("@action", "Export as Image"), {}, this, &ActionManager::exportSelectedElementsToImage)
        ->setIcon(QIcon::fromTheme(u"document-export"_s));
    createAction(Action::GroupItems, i18nc("@action", "Group Items"), {QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_G))}, this, &ActionManager::groupItems)
        ->setIcon(QIcon::fromTheme(u"object-group"_s));
    createAction(Action::UngroupItems,
                 i18nc("@action", "Ungroup Items"),
                 {QKeySequence(QKeyCombination(Qt::CTRL | Qt::SHIFT, Qt::Key_G))},
                 this,
                 &ActionManager::ungroupItems)
        ->setIcon(QIcon::fromTheme(u"object-ungroup"_s));
    createAction(Action::DeleteSelection, i18nc("@action", "Delete"), {QKeySequence::Delete}, this, &ActionManager::deleteSelection)
        ->setIcon(QIcon::fromTheme(u"edit-delete"_s));
    createAction(Action::Clear, i18nc("@action", "Clear Canvas"), {}, this, &ActionManager::clear)->setIcon(QIcon::fromTheme(u"edit-delete"_s));

    createToolAction(Action::SwitchToFreeformTool,
                     i18nc("@action", "Freeform Tool"),
                     {QKeySequence(QKeyCombination(Qt::Key_P)), QKeySequence(QKeyCombination(Qt::Key_B))},
                     Tool::Type::Freeform);
    createToolAction(Action::SwitchToEraserTool, i18nc("@action", "Eraser Tool"), {QKeySequence(QKeyCombination(Qt::Key_E))}, Tool::Type::Eraser);
    createToolAction(Action::SwitchToSelectionTool,
                     i18nc("@action", "Selection Tool"),
                     {QKeySequence(QKeyCombination(Qt::Key_S)), QKeySequence(QKeyCombination(Qt::Key_V))},
                     Tool::Type::Selection);
    createToolAction(Action::SwitchToRectangleTool, i18nc("@action", "Rectangle Tool"), {QKeySequence(QKeyCombination(Qt::Key_R))}, Tool::Type::Rectangle);
    createToolAction(Action::SwitchToEllipseTool, i18nc("@action", "Ellipse Tool"), {QKeySequence(QKeyCombination(Qt::Key_O))}, Tool::Type::Ellipse);
    createToolAction(Action::SwitchToLineTool, i18nc("@action", "Line Tool"), {QKeySequence(QKeyCombination(Qt::Key_L))}, Tool::Type::Line);
    createToolAction(Action::SwitchToTextTool, i18nc("@action", "Text Tool"), {QKeySequence(QKeyCombination(Qt::Key_T))}, Tool::Type::Text);
    createToolAction(Action::SwitchToArrowTool, i18nc("@action", "Arrow Tool"), {QKeySequence(QKeyCombination(Qt::Key_A))}, Tool::Type::Arrow);
    createToolAction(Action::SwitchToMoveTool,
                     i18nc("@action", "Move Tool"),
                     {QKeySequence(QKeyCombination(Qt::Key_M)), QKeySequence(QKeyCombination(Qt::Key_H))},
                     Tool::Type::Move);
    createToolAction(Action::SwitchToImageTool, i18nc("@action", "Image Tool"), {QKeySequence(QKeyCombination(Qt::Key_I))}, Tool::Type::Image);
    createToolAction(Action::SwitchToDiamondTool, i18nc("@action", "Diamond Tool"), {QKeySequence(QKeyCombination(Qt::Key_D))}, Tool::Type::Diamond);

    createAction(Action::SendToBack, i18nc("@action", "Send To Back"), {}, this, [this]() {
        zorderMove(ItemUtils::ZorderMove::SendToBack);
    })->setIcon(QIcon::fromTheme(u"arrow-down-double"_s));
    createAction(Action::SendBackward, i18nc("@action", "Send Backward"), {}, this, [this]() {
        zorderMove(ItemUtils::ZorderMove::SendBackward);
    })->setIcon(QIcon::fromTheme(u"arrow-down"_s));
    createAction(Action::BringForward, i18nc("@action", "Bring Forward"), {}, this, [this]() {
        zorderMove(ItemUtils::ZorderMove::BringForward);
    })->setIcon(QIcon::fromTheme(u"arrow-up"_s));
    createAction(Action::BringToFront, i18nc("@action", "Bring To Front"), {}, this, [this]() {
        zorderMove(ItemUtils::ZorderMove::BringToFront);
    })->setIcon(QIcon::fromTheme(u"arrow-up-double"_s));

    createAction(Action::AlignTop, i18nc("@action", "Align Top"), {}, this, [this]() {
        alignItems(ItemUtils::AlignType::AlignTop);
    })->setIcon(QIcon::fromTheme(u"align-vertical-top"_s));
    createAction(Action::AlignVerticalCenter, i18nc("@action", "Center Vertically"), {}, this, [this]() {
        alignItems(ItemUtils::AlignType::AlignVerticalCenter);
    })->setIcon(QIcon::fromTheme(u"align-vertical-center"_s));
    createAction(Action::AlignBottom, i18nc("@action", "Align Bottom"), {}, this, [this]() {
        alignItems(ItemUtils::AlignType::AlignBottom);
    })->setIcon(QIcon::fromTheme(u"align-vertical-bottom"_s));
    createAction(Action::AlignLeft, i18nc("@action", "Align Left"), {}, this, [this]() {
        alignItems(ItemUtils::AlignType::AlignLeft);
    })->setIcon(QIcon::fromTheme(u"align-horizontal-left"_s));
    createAction(Action::AlignHorizontalCenter, i18nc("@action", "Center Horizontally"), {}, this, [this]() {
        alignItems(ItemUtils::AlignType::AlignHorizontalCenter);
    })->setIcon(QIcon::fromTheme(u"align-horizontal-center"_s));
    createAction(Action::AlignRight, i18nc("@action", "Align Right"), {}, this, [this]() {
        alignItems(ItemUtils::AlignType::AlignRight);
    })->setIcon(QIcon::fromTheme(u"align-horizontal-right"_s));

    createAction(Action::LockItems, i18nc("@action", "Lock"), {}, this, &ActionManager::slotLock)->setIcon(QIcon::fromTheme(u"lock"_s));

    createAction(Action::UnLockItem, i18nc("@action", "Unlock"), {}, this, &ActionManager::slotUnLock)->setIcon(QIcon::fromTheme(u"unlock"_s));

    createAction(Action::AddCustomElement, i18nc("@action", "Add to Library"), {}, this, &ActionManager::slotAddCustomElement);

    createAction(Action::NewPage,
                 i18nc("@action", "Create New Page"),
                 {QKeySequence(QKeyCombination(Qt::CTRL | Qt::SHIFT, Qt::Key_N))},
                 this,
                 &ActionManager::slotNewPage)
        ->setIcon(QIcon::fromTheme(u"list-add"_s));
    createAction(Action::DeletePage, i18nc("@action", "Delete Page"), {}, this, &ActionManager::slotDeletePage)->setIcon(QIcon::fromTheme(u"list-remove"_s));
    createAction(Action::NextPage,
                 i18nc("@action", "Next Page"),
                 {QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_PageDown))},
                 this,
                 &ActionManager::slotNextPage)
        ->setIcon(QIcon::fromTheme(u"go-next"_s));
    createAction(Action::PreviousPage,
                 i18nc("@action", "Previous Page"),
                 {QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_PageUp))},
                 this,
                 &ActionManager::slotPreviousPage)
        ->setIcon(QIcon::fromTheme(u"go-previous"_s));

    createAction(Action::ZenMode, i18nc("@action", "Toggle Zen Mode"), {QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_Z))}, this, &ActionManager::slotZenMode)
        ->setIcon(QIcon::fromTheme(u"view-hidden"_s));

    createAction(Action::Debug, i18nc("@action", "Debug"), {}, this, &ActionManager::slotDebug);
#if HAVE_WHATSNEWSNGSUPPORT
    createAction(Action::WhatsNew, i18nc("@action", "What's new"), {}, this, &ActionManager::slotShowWhatsNew);
#endif
    actionCollection->readSettings();

    // managing actions
    const auto spatialContext = m_context->spatialContext();
    connect(spatialContext, &SpatialContext::undoRedoChanged, this, &ActionManager::slotUpdateHistoryButtons);
    connect(spatialContext, &SpatialContext::commandHistoryChanged, this, &ActionManager::slotUpdateHistoryButtons);
    connect(spatialContext, &SpatialContext::redoTextChanged, this, [this](const QString &toolTip) {
        action(KStandardActions::Redo)->setToolTip(toolTip);
    });
    connect(spatialContext, &SpatialContext::undoTextChanged, this, [this](const QString &toolTip) {
        action(KStandardActions::Undo)->setToolTip(toolTip);
    });
    connect(m_context->renderingContext(), &RenderingContext::zoomFactorChanged, this, &ActionManager::slotUpdateZoomButtons);
    connect(m_context->selectionContext(), &SelectionContext::selectionUpdated, this, &ActionManager::slotUpdateZorderAndGroupButtons);

    connect(action(Action::BringForward), &QAction::triggered, this, &ActionManager::slotUpdateZorderAndGroupButtons);
    connect(action(Action::SendBackward), &QAction::triggered, this, &ActionManager::slotUpdateZorderAndGroupButtons);
    connect(action(Action::BringToFront), &QAction::triggered, this, &ActionManager::slotUpdateZorderAndGroupButtons);
    connect(action(Action::SendToBack), &QAction::triggered, this, &ActionManager::slotUpdateZorderAndGroupButtons);

    const auto pageManager = m_context->pageManager();
    connect(pageManager, &PageManager::currentPageChanged, this, &ActionManager::slotUpdatePageButtons);
    connect(pageManager, &PageManager::pageInserted, this, &ActionManager::slotUpdatePageButtons);
    connect(pageManager, &PageManager::pageRemoved, this, &ActionManager::slotUpdatePageButtons);
    connect(pageManager, &PageManager::pageMoved, this, &ActionManager::slotUpdatePageButtons);
    connect(pageManager, &PageManager::pagesReset, this, &ActionManager::slotUpdatePageButtons);
    connect(pageManager, &PageManager::pageMoved, this, [this]() {
        m_context->setCurrentFileModified(true);
    });
    connect(pageManager, &PageManager::pageRenamed, this, [this]() {
        m_context->setCurrentFileModified(true);
    });
    slotUpdatePageButtons();

    m_recentFiles->loadEntries(KConfigGroup(KSharedConfig::openConfig(), u"Recent Files"_s));
}

QAction *ActionManager::action(Action type) const
{
    return m_actionCollection->action(actionName(type));
}

QString ActionManager::actionName(Action type) const
{
    switch (type) {
    case Action::GroupItems:
        return u"group_items"_s;
    case Action::UngroupItems:
        return u"ungroup_items"_s;
    case Action::DeleteSelection:
        return u"delete_selection"_s;
    case Action::ExportAsImage:
        return u"export_as_image"_s;
    case Action::ExportSelectedElementsAsImage:
        return u"export_selected_elements_as_image"_s;
    case Action::SwitchToSelectionTool:
        return u"switch_to_selection_tool"_s;
    case Action::SwitchToFreeformTool:
        return u"switch_to_freeform_tool"_s;
    case Action::SwitchToRectangleTool:
        return u"switch_to_rectangle_tool"_s;
    case Action::SwitchToEllipseTool:
        return u"switch_to_ellipse_tool"_s;
    case Action::SwitchToLineTool:
        return u"switch_to_line_tool"_s;
    case Action::SwitchToArrowTool:
        return u"switch_to_arrow_tool"_s;
    case Action::SwitchToTextTool:
        return u"switch_to_text_tool"_s;
    case Action::SwitchToEraserTool:
        return u"switch_to_eraser_tool"_s;
    case Action::SwitchToMoveTool:
        return u"switch_to_move_tool"_s;
    case Action::Clear:
        return u"clear"_s;
    case Action::SendToBack:
        return u"send_to_back"_s;
    case Action::SendBackward:
        return u"send_backward"_s;
    case Action::BringForward:
        return u"bring_forward"_s;
    case Action::BringToFront:
        return u"bring_to_front"_s;
    case Action::AlignTop:
        return u"align_top"_s;
    case Action::AlignVerticalCenter:
        return u"align_vertical_center"_s;
    case Action::AlignBottom:
        return u"align_bottom"_s;
    case Action::AlignLeft:
        return u"align_left"_s;
    case Action::AlignHorizontalCenter:
        return u"align_horizontal_center"_s;
    case Action::AlignRight:
        return u"align_right"_s;
    case Action::Debug:
        return u"debug"_s;
    case Action::SwitchToDiamondTool:
        return u"switch_to_diamond_tool"_s;
    case Action::SwitchToImageTool:
        return u"switch_to_image_tool"_s;
    case Action::WhatsNew:
        return u"whatsnew"_s;
    case Action::LockItems:
        return u"lock_items"_s;
    case Action::UnLockItem:
        return u"unlock_item"_s;
    case Action::AddCustomElement:
        return u"add_custom_element"_s;
    case Action::NewPage:
        return u"new_page"_s;
    case Action::DeletePage:
        return u"delete_page"_s;
    case Action::NextPage:
        return u"next_page"_s;
    case Action::PreviousPage:
        return u"previous_page"_s;
    case Action::ZenMode:
        return u"zen_mode"_s;
    }
    Q_UNREACHABLE();
    return u""_s;
}

QAction *ActionManager::action(KStandardActions::StandardAction standardAction) const
{
    return m_actionCollection->action(actionName(standardAction));
}

QString ActionManager::actionName(KStandardActions::StandardAction standardAction) const
{
    return KStandardActions::name(standardAction);
}

QAction *ActionManager::action(KStandardAction::StandardAction standardAction) const
{
    return m_actionCollection->action(actionName(standardAction));
}

QString ActionManager::actionName(KStandardAction::StandardAction standardAction) const
{
    return KStandardAction::name(standardAction);
}

void ActionManager::undo()
{
    m_context->spatialContext()->commandHistory()->undo();
    m_context->renderingContext()->markForRender();
    m_context->renderingContext()->markForUpdate();
}

void ActionManager::redo()
{
    m_context->spatialContext()->commandHistory()->redo();
    m_context->renderingContext()->markForRender();
    m_context->renderingContext()->markForUpdate();
}

void ActionManager::slotLock()
{
    auto &selectedItems{m_context->selectionContext()->selectedItems()};
    if (selectedItems.empty()) {
        return;
    }

    QList<std::shared_ptr<Item>> items{selectedItems.begin(), selectedItems.end()};
    m_context->spatialContext()->commandHistory()->push(std::make_shared<LockCommand>(std::move(items), true));
    m_context->renderingContext()->markForRender();
    m_context->renderingContext()->markForUpdate();
    m_context->selectionContext()->reset();
}

void ActionManager::slotUnLock()
{
    QList<std::shared_ptr<Item>> items = dynamic_cast<SelectionTool &>(m_context->uiContext()->toolBar()->curTool()).getItemsUnderCursor(m_context);
    if (items.size() == 1 && items.at(0)->locked()) {
        m_context->spatialContext()->commandHistory()->push(std::make_shared<LockCommand>(std::move(items), false));
        m_context->renderingContext()->markForRender();
        m_context->renderingContext()->markForUpdate();
    }
}

void ActionManager::slotDebug()
{
    auto d = new DebugDialog;
    auto job = new SerializeJob(m_context, this);
    const SerializeJob::SerializeInfo info{
        .currentPage = m_context->pageManager()->currentPage(),
        .pages = m_context->pageManager()->pages(),
    };
    job->setSerializeInfo(info);
    connect(job, &SerializeJob::serializeDone, this, [d](const QJsonObject &obj) {
        const QJsonDocument doc(obj);
        const QString str = QString::fromLatin1(doc.toJson());
        d->setDebugInfo(str);
    });
    job->start();
    d->exec();
    delete d;
}

void ActionManager::copy()
{
    const auto &selectedItems{m_context->selectionContext()->selectedItems()};

    if (selectedItems.empty()) {
        return;
    }

    QList<std::shared_ptr<Item>> items{selectedItems.begin(), selectedItems.end()};
    m_context->spatialContext()->quadtree().reorder(items);

    QMimeData *data = new QMimeData;
    m_context->mimeManager()->writeData(*data, items);
    QApplication::clipboard()->setMimeData(data);
}

void ActionManager::paste()
{
    const QMimeData *data = QApplication::clipboard()->mimeData();
    if (!data) {
        return;
    }

    const QList<std::shared_ptr<Item>> items{m_context->mimeManager()->readData(*data)};

    if (items.isEmpty()) {
        return;
    }

    QRectF boundingBox;

    for (const auto &item : items) {
        boundingBox |= item->boundingBox();
    }

    const QPointF offset{m_context->spatialContext()->coordinateTransformer().viewToWorld(m_context->uiContext()->appEvent()->pos())};

    for (const auto &item : items) {
        const auto transform{item->transformObj().inverted()};

        const auto localInitialPos{transform.map(boundingBox.center())};
        const auto localFinalPos{transform.map(offset)};

        const auto localDelta{localFinalPos - localInitialPos};

        item->translate(localDelta);
    }

    m_context->spatialContext()->commandHistory()->push(std::make_shared<InsertItemCommand>(items));

    m_context->selectionContext()->setSelectedItems(items.begin(), items.end());

    m_context->renderingContext()->markForRender();
    m_context->renderingContext()->markForUpdate();
}

void ActionManager::zoomIn()
{
    m_context->renderingContext()->zoomIn();
}

void ActionManager::zoomOut()
{
    m_context->renderingContext()->zoomOut();
}

void ActionManager::zoomReset()
{
    m_context->renderingContext()->updateZoomFactor(1);
}

void ActionManager::switchToTool(Tool::Type type)
{
    m_context->uiContext()->toolBar()->changeTool(type);
}

void ActionManager::zorderMove(ItemUtils::ZorderMove move)
{
    auto &selectedItems{m_context->selectionContext()->selectedItems()};
    if (selectedItems.empty()) {
        return;
    }

    QList<std::shared_ptr<Item>> items{selectedItems.begin(), selectedItems.end()};
    m_context->spatialContext()->commandHistory()->push(std::make_shared<ZorderCommand>(std::move(items), move));
    m_context->renderingContext()->markForRender();
    m_context->renderingContext()->markForUpdate();
}

void ActionManager::alignItems(ItemUtils::AlignType alignType)
{
    auto &selectedItems{m_context->selectionContext()->selectedItems()};
    if (selectedItems.empty()) {
        return;
    }

    QList<std::shared_ptr<Item>> items{selectedItems.begin(), selectedItems.end()};
    auto alignCommand = std::make_shared<AlignItemCommand>(std::move(items), alignType);
    if (alignCommand->hasChanged()) {
        m_context->spatialContext()->commandHistory()->push(alignCommand);
        m_context->renderingContext()->markForRender();
        m_context->renderingContext()->markForUpdate();
    }
}

void ActionManager::switchToMoveTool()
{
    m_context->uiContext()->toolBar()->changeTool(Tool::Type::Move);
}

void ActionManager::groupItems()
{
    auto &selectedItems{m_context->selectionContext()->selectedItems()};
    if (selectedItems.empty()) {
        return;
    }

    QList<std::shared_ptr<Item>> items{selectedItems.begin(), selectedItems.end()};
    m_context->spatialContext()->commandHistory()->push(std::make_shared<GroupCommand>(m_context, std::move(items)));
    m_context->renderingContext()->markForRender();
    m_context->renderingContext()->markForUpdate();
}

void ActionManager::ungroupItems()
{
    auto &selectedItems{m_context->selectionContext()->selectedItems()};
    if (selectedItems.empty()) {
        return;
    }

    QList<std::shared_ptr<Item>> items{selectedItems.begin(), selectedItems.end()};
    m_context->spatialContext()->commandHistory()->push(std::make_shared<UngroupCommand>(std::move(items)));
    m_context->renderingContext()->markForRender();
    m_context->renderingContext()->markForUpdate();
}

void ActionManager::deleteSelection()
{
    auto &selectedItems{m_context->selectionContext()->selectedItems()};
    auto commandHistory{m_context->spatialContext()->commandHistory()};

    QList<std::shared_ptr<Item>> items{selectedItems.begin(), selectedItems.end()};
    commandHistory->push(std::make_shared<RemoveItemCommand>(std::move(items)));

    m_context->renderingContext()->markForRender();
    m_context->renderingContext()->markForUpdate();

    QList<std::shared_ptr<Item>> selectedItemsVector{selectedItems.begin(), selectedItems.end()};
    if (!selectedItemsVector.isEmpty()) {
        m_context->spatialContext()->commandHistory()->push(std::make_shared<DeselectCommand>(std::move(selectedItemsVector)));
    }
}

void ActionManager::selectAll()
{
    switchToTool(Tool::Type::Selection);

    auto allItems{m_context->spatialContext()->quadtree().getAllItems(true /*exclude locked items*/)};
    if (!allItems.isEmpty()) {
        m_context->spatialContext()->commandHistory()->push(std::make_shared<SelectCommand>(std::move(allItems)));

        m_context->renderingContext()->markForRender();
        m_context->renderingContext()->markForUpdate();
    }
}

void ActionManager::openRecentFile(const QUrl &url)
{
    if (!confirmSaveAfterModification()) {
        return;
    }
    loadFile(url.toLocalFile());
}

void ActionManager::newFile()
{
    if (!confirmSaveAfterModification()) {
        return;
    }

    m_context->reset();
    auto page = new Page(m_context);
    page->setName(Page::defaultName(0));
    m_context->pageManager()->setPages({page});
    m_context->renderingContext()->markForRender();
    m_context->renderingContext()->markForUpdate();
    m_context->setCurrentFileModified(false);
}

void ActionManager::saveAsNewFile()
{
    const QDir homeDir{QDir::home()};
    QString text{i18n("Untitled.%1", Common::drawyFileExt)};
    const QString defaultFilePath = homeDir.filePath(text);
    text = i18n("Drawy (*.%1)", Common::drawyFileExt);
    const QString fileName{QFileDialog::getSaveFileName(m_context->parentWidget(), i18nc("@title:window", "Save File"), defaultFilePath, text)};
    if (fileName.isEmpty()) {
        return;
    }
    auto job = new SaveAsJob(m_context, this);
    const SaveAsJob::SaveAsInfo info{
        .filePath = fileName,
        .pages = m_context->pageManager()->pages(),
        .currentPage = m_context->pageManager()->currentPage(),
    };
    job->setSaveAsInfo(info);
    connect(job, &SaveAsJob::saveFileDone, this, [fileName](const QJsonObject &obj) {
        SerializerUtils::saveInFile(obj, fileName);
    });
    job->start();
}

void ActionManager::clear()
{
    if (KMessageBox::ButtonCode::PrimaryAction
        == KMessageBox::questionTwoActions(nullptr,
                                           i18nc("@action", "Do you really want to clear the canvas?"),
                                           i18nc("@action", "Clear"),
                                           KStandardGuiItem::ok(),
                                           KStandardGuiItem::cancel())) {
        auto allItems{m_context->spatialContext()->quadtree().getAllItems()};
        m_context->spatialContext()->commandHistory()->push(std::make_shared<RemoveItemCommand>(std::move(allItems)));
        m_context->renderingContext()->markForRender();
        m_context->renderingContext()->markForUpdate();
    }
}

#if HAVE_WHATSNEWSNGSUPPORT
void ActionManager::slotShowWhatsNew()
{
    TextAddonsWidgets::WhatsNewNgDialog dlg;
    dlg.setReleases(m_releases);
    dlg.exec();
}

void ActionManager::setReleasesInfo(const QList<KAboutRelease> &releases)
{
    m_releases = releases;
}
#endif

void ActionManager::saveCurrentFile()
{
    if (m_context->fileNeedsName()) {
        saveAsNewFile();
        return;
    }

    const auto fileName{m_context->currentFileName()};
    auto job = new SaveAsJob(m_context, this);
    const SaveAsJob::SaveAsInfo info{
        .filePath = fileName,
        .pages = m_context->pageManager()->pages(),
        .currentPage = m_context->pageManager()->currentPage(),
    };

    job->setSaveAsInfo(info);
    connect(job, &SaveAsJob::saveFileDone, this, [fileName](const QJsonObject &obj) {
        SerializerUtils::saveInFile(obj, fileName);
    });

    job->start();
}

void ActionManager::openFile()
{
    if (!confirmSaveAfterModification()) {
        return;
    }

    const QString filter = i18n("Drawy (*.%1)", Common::drawyFileExt);

    const QDir homeDir{QDir::home()};
    const QString fileName = QFileDialog::getOpenFileName(m_context->parentWidget(), i18nc("@title:window", "Open File"), homeDir.path(), filter);
    if (fileName.isEmpty()) {
        return;
    }

    loadFile(fileName);
    m_recentFiles->addUrl(QUrl::fromLocalFile(fileName));
    m_recentFiles->saveEntries(KConfigGroup(KSharedConfig::openConfig(), u"Recent Files"_s));
}

void ActionManager::exportToImageElements(const QList<std::shared_ptr<Item>> &items)
{
    const QDir homeDir{QDir::home()};
    const QString text = i18n("Untitled.svg");
    const QString defaultFilePath = homeDir.filePath(text);

    const QString svgFilter = i18n("SVG (*.svg)");
    const QString pngFilter = i18n("PNG (*.png)");

    QString selectedFilter;
    const QString fileName{QFileDialog::getSaveFileName(m_context->parentWidget(),
                                                        i18nc("@title:window", "Export to Image"),
                                                        defaultFilePath,
                                                        svgFilter + u";;"_s + pngFilter,
                                                        &selectedFilter)};

    if (fileName.isEmpty()) {
        return;
    }

    QFile file{fileName};
    if (!file.open(QIODevice::WriteOnly)) {
        qCWarning(DRAWY_LOG) << "Error: There was an error opening the export file.";
        return;
    }

    if (selectedFilter == svgFilter) {
        QXmlStreamWriter stream(&file);
        stream.setAutoFormatting(true);

        SvgSerializer::writeSvg(stream, items, m_context->renderingContext()->canvas()->canvasBg());
    } else if (selectedFilter == pngFilter) {
        PngSerializer::writePng(file, items, m_context->renderingContext()->canvas()->canvasBg());
    }
}

void ActionManager::exportSelectedElementsToImage()
{
    const auto selectedItems = m_context->selectionContext()->selectedItems();
    const QList<std::shared_ptr<Item>> items{selectedItems.begin(), selectedItems.end()};
    exportToImageElements(items);
}

void ActionManager::exportToImage()
{
    exportToImageElements(m_context->spatialContext()->quadtree().getAllItems());
}

void ActionManager::loadFile(const QString &fileName)
{
    auto job = new LoadJob(m_context, this);
    job->setFileName(fileName);
    connect(job, &LoadJob::loadDone, this, &ActionManager::slotLoadDone);
    connect(job, &LoadJob::loadFailed, this, [this, fileName]() {
        slotLoadFailed(fileName);
    });

    job->start();
}

// The return value indicates whether you can proceed or not (if cancelled)
bool ActionManager::confirmSaveAfterModification()
{
    if (!m_context->currentFileModified()) {
        // continue with the action
        return true;
    }

    const auto fileName{m_context->currentFileName()};
    const auto message{
        i18n("The document \"%1\" has been modified.\nDo you want "
             "to save your changes or discard them?",
             fileName)};

    const int choice = KMessageBox::questionTwoActionsCancel(m_context->parentWidget(),
                                                             message,
                                                             i18nc("@title:window", "Action Required"),
                                                             KStandardGuiItem::save(),
                                                             KStandardGuiItem::discard(),
                                                             KStandardGuiItem::cancel());

    if (choice == KMessageBox::Cancel) {
        return false;
    }

    if (choice == KMessageBox::PrimaryAction) {
        saveCurrentFile();
    }

    return true;
}

void ActionManager::slotLoadFailed(const QString &fileName)
{
    KMessageBox::error(m_context->parentWidget(), i18n("Unable to load \"%1\".", fileName), i18nc("@title:window", "Load File"));
}

void ActionManager::slotNewPage()
{
    addPage();
}

void ActionManager::addPage(const QString &name)
{
    const auto pageManager = m_context->pageManager();
    const int index{pageManager->currentPage() + 1};
    auto page = new Page(m_context);
    page->setName(name.isEmpty() ? Page::defaultName(pageManager->pages().count()) : name);
    pageManager->insertPage(index, page);
    activatePage(index);
    m_context->setCurrentFileModified(true);
}

void ActionManager::slotDeletePage()
{
    deletePage(m_context->pageManager()->currentPage());
}

void ActionManager::deletePage(int index)
{
    const auto pageManager = m_context->pageManager();
    if (pageManager->pages().count() <= 1 || index < 0 || index >= pageManager->pages().count()) {
        return;
    }

    const QPointer<Page> page{pageManager->pages().at(index)};
    if (page->quadtree().size() > 0) {
        const int answer = KMessageBox::warningContinueCancel(m_context->parentWidget(),
                                                              i18n("Do you really want to delete the page \"%1\" and its content?", page->name()),
                                                              i18nc("@title:window", "Delete Page"),
                                                              KStandardGuiItem::del());
        if (answer != KMessageBox::Continue) {
            return;
        }
        // Pages can be modified by the MCP server while the dialog is open
        if (!page) {
            return;
        }
        index = pageManager->pages().indexOf(page);
    }
    removePage(index);
}

void ActionManager::removePage(int index)
{
    const auto pageManager = m_context->pageManager();
    if (pageManager->pages().count() <= 1 || index < 0 || index >= pageManager->pages().count()) {
        return;
    }

    const bool isCurrentPage{index == pageManager->currentPage()};
    if (isCurrentPage) {
        // Selected items belong to the page which will be deleted
        m_context->selectionContext()->reset();
    }
    pageManager->removePage(index);
    if (isCurrentPage) {
        refreshCurrentPage();
    }
    m_context->setCurrentFileModified(true);
}

void ActionManager::slotNextPage()
{
    activatePage(m_context->pageManager()->currentPage() + 1);
}

void ActionManager::slotPreviousPage()
{
    activatePage(m_context->pageManager()->currentPage() - 1);
}

void ActionManager::slotZenMode()
{
    m_zenMode = !m_zenMode;
    action(Action::ZenMode)->setIcon(QIcon::fromTheme(m_zenMode ? u"view-visible"_s : u"view-hidden"_s));

    auto uiContext{m_context->uiContext()};
    const auto config{DrawyGlobalConfig::self()};
    uiContext->propertyBar()->setZenMode(m_zenMode && config->hidePropertyBar());
    uiContext->topWidgets()->setVisible(!(m_zenMode && config->hideToolbar()));
    uiContext->topLeftWidgets()->setVisible(!(m_zenMode && config->hideMenuAndFile()));
    uiContext->bottomLeftWidgets()->setVisible(!(m_zenMode && config->hideZoomAndPage()));
}

void ActionManager::activatePage(int index)
{
    const auto pageManager = m_context->pageManager();
    if (index < 0 || index >= pageManager->pages().count() || index == pageManager->currentPage()) {
        return;
    }
    m_context->selectionContext()->reset();
    pageManager->setCurrentPage(index);
    refreshCurrentPage();
}

void ActionManager::refreshCurrentPage()
{
    const auto renderingContext = m_context->renderingContext();
    renderingContext->setZoomFactor(m_context->pageManager()->currentPageObject()->zoomFactor());
    renderingContext->cacheGrid().markAllDirty();
    renderingContext->itemCache().clear();
    renderingContext->markForRender();
    renderingContext->markForUpdate();
}

void ActionManager::slotUpdatePageButtons()
{
    const auto pageManager = m_context->pageManager();
    const int count{static_cast<int>(pageManager->pages().count())};
    const int current{pageManager->currentPage()};
    action(Action::PreviousPage)->setEnabled(current > 0);
    action(Action::NextPage)->setEnabled(current >= 0 && current < count - 1);
    action(Action::DeletePage)->setEnabled(count > 1);
}

void ActionManager::slotLoadDone(const LoadJobUtil::DeserializeInfo &info)
{
    LoadJobUtil::loadFile(m_context, info);
}

QAction *ActionManager::createAction(const Action &type, const QString &title, const QList<QKeySequence> &keys)
{
    auto result{new QAction(title, m_actionCollection)};
    result->setShortcuts(keys);

    m_actionCollection->addAction(actionName(type), result);
    m_actionCollection->setDefaultShortcuts(result, keys);

    return result;
}

QAction *ActionManager::createToolAction(const Action &actionType, const QString &title, const QList<QKeySequence> &keys, Tool::Type toolType)
{
    return createAction(actionType, title, keys, this, [this, toolType]() -> void {
        switchToTool(toolType);
    });
}

void ActionManager::configureSettings()
{
    ConfigureSettingsDialog dlg(m_context->parentWidget());
    if (dlg.exec()) {
        Q_EMIT settingsChanged();
    }
}

void ActionManager::slotUpdateZoomButtons()
{
    if (m_context->renderingContext()->canZoomIn()) {
        action(KStandardActions::ZoomIn)->setEnabled(true);
    } else {
        action(KStandardActions::ZoomIn)->setEnabled(false);
    }

    if (m_context->renderingContext()->canZoomOut()) {
        action(KStandardActions::ZoomOut)->setEnabled(true);
    } else {
        action(KStandardActions::ZoomOut)->setEnabled(false);
    }
}

void ActionManager::slotUpdateHistoryButtons()
{
    if (m_context->spatialContext()->commandHistory()->canUndo()) {
        action(KStandardActions::Undo)->setEnabled(true);
    } else {
        action(KStandardActions::Undo)->setEnabled(false);
    }

    if (m_context->spatialContext()->commandHistory()->canRedo()) {
        action(KStandardActions::Redo)->setEnabled(true);
    } else {
        action(KStandardActions::Redo)->setEnabled(false);
    }
}

void ActionManager::configureShortcuts()
{
    KShortcutsDialog dialog(m_context->parentWidget());
    dialog.addCollection(m_actionCollection);

    dialog.configure();
}

void ActionManager::slotUpdateZorderAndGroupButtons()
{
    auto selectionContext{m_context->selectionContext()};
    auto &quadtree{m_context->spatialContext()->quadtree()};

    bool atLeastOneCanMoveBack{false};
    bool atLeastOneCanMoveForward{false};
    bool atLeastOneGroup{false};

    const auto selectedItems{selectionContext->selectedItems()};
    for (const auto &item : std::as_const(selectedItems)) {
        if (quadtree.canMoveBackwards(item)) {
            atLeastOneCanMoveBack = true;
        }

        if (quadtree.canMoveForwards(item)) {
            atLeastOneCanMoveForward = true;
        }
        if (item->formType() == Item::FormType::Group) {
            atLeastOneGroup = true;
        }
    }

    if (atLeastOneCanMoveForward) {
        action(Action::BringForward)->setEnabled(true);
        action(Action::BringToFront)->setEnabled(true);
    } else {
        action(Action::BringForward)->setEnabled(false);
        action(Action::BringToFront)->setEnabled(false);
    }

    if (atLeastOneCanMoveBack) {
        action(Action::SendBackward)->setEnabled(true);
        action(Action::SendToBack)->setEnabled(true);
    } else {
        action(Action::SendBackward)->setEnabled(false);
        action(Action::SendToBack)->setEnabled(false);
    }

    action(Action::GroupItems)->setEnabled(selectedItems.size() > 1);
    action(Action::UngroupItems)->setEnabled(atLeastOneGroup);
}

void ActionManager::slotAddCustomElement()
{
    const QList<std::shared_ptr<Item>> items = dynamic_cast<SelectionTool &>(m_context->uiContext()->toolBar()->curTool()).getItemsUnderCursor(m_context);
    if (items.size() == 1) {
        auto manager = m_context->uiContext()->customElementsManager();
        manager->addItem(items.constFirst());
    }
}

#include "moc_actionmanager.cpp"
