// SPDX-FileCopyrightText: 2026 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "transformhandlerutils.hpp"
#include <QRectF>
#include <cstdint>
class ApplicationContext;

class TransformHandler
{
    // structs
public:
    enum class State : uint8_t {
        Locked,
        Unlocked
    };

    // just a helper function
    static constexpr QRectF createHandle(const QPointF pos, const qreal size)
    {
        return QRectF{pos.x() - size / 2.0, pos.y() - size / 2.0, size, size};
    }

    // static members
    /// @brief It returns a singleton instance of the provided handlerType since
    /// these handlers are stateless
    static TransformHandler *getHandler(TransformHandlerUtils::Type handlerType);

    // virtual members
    virtual ~TransformHandler() = default;

    virtual void renderHandles(ApplicationContext *context);

    [[nodiscard]] virtual bool shouldActivate(ApplicationContext *context) = 0;
    [[nodiscard]] virtual TransformHandler::State mousePressed(ApplicationContext *context);
    [[nodiscard]] virtual TransformHandler::State mouseMoved(ApplicationContext *context);
    [[nodiscard]] virtual TransformHandler::State mouseReleased(ApplicationContext *context);
};
