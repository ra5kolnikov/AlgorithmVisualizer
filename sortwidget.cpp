#include "sortwidget.h"
#include <QPainter>
#include <QRandomGenerator>

void SortWidget::togglePause()
{
    if (timer.isActive()) {
        timer.stop();
        paused = true;
    } else {
        timer.start();
        paused = false;
    }
}

void SortWidget::setSpeed(int ms)
{
    timer.setInterval(ms);
}

SortWidget::SortWidget(QWidget *parent)
    : QWidget(parent), i(0), j(0)
{
    setMinimumSize(600, 300);

    connect(&timer, &QTimer::timeout, this, &SortWidget::step);
    generateArray();
}

void SortWidget::generateArray()
{
    array.clear();

    for (int k = 0; k < 50; ++k)
        array.append(QRandomGenerator::global()->bounded(10, 300));

    i = 0;
    j = 0;
    update();
}

void SortWidget::startSort()
{
    timer.start(50);
}

void SortWidget::reset()
{
    timer.stop();
    generateArray();
}

void SortWidget::step()
{
    int n = array.size();

    if (i >= n) {
        timer.stop();
        return;
    }

    if (j >= n - i - 1) {
        j = 0;
        i++;
        return;
    }

    if (array[j] > array[j + 1]) {
        std::swap(array[j], array[j + 1]);
    }

    j++;
    update();
}

void SortWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);

    int w = width();
    int h = height();

    if (array.isEmpty())
        return;

    double barWidth = double(w) / array.size();

    for (int k = 0; k < array.size(); ++k)
    {
        int value = array[k];
        int x = int(k * barWidth);
        int barHeight = value;

        // подсветка сравниваемых элементов
        if (k == j || k == j + 1)
            painter.setBrush(Qt::red);
        else
            painter.setBrush(Qt::blue);

        painter.drawRect(x, h - barHeight, int(barWidth - 2), barHeight);
    }
}