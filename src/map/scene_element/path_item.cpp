//
// Created by eric on 5/2/25.
//

#include "../scene_element/path_item.h"

#include <qfont.h>
#include <qpen.h>


PathItem::PathItem(long long f_node, long long t_node, const QGeoPath &path, const long long id) {
    setId(id);
    auto pen = QPen(Qt::black);
    QVector<qreal> pattern;
    pattern << 4.0 << 1.0;
    pen.setDashPattern(pattern);
    // 使用炫彩的青色和紫色渐变效果
    QLinearGradient gradient(0, 0, 100, 100);
    gradient.setColorAt(0, QColor("#667EEA"));  // 紫蓝色
    gradient.setColorAt(0.5, QColor("#764BA2")); // 紫色
    gradient.setColorAt(1, QColor("#F093FB"));   // 粉紫色
    pen.setBrush(gradient);
    pen.setColor(QColor("#667EEA"));
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    setZValue(1);
    pen.setWidthF(5.0);
    pen.setCosmetic(true);
    this->setPen(pen);


    QPainterPath painter;
    if (path.path().empty()) {
        qDebug() << "empty path";
        return;
    }
    QPointF pointF = QWebMercator::coordToMercator(path.path()[0]).toPointF();
    pointF.setX(pointF.x() * size_.width());
    pointF.setY(pointF.y() * size_.height());
    painter.moveTo(pointF);
    for (const auto &coord: path.path()) {
        QPointF p = QWebMercator::coordToMercator(coord).toPointF();
        p.setX(p.x() * size_.width());
        p.setY(p.y() * size_.height());
        painter.lineTo(p);
    }


    this->setPath(painter);
}

void PathItem::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    QGraphicsPathItem::mousePressEvent(event);
    emit wakeUp(id());
    event->accept();
}

void PathItem::setHighlight(bool hl) {
    QPen pen;
    if (hl) {
        // 高亮时使用炫彩的橙红渐变
        QLinearGradient gradient(0, 0, 100, 100);
        gradient.setColorAt(0, QColor("#F093FB"));  // 粉紫色
        gradient.setColorAt(0.5, QColor("#F5576C")); // 红色
        gradient.setColorAt(1, QColor("#FD8451"));   // 橙色
        pen.setBrush(gradient);
        pen.setColor(QColor("#FFD700")); // 金色边缘
        setZValue(2);
        pen.setWidthF(8);
        pen.setCapStyle(Qt::RoundCap);
        pen.setJoinStyle(Qt::RoundJoin);
        pen.setCosmetic(true);
        this->setPen(pen);
    } else {
        QVector<qreal> pattern;
        pattern << 4.0 << 1.0;
        pen.setDashPattern(pattern);
        // 使用炫彩的青色和紫色渐变效果
        QLinearGradient gradient(0, 0, 100, 100);
        gradient.setColorAt(0, QColor("#667EEA"));  // 紫蓝色
        gradient.setColorAt(0.5, QColor("#764BA2")); // 紫色
        gradient.setColorAt(1, QColor("#F093FB"));   // 粉紫色
        pen.setBrush(gradient);
        pen.setColor(QColor("#667EEA"));
        pen.setCapStyle(Qt::RoundCap);
        pen.setJoinStyle(Qt::RoundJoin);
        pen.setWidthF(5.0);
        pen.setCosmetic(true);
        this->setPen(pen);
    }
    this->setPen(pen);
}
