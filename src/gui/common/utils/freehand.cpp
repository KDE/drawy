// SPDX-FileCopyrightText: 2026 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "freehand.hpp"
#include "drawyglobalconfig.h"
#include "math.hpp"
#include <QtMath>
#include <algorithm>
#include <numbers>
#include <stdexcept>

namespace Common::Utils::Freehand
{
void updateSettings()
{
    streamline = DrawyGlobalConfig::self()->streamline();
    thinning = DrawyGlobalConfig::self()->thinning();
}

QPainterPath getStroke(const QList<QPointF> &points, const QList<qreal> &pressures, const bool simulatePressure, const qreal thickness)
{
    return getStrokePath(getStrokePolygon(getStrokePoints(points, pressures, simulatePressure, thickness), thickness));
}

QPainterPath getStroke(const QList<QPointF> &points, const QList<qreal> &pressures, const bool simulatePressure, const qreal thickness, qreal &lastPressure)
{
    const auto strokePoints{getStrokePoints(points, pressures, simulatePressure, thickness)};

    if (!strokePoints.empty()) {
        lastPressure = strokePoints.back().pressure;
    }

    return getStrokePath(getStrokePolygon(strokePoints, thickness));
}

QList<StrokePoint> getStrokePoints(const QList<QPointF> &points, const QList<qreal> &pressures, const bool simulatePressure, const qreal thickness)
{
    using namespace Common::Utils::Math;
    if (points.size() != pressures.size()) {
        throw std::logic_error("Pressures and points list have different sizes");
    }

    if (points.empty()) {
        return QList<StrokePoint>();
    }

    QList<StrokePoint> result;
    result.reserve(points.size());

    const qreal initialPressure{simulatePressure ? 0.5 : pressures[0]};
    result.push_back(StrokePoint{points[0], QPointF{0.0, 0.0}, initialPressure});

    if (points.size() == 1) {
        return result;
    }

    const qreal streamlineFactor{minStreamline + (1.0 - std::clamp(streamline, 0.0, 1.0)) * streamlineRange};
    const qreal safeThickness{qMax(1.0, thickness)};
    constexpr qreal minStepSquared{1e-6};

    const auto appendPoint = [&](const QPointF &target, const qreal rawPressure, const qreal stepT) -> bool {
        const StrokePoint &prev{result.back()};
        const QPointF interpolated{(stepT >= 1.0) ? target : lerp(prev.point, target, stepT)};
        const QPointF delta{interpolated - prev.point};
        const qreal distSq{delta.x() * delta.x() + delta.y() * delta.y()};

        if (distSq < minStepSquared) {
            return false;
        }

        qreal press{rawPressure};
        if (simulatePressure) {
            const qreal speed{qMin(1.0, qSqrt(distSq) / safeThickness)};
            const qreal change{qMin(1.0, 1.0 - speed)};
            press = qMin(1.0, prev.pressure + (change - prev.pressure) * (speed * 0.275));
        }

        result.push_back(StrokePoint{interpolated, unitVector(delta), press});
        return true;
    };

    for (qsizetype pos = 1; pos < points.size(); pos++) {
        appendPoint(points[pos], pressures[pos], streamlineFactor);
    }

    if (streamlineFactor < 1.0) {
        constexpr int maxCatchupSteps{8};
        for (int step = 0; step < maxCatchupSteps; step++) {
            if (!appendPoint(points.back(), pressures.back(), streamlineFactor)) {
                break;
            }
        }
        appendPoint(points.back(), pressures.back(), 1.0);
    }

    if (result.size() > 1) {
        result[0].vector = result[1].vector;
    }

    if (!simulatePressure && result.size() > 2) {
        QList<qreal> rawPressures;
        rawPressures.reserve(result.size());
        for (qsizetype pos = 0; pos < result.size(); pos++) {
            rawPressures.push_back(result[pos].pressure);
        }

        constexpr qsizetype halfWindow{2};
        for (qsizetype pos = 0; pos < result.size(); pos++) {
            const qsizetype start{qMax(qsizetype{0}, pos - halfWindow)};
            const qsizetype end{qMin(result.size() - 1, pos + halfWindow)};
            qreal pressureSum{0.0};
            for (qsizetype k = start; k <= end; k++) {
                pressureSum += rawPressures[k];
            }
            result[pos].pressure = pressureSum / static_cast<qreal>(end - start + 1);
        }
    }

    return result;
}

QList<QPointF> getStrokePolygon(const QList<StrokePoint> &points, const qreal thickness)
{
    using namespace Common::Utils::Math;
    if (points.empty()) {
        return QList<QPointF>();
    }

    const auto clampedRadius = [&](const StrokePoint &pt) -> qreal {
        return qMax(0.01, getStrokeRadius(thickness, pt.pressure));
    };

    // if there is only one point, draw a circle
    if (points.size() == 1) {
        QList<QPointF> polygonPoints;
        const QPointF radiusVector{clampedRadius(points[0]), 0.0};

        constexpr int steps{24};
        polygonPoints.reserve(steps);
        for (int i = 0; i < steps; i++) {
            const qreal delta{static_cast<qreal>(i) / steps};
            const QPointF point{rotateVector(radiusVector, 2.0 * std::numbers::pi * delta) + points[0].point};
            polygonPoints.push_back(point);
        }
        return polygonPoints;
    }

    QList<QPointF> leftPoints;
    QList<QPointF> rightPoints;
    leftPoints.reserve(points.size() + 32);
    rightPoints.reserve(points.size() + 32);

    const qreal minDistance{qMax(0.5, thickness * smoothing * 0.5)};

    const auto appendEndpoint = [&](const StrokePoint &pt) -> void {
        const qreal radius{clampedRadius(pt)};
        const QPointF perpVec{QPointF{pt.vector.y(), -pt.vector.x()} * radius};
        leftPoints.push_back(pt.point + perpVec);
        rightPoints.push_back(pt.point - perpVec);
    };

    // inserting points
    appendEndpoint(points.front());

    for (qsizetype pos = 1; pos < points.size() - 1; pos++) {
        const StrokePoint &cur{points[pos]};
        const QPointF &prevUnit{cur.vector};
        const QPointF &nextUnit{points[pos + 1].vector};
        const qreal dot{std::clamp(dotProduct(prevUnit, nextUnit), -1.0, 1.0)};
        const qreal radius{clampedRadius(cur)};

        if (dot < 0.0) {
            const qreal sweepAngle{qAcos(dot)};
            const qreal cross{prevUnit.x() * nextUnit.y() - prevUnit.y() * nextUnit.x()};
            const bool isRightTurn{cross > 0.0};

            const QPointF prevLeftNormal{prevUnit.y(), -prevUnit.x()};
            const QPointF nextLeftNormal{nextUnit.y(), -nextUnit.x()};
            const QPointF outerNormal{isRightTurn ? prevLeftNormal : -prevLeftNormal};
            const QPointF innerPrevNormal{isRightTurn ? -prevLeftNormal : prevLeftNormal};
            const QPointF innerNextNormal{isRightTurn ? -nextLeftNormal : nextLeftNormal};
            const qreal signedSweep{isRightTurn ? sweepAngle : -sweepAngle};

            QList<QPointF> &outerPoints{isRightTurn ? leftPoints : rightPoints};
            QList<QPointF> &innerPoints{isRightTurn ? rightPoints : leftPoints};

            const int capSteps{std::clamp(static_cast<int>(qCeil(sweepAngle * radius / minDistance)), 3, 13)};
            const QPointF startRadiusVec{outerNormal * radius};
            for (int i = 0; i <= capSteps; i++) {
                const qreal delta{static_cast<qreal>(i) / capSteps};
                const QPointF outerPt{cur.point + rotateVector(startRadiusVec, signedSweep * delta)};
                if (i == capSteps || Math::dist(outerPoints.back(), outerPt) >= minDistance) {
                    outerPoints.push_back(outerPt);
                }
            }

            const QPointF innerEntry{cur.point + innerPrevNormal * radius};
            const QPointF innerExit{cur.point + innerNextNormal * radius};
            if (Math::dist(innerPoints.back(), innerEntry) >= minDistance) {
                innerPoints.push_back(innerEntry);
            }
            if (Math::dist(innerPoints.back(), innerExit) >= minDistance) {
                innerPoints.push_back(innerExit);
            }
        } else {
            const QPointF tangent{unitVector(prevUnit + nextUnit)};
            const QPointF perpVec{QPointF{tangent.y(), -tangent.x()} * radius};
            const QPointF newLeft{cur.point + perpVec};
            const QPointF newRight{cur.point - perpVec};

            if (dotProduct(newLeft - leftPoints.back(), tangent) >= 0.0 && Math::dist(leftPoints.back(), newLeft) >= minDistance) {
                leftPoints.push_back(newLeft);
            }
            if (dotProduct(newRight - rightPoints.back(), tangent) >= 0.0 && Math::dist(rightPoints.back(), newRight) >= minDistance) {
                rightPoints.push_back(newRight);
            }
        }
    }

    appendEndpoint(points.back());

    const auto appendSemiCircleCap = [&](QList<QPointF> &targetPoints, const QPointF &center, const qreal capRadius) -> void {
        const int steps{std::clamp(static_cast<int>(qCeil(std::numbers::pi * capRadius / minDistance)), 6, 24)};
        const QPointF radiusVector{targetPoints.back() - center};
        for (int i = 1; i < steps; i++) {
            const qreal delta{static_cast<qreal>(i) / steps};
            targetPoints.push_back(rotateVector(radiusVector, std::numbers::pi * delta) + center);
        }
    };

    // drawing the end cap
    appendSemiCircleCap(leftPoints, points.back().point, clampedRadius(points.back()));

    std::reverse(rightPoints.begin(), rightPoints.end());

    // drawing the start cap
    appendSemiCircleCap(rightPoints, points.front().point, clampedRadius(points.front()));

    return leftPoints + rightPoints;
}

QPainterPath getStrokePath(const QList<QPointF> &points)
{
    if (points.size() < 3) {
        return {};
    }

    QPainterPath path;
    path.moveTo((points.back() + points.front()) / 2.0);

    for (qsizetype pos = 0; pos < points.size(); pos++) {
        const QPointF curPoint{points[pos]};
        const QPointF nextPoint{points[(pos + 1) % points.size()]};
        const QPointF midPoint{(curPoint + nextPoint) / 2.0};

        path.quadTo(curPoint, midPoint);
    }

    path.closeSubpath();
    path.setFillRule(Qt::WindingFill);

    return path;
}

QPainterPath getStrokeOutline(const QList<StrokePoint> &points)
{
    if (points.isEmpty()) {
        return {};
    }

    QPainterPath path;
    path.moveTo(points[0].point);

    if (points.size() == 1) {
        path.lineTo(points[0].point);
        return path;
    }

    for (qsizetype pos = 0; pos < points.size() - 1; pos++) {
        const QPointF curPoint{points[pos].point};
        const QPointF nextPoint{points[pos + 1].point};
        const QPointF midPoint{(curPoint + nextPoint) / 2.0};

        path.quadTo(curPoint, midPoint);
    }

    path.lineTo(points.back().point);

    return path;
}

[[nodiscard]] qreal getStrokeRadius(const qreal thickness, const qreal pressure)
{
    return thickness * (0.5 - thinning * (0.5 - pressure));
}
} // namespace Common::Utils::Freehand
