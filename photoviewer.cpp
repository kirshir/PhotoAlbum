#include "photoviewer.h"
#include <QKeyEvent>
#include <QApplication>
#include <QScreen>

PhotoViewer::PhotoViewer(const QVector<Photo*>& photos, int currentIndex, QWidget* parent)
    : QDialog(parent), m_photos(photos), m_currentIndex(currentIndex),
      m_descriptionEdit(nullptr), m_dateLabel(nullptr), m_tagsLabel(nullptr),
      m_infoDialog(nullptr), m_userZoomActive(false), m_zoomFactor(1.0) {
    setWindowFlags(Qt::Window | Qt::WindowMaximizeButtonHint | Qt::WindowCloseButtonHint);
    resize(1200, 900);
    setupUI();
}

PhotoViewer::~PhotoViewer() {}

void PhotoViewer::onPreviousClicked() {
    if (m_currentIndex > 0) {
        m_currentIndex--;
        resetZoom();
    }
}

void PhotoViewer::onNextClicked() {
    if (m_currentIndex < m_photos.size() - 1) {
        m_currentIndex++;
        resetZoom();
    }
}

void PhotoViewer::onZoomInClicked() {
    m_zoomFactor *= 1.2;
    if (m_zoomFactor > 5.0) m_zoomFactor = 5.0;
    m_userZoomActive = true;
    updateZoom();
}

void PhotoViewer::onZoomOutClicked() {
    m_zoomFactor /= 1.2;
    if (m_zoomFactor < 0.1) m_zoomFactor = 0.1;
    m_userZoomActive = true;
    updateZoom();
}

void PhotoViewer::onInfoClicked() {
    if (!m_infoDialog) {
        createInfoDialog();
    }

    if (m_infoDialog->isVisible()) {
        m_infoDialog->hide();
    } else {
        updateInfoDialog();
        m_infoDialog->show();
    }
}

void PhotoViewer::createInfoDialog() {
    m_infoDialog = new QDialog(this);
    m_infoDialog->setWindowTitle("Информация о фото");
    m_infoDialog->setFixedSize(300, 200);
    m_infoDialog->setModal(false);

    QVBoxLayout* layout = new QVBoxLayout(m_infoDialog);

    m_fileNameLabel = new QLabel();
    m_fileNameLabel->setWordWrap(true);

    m_descriptionEdit = new QTextEdit();
    m_descriptionEdit->setMaximumHeight(80);
    m_descriptionEdit->setReadOnly(true);

    m_dateLabel = new QLabel();
    m_tagsLabel = new QLabel();

    layout->addWidget(new QLabel("Название файла:"));
    layout->addWidget(m_fileNameLabel);
    layout->addWidget(new QLabel("Описание:"));
    layout->addWidget(m_descriptionEdit);
    layout->addWidget(m_dateLabel);
    layout->addWidget(m_tagsLabel);
}

void PhotoViewer::updateInfoDialog() {
    if (!m_infoDialog || m_currentIndex < 0 || m_currentIndex >= m_photos.size()) return;

    Photo* photo = m_photos[m_currentIndex];

    m_fileNameLabel->setText(photo->getDisplayFileName());
    m_descriptionEdit->setText(photo->getDescription());
    m_dateLabel->setText("Дата: " + photo->getDateAdded().toString("dd.MM.yyyy hh:mm"));

    QString tagsText = "Теги: ";
    const QVector<Tag*>& tags = photo->getTags();
    for (int i = 0; i < tags.size(); ++i) {
        tagsText += tags[i]->getName();
        if (i < tags.size() - 1) tagsText += ", ";
    }
    m_tagsLabel->setText(tagsText);
}

void PhotoViewer::resetZoom() {
    m_userZoomActive = false;
    displayCurrentPhoto();
}

void PhotoViewer::onCloseClicked() {
    if (m_infoDialog) {
        m_infoDialog->close();
    }
    accept();
}

