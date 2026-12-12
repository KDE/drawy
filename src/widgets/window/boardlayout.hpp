// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QLayout>
#include <array>

class BoardLayout : public QLayout
{
    Q_OBJECT
public:
    explicit BoardLayout(QWidget *parent = nullptr);
    ~BoardLayout() override;

    void addItem(QLayoutItem *item) override;
    QLayoutItem *itemAt(int index) const override;
    QLayoutItem *takeAt(int index) override;
    void setGeometry(const QRect &rect) override;
    [[nodiscard]] int count() const override;
    QSize sizeHint() const override;
    QSize minimumSize() const override;

    void setLeftWidget(QWidget *const item, bool pinned = false);
    void setTopWidget(QWidget *const item, bool pinned = false);
    void setRightWidget(QWidget *const item, bool pinned = false);
    void setBottomWidget(QWidget *const item, bool pinned = false);
    void setTopLeftWidget(QWidget *const item, bool pinned = false);
    void setTopRightWidget(QWidget *const item, bool pinned = false);
    void setBottomLeftWidget(QWidget *const item, bool pinned = false);
    void setBottomRightWidget(QWidget *const item, bool pinned = false);
    void setCentralWidget(QWidget *const item);
    void setMargins(int margins);

private:
    QLayoutItem *m_centralWidget{nullptr};
    QLayoutItem *m_leftWidget{nullptr};
    QLayoutItem *m_topWidget{nullptr};
    QLayoutItem *m_rightWidget{nullptr};
    QLayoutItem *m_bottomWidget{nullptr};
    QLayoutItem *m_topLeftWidget{nullptr};
    QLayoutItem *m_topRightWidget{nullptr};
    QLayoutItem *m_bottomLeftWidget{nullptr};
    QLayoutItem *m_bottomRightWidget{nullptr};

    std::array<QLayoutItem **, 5> m_widgets{};

    bool m_isLeftPinned{false};
    bool m_isTopPinned{false};
    bool m_isRightPinned{false};
    bool m_isBottomPinned{false};
    bool m_isTopLeftPinned{false};
    bool m_isTopRightPinned{false};
    bool m_isBottomLeftPinned{false};
    bool m_isBottomRightPinned{false};

    [[nodiscard]] static QSize effectiveSize(QLayoutItem *item);

    int m_margins{0};
};
