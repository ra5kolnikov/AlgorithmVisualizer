#ifndef SORTWIDGET_H
#define SORTWIDGET_H

#include <QWidget>
#include <QVector>
#include <QTimer>

class SortWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SortWidget(QWidget *parent = nullptr);

    void startSort();
    void reset();
    void togglePause();
    void setSpeed(int ms);

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void step();

private:
    QVector<int> array;

    int i;
    int j;

    QTimer timer;

    void generateArray();
    bool paused = false;
};

#endif // SORTWIDGET_H