//
// Created by eric on 4/14/25.
//
#include <iostream>
#include <ostream>
#include <qfont.h>
#include <QGraphicsSceneMouseEvent>
#include <private/qdoublevector2d_p.h>
#include <private/qwebmercator_p.h>


#include "../scene_element/region_item.h"

void RegionItem::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    QGraphicsPathItem::mousePressEvent(event);
    emit wakeUp(id());
    event->accept();
}

RegionItem::RegionItem(const QGeoPolygon &polygon, const long long id) {
    constexpr double scale_factor = 1.0;
    constexpr double filter_factor = 0.01;
    QPolygonF polygon_f;
    bool first_time = true;
    QPointF point_pre;
    setId(id);
    // if (polygon.perimeter().isEmpty()) {
    //     return;
    // }
    QPainterPath path;

    for (const auto &coordinate: polygon.perimeter()) {
        auto point = QWebMercator::coordToMercator(coordinate).toPointF();
        point.setX(point.x() * size_.width() * scale_factor);
        point.setY(point.y() * size_.height() * scale_factor);
        if (!first_time) {
            if (std::abs(point_pre.x() - point.x()) > size_.width() * scale_factor / filter_factor ||
                std::abs(point_pre.y() - point.y()) > size_.height() * scale_factor / filter_factor) {
                continue;
            }
        }
        first_time = false;
        polygon_f << point;
        point_pre = point;
    }
    polygon_f.append(polygon_f[0]);
    path.setFillRule(Qt::OddEvenFill);
    path.addPolygon(polygon_f);
    for (int i = 0; i < polygon.holesCount(); i++) {
        const auto &hole = polygon.holePath(i);
        QList<QPointF> points;
        QPointF prev = {0, 0};
        bool first = true;
        for (const auto &point: hole) {
            auto pnt = QWebMercator::coordToMercator(point).toPointF();
            pnt.setX(pnt.x() * size_.width() * scale_factor);
            pnt.setY(pnt.y() * size_.height() * scale_factor);
            if (!first) {
                if (std::abs(prev.x() - pnt.x()) > size_.width() * scale_factor / filter_factor ||
                    std::abs(prev.y() - pnt.y()) > size_.height() * scale_factor / filter_factor) {
                    continue;
                }
            }
            first = false;
            points << pnt;
            prev = pnt;
            path.addPolygon(points);
        }
    }

    path.closeSubpath();

    this->setPath(path);
    
    // 为区域添加炫彩渐变填充
    QLinearGradient gradient(0, 0, size_.width(), size_.height());
    gradient.setColorAt(0, QColor(102, 126, 234, 180));    // #667EEA with transparency
    gradient.setColorAt(0.25, QColor(118, 75, 162, 180));  // #764BA2 with transparency
    gradient.setColorAt(0.5, QColor(240, 147, 251, 180));  // #F093FB with transparency
    gradient.setColorAt(0.75, QColor(245, 87, 108, 180));  // #F5576C with transparency
    gradient.setColorAt(1, QColor(253, 132, 81, 180));     // #FD8451 with transparency
    
    QBrush brush(gradient);
    this->setBrush(brush);
    
    // 设置炫彩边框
    QPen pen;
    pen.setColor(QColor("#FF6B9D")); // 粉红色边框
    pen.setWidthF(2.5);
    pen.setCosmetic(true);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    this->setPen(pen);
    
    // 设置悬停效果
    this->setAcceptHoverEvents(true);
}