void PhotoViewer::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // Панель инструментов
    QHBoxLayout* toolbarLayout = new QHBoxLayout();

    m_prevButton = new QPushButton("← Предыдущая");
    toolbarLayout->addWidget(m_prevButton);

    m_zoomOutButton = new QPushButton("−");
    m_zoomOutButton->setFixedWidth(40);
    toolbarLayout->addWidget(m_zoomOutButton);

    m_zoomSlider = new QSlider(Qt::Horizontal);
    m_zoomSlider->setRange(10, 500);
    m_zoomSlider->setValue(100);
    toolbarLayout->addWidget(m_zoomSlider);

    m_zoomInButton = new QPushButton("+");
    m_zoomInButton->setFixedWidth(40);
    toolbarLayout->addWidget(m_zoomInButton);

    m_nextButton = new QPushButton("Следующая →");
    toolbarLayout->addWidget(m_nextButton);

    toolbarLayout->addStretch();

    m_infoButton = new QPushButton("Информация");
    toolbarLayout->addWidget(m_infoButton);

    m_closeButton = new QPushButton("Закрыть");
    toolbarLayout->addWidget(m_closeButton);

    mainLayout->addLayout(toolbarLayout);

    m_scrollArea = new QScrollArea();
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setAlignment(Qt::AlignCenter);

    m_imageLabel = new QLabel();
    m_imageLabel->setAlignment(Qt::AlignCenter);
    m_scrollArea->setWidget(m_imageLabel);

    mainLayout->addWidget(m_scrollArea);


    connect(m_prevButton, &QPushButton::clicked, this, &PhotoViewer::onPreviousClicked);
    connect(m_nextButton, &QPushButton::clicked, this, &PhotoViewer::onNextClicked);
    connect(m_zoomInButton, &QPushButton::clicked, this, &PhotoViewer::onZoomInClicked);
    connect(m_zoomOutButton, &QPushButton::clicked, this, &PhotoViewer::onZoomOutClicked);
    connect(m_infoButton, &QPushButton::clicked, this, &PhotoViewer::onInfoClicked);
    connect(m_closeButton, &QPushButton::clicked, this, &PhotoViewer::onCloseClicked);
    connect(m_zoomSlider, &QSlider::valueChanged, [this](int value) {
        m_zoomFactor = value / 100.0;
        updateZoom();
    });

    setFocusPolicy(Qt::StrongFocus);
    m_imageLabel->setFocusPolicy(Qt::NoFocus);
}

void PhotoViewer::displayCurrentPhoto() {
    if (m_currentIndex < 0 || m_currentIndex >= m_photos.size()) {
        return;
    }

    Photo* photo = m_photos[m_currentIndex];
    QPixmap pixmap = photo->getFullImage();
    QSize imageSize = pixmap.size();

    if (!m_userZoomActive) {
        QSize viewportSize = m_scrollArea->viewport()->size();

        double scaleX = (double)viewportSize.width() / imageSize.width();
        double scaleY = (double)viewportSize.height() / imageSize.height();
        m_zoomFactor = qMin(scaleX, scaleY);

        if (m_zoomFactor > 1.0) m_zoomFactor = 1.0;
    }

    QSize scaledSize = imageSize * m_zoomFactor;
    QPixmap scaledPixmap = pixmap.scaled(scaledSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    m_imageLabel->setPixmap(scaledPixmap);

    if (m_infoDialog && m_infoDialog->isVisible()) {
        updateInfoDialog();
    }

    setWindowTitle("Фото " + QString::number(m_currentIndex + 1) + " из " + QString::number(m_photos.size()));

    updateNavigationButtons();
}

void PhotoViewer::updateNavigationButtons() {
    m_prevButton->setEnabled(m_currentIndex > 0);
    m_nextButton->setEnabled(m_currentIndex < m_photos.size() - 1);
}

void PhotoViewer::updateZoom() {
    m_zoomSlider->setValue(m_zoomFactor * 100);
    displayCurrentPhoto();
}

void PhotoViewer::keyPressEvent(QKeyEvent* event) {
    switch (event->key()) {
    case Qt::Key_Left:
        onPreviousClicked();
        break;
    case Qt::Key_Right:
        onNextClicked();
        break;
    case Qt::Key_Up:
        onZoomInClicked();
        break;
    case Qt::Key_Down:
        onZoomOutClicked();
        break;
    case Qt::Key_Space:
        onNextClicked();
        break;
    case Qt::Key_Escape:
        onCloseClicked();
        break;
    default:
        QDialog::keyPressEvent(event);
    }
}

void PhotoViewer::showEvent(QShowEvent* event) {
    QDialog::showEvent(event);
    displayCurrentPhoto();
}

