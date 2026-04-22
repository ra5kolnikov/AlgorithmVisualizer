#include "mainwindow.h"
#include "sortwidget.h"

#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QSlider>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);

    sortWidget = new SortWidget(this);

    auto *startButton = new QPushButton("Start");
    auto *pauseButton = new QPushButton("Pause / Resume");
    auto *resetButton = new QPushButton("Reset");

    auto *sliderLabel = new QLabel("Speed");

    auto *slider = new QSlider(Qt::Horizontal);
    slider->setRange(1, 200);     // 1ms (fast) → 200ms (slow)
    slider->setValue(50);

    // START
    connect(startButton, &QPushButton::clicked,
            sortWidget, &SortWidget::startSort);

    // PAUSE / RESUME
    connect(pauseButton, &QPushButton::clicked,
            sortWidget, &SortWidget::togglePause);

    connect(resetButton, &QPushButton::clicked,
            sortWidget, &SortWidget::reset);

    // SPEED SLIDER
    connect(slider, &QSlider::valueChanged,
            sortWidget, &SortWidget::setSpeed);

    layout->addWidget(sortWidget);
    layout->addWidget(startButton);
    layout->addWidget(pauseButton);
    layout->addWidget(resetButton);
    layout->addWidget(sliderLabel);
    layout->addWidget(slider);

    setCentralWidget(central);
    resize(800, 500);
}

MainWindow::~MainWindow()
{
}