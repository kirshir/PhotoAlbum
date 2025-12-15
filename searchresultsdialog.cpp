#include "searchresultsdialog.h"
#include <QKeyEvent>
#include <QPainter>

SearchResultsDialog::SearchResultsDialog(const QVector<Photo*>& photos, QWidget* parent)
    : QDialog(parent), m_photos(photos), m_selectedPhoto(nullptr) {
    setupUI();
    displayPhotos();
}

SearchResultsDialog::~SearchResultsDialog() {}

void SearchResultsDialog::onPhotoClicked(QLabel* label) {
    if (!label) {
        label = qobject_cast<QLabel*>(sender());
    }
    if (!label) return;

    QVariant data = label->property("photo");
    Photo* photo = data.value<Photo*>();
    m_selectedPhoto = photo;

    QList<QLabel*> labels = findChildren<QLabel*>();
    for (QLabel* lbl : labels) {
        if (lbl->property("photo").isValid()) {
            lbl->setStyleSheet("border: 0px solid white;");
        }
    }

    label->setStyleSheet("border: 2px solid blue;");
}

void SearchResultsDialog::onOpenClicked() {
    if (m_selectedPhoto) {
        emit photoSelected(m_selectedPhoto);
        accept();
    } else {
        if (!m_photos.isEmpty()) {
            emit photoSelected(m_photos.first());
            accept();
        }
    }
}

void SearchResultsDialog::onPhotoDoubleClicked(QLabel* label) {
    if (!label) {
        label = qobject_cast<QLabel*>(sender());
    }
    if (!label) return;

    QVariant data = label->property("photo");
    Photo* photo = data.value<Photo*>();
    if (!photo) return;

    emit photoSelected(photo);
    accept();
}

void SearchResultsDialog::onCloseClicked() {
    reject();
}

void SearchResultsDialog::setupUI() {
    setWindowTitle("Результаты поиска - найдено " + QString::number(m_photos.size()) + " фото");
    setModal(true);
    resize(770, 600);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    m_scrollArea = new QScrollArea();
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QWidget* photoWidget = new QWidget();
    m_photoGrid = new QGridLayout(photoWidget);
    m_photoGrid->setSpacing(20);
    m_photoGrid->setContentsMargins(15, 15, 15, 15);

    m_scrollArea->setWidget(photoWidget);
    mainLayout->addWidget(m_scrollArea);

    QHBoxLayout* buttonLayout = new QHBoxLayout();

    m_openButton = new QPushButton("Открыть");
    m_openButton->setDefault(true);
    buttonLayout->addWidget(m_openButton);

    buttonLayout->addStretch();

    m_closeButton = new QPushButton("Закрыть");
    buttonLayout->addWidget(m_closeButton);

    mainLayout->addLayout(buttonLayout);

    connect(m_openButton, &QPushButton::clicked, this, &SearchResultsDialog::onOpenClicked);
    connect(m_closeButton, &QPushButton::clicked, this, &SearchResultsDialog::onCloseClicked);

    setFocusPolicy(Qt::StrongFocus);
}

void SearchResultsDialog::displayPhotos() {
    const int maxCols = 4;

    for (int i = 0; i < m_photos.size(); i++) {
        QWidget* photoWidget = createPhotoWidget(m_photos[i]);
        int row = i / maxCols;
        int col = i % maxCols;
        m_photoGrid->addWidget(photoWidget, row, col);
    }

    m_photoGrid->setAlignment(Qt::AlignTop | Qt::AlignLeft);
}

QWidget* SearchResultsDialog::createPhotoWidget(Photo* photo) {
    QWidget* widget = new QWidget();
    widget->setFixedSize(160, 190);
    QVBoxLayout* layout = new QVBoxLayout(widget);
    layout->setContentsMargins(1, 1, 1, 1);
    layout->setSpacing(3);

    QLabel* imageLabel = new QLabel();
    imageLabel->setFixedSize(158, 158);

    QPixmap pixmap = photo->getThumbnail(150);
    QPixmap scaledPixmap = pixmap.scaled(150, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    QPixmap background(150, 150);
    background.fill(Qt::transparent);

    QPainter painter(&background);
    int x = (150 - scaledPixmap.width()) / 2;
    int y = (150 - scaledPixmap.height()) / 2;
    painter.drawPixmap(x, y, scaledPixmap);

    imageLabel->setPixmap(background);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setProperty("photo", QVariant::fromValue(photo));
    imageLabel->setToolTip("Правый клик — свойства/удаление");

    QLabel* nameLabel = new QLabel(photo->getDisplayFileName());
    nameLabel->setAlignment(Qt::AlignCenter);
    nameLabel->setWordWrap(true);
    nameLabel->setMaximumWidth(155);
    nameLabel->setStyleSheet("font-size: 10px;");

    layout->addWidget(imageLabel);
    layout->addWidget(nameLabel);

    imageLabel->installEventFilter(this);
    imageLabel->setContextMenuPolicy(Qt::CustomContextMenu);
    imageLabel->setMouseTracking(true);

    return widget;
}

bool SearchResultsDialog::eventFilter(QObject* obj, QEvent* event) {
    QLabel* label = qobject_cast<QLabel*>(obj);
    if (label && label->property("photo").isValid()) {
        if (event->type() == QEvent::MouseButtonDblClick) {
            QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::LeftButton) {
                onPhotoDoubleClicked(label);
                return true;
            }
        } else if (event->type() == QEvent::MouseButtonPress) {
            QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::LeftButton) {
                onPhotoClicked(label);
            }
        }
    }
    return QDialog::eventFilter(obj, event);
}

void SearchResultsDialog::keyPressEvent(QKeyEvent* event) {
    switch (event->key()) {
    case Qt::Key_Return:
    case Qt::Key_Enter:
        onOpenClicked();
        break;
    case Qt::Key_Escape:
        onCloseClicked();
        break;
    default:
        QDialog::keyPressEvent(event);
    }
}
