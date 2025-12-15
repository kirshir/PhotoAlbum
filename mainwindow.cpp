#include "mainwindow.h"
#include "albumdialog.h"
#include "photopropertiesdialog.h"
#include "searchresultsdialog.h"
#include "photoviewer.h"
#include "tagsearchstrategy.h"
#include "datesearchstrategy.h"
#include "descriptionsearchstrategy.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QContextMenuEvent>
#include <QMenu>
#include <QAction>
#include <QApplication>
#include <QMouseEvent>
#include <QPainter>

MainWindow::MainWindow(User* user, UserManager* userManager, PhotoManager* photoManager, QWidget* parent)
    : QMainWindow(parent), m_currentUser(user), m_userManager(userManager), m_photoManager(photoManager),
      m_currentAlbum(nullptr), m_selectedPhoto(nullptr) {
    m_openAlbumNames = m_userManager->loadUserAlbumsState(user);

    setupUI();
    populateAlbumTree();

    if (!m_openAlbumNames.isEmpty()) {
        for (Album* album : m_currentUser->getAlbums()) {
            if (album->getName() == m_openAlbumNames.first()) {
                m_currentAlbum = album;
                displayPhotos(m_currentAlbum);
                break;
            }
        }
    }
}

MainWindow::~MainWindow() {
    QVector<Album*> openAlbums;
    for (const QString& albumName : m_openAlbumNames) {
        for (Album* album : m_currentUser->getAlbums()) {
            if (album->getName() == albumName) {
                openAlbums.append(album);
                break;
            }
        }
    }
    m_userManager->saveUserAlbumsState(m_currentUser, openAlbums);
}

void MainWindow::onAlbumSelected(QTreeWidgetItem* item, int /*column*/) {
    if (!item) return;

    QVariant data = item->data(0, Qt::UserRole);
    Album* album = data.value<Album*>();
    m_currentAlbum = album;

    if (!m_openAlbumNames.contains(album->getName())) {
        m_openAlbumNames.append(album->getName());
    }

    displayPhotos(album);
}

void MainWindow::onPhotoClicked(QLabel* label) {
    if (!label) {
        label = qobject_cast<QLabel*>(sender());
    }
    if (!label) return;
\
    QVariant data = label->property("photo");
    Photo* photo = data.value<Photo*>();
    m_selectedPhoto = photo;

    QList<QLabel*> labels = m_photoGrid->parentWidget()->findChildren<QLabel*>();
    for (QLabel* lbl : labels) {
        if (lbl->property("photo").isValid()) {
            lbl->setStyleSheet("border: 0px solid white;");
        }
    }

    label->setStyleSheet("border: 2px solid blue;");
}

void MainWindow::onPhotoDoubleClicked(QLabel* label) {
    if (!label) {
        label = qobject_cast<QLabel*>(sender());
    }
    if (!label) return;

    QVariant data = label->property("photo");
    Photo* photo = data.value<Photo*>();
    if (!photo) return;

    QVector<Photo*> photos = m_currentAlbum ? m_currentAlbum->getAllPhotos() : QVector<Photo*>();
    int currentIndex = photos.indexOf(photo);

    PhotoViewer viewer(photos, currentIndex, this);
    viewer.exec();
}

void MainWindow::onPhotoRightClicked(const QPoint& pos) {
    QLabel* label = qobject_cast<QLabel*>(sender());
    if (!label) return;

    QVariant data = label->property("photo");
    Photo* photo = data.value<Photo*>();
    if (!photo) return;

    m_selectedPhoto = photo;

    QMenu menu(this);
    QAction* propertiesAction = menu.addAction("Свойства");
    QAction* deleteAction = menu.addAction("Удалить");

    QAction* selectedAction = menu.exec(label->mapToGlobal(pos));
    if (selectedAction == propertiesAction) {
        PhotoPropertiesDialog dialog(photo, m_photoManager, this);
        dialog.exec();
        if (m_currentAlbum) {
            displayPhotos(m_currentAlbum);
        }
    } else if (selectedAction == deleteAction) {
        if (QMessageBox::question(this, "Подтверждение",
                                 "Вы действительно хотите удалить эту фотографию?") == QMessageBox::Yes) {
            m_photoManager->deletePhoto(photo);
            if (m_currentAlbum) {
                displayPhotos(m_currentAlbum);
            }
        }
    }
}

void MainWindow::onCreateAlbumClicked() {
    AlbumDialog dialog(m_photoManager, nullptr, this);
    if (dialog.exec() == QDialog::Accepted) {
        Album* newAlbum = dialog.getAlbum();
        if (newAlbum) {
            m_currentUser->addAlbum(newAlbum);
            populateAlbumTree();
        }
    }
}

void MainWindow::onDeleteAlbumClicked() {
    if (!m_currentAlbum) {
        QMessageBox::information(this, "Информация", "Выберите альбом для удаления.");
        return;
    }

    if (QMessageBox::question(this, "Подтверждение",
                             "Вы действительно хотите удалить альбом '" + m_currentAlbum->getName() + "'?") == QMessageBox::Yes) {
        QVector<Album*> openAlbums;
        for (const QString& albumName : m_openAlbumNames) {
            if (albumName != m_currentAlbum->getName()) {
                for (Album* album : m_currentUser->getAlbums()) {
                    if (album->getName() == albumName) {
                        openAlbums.append(album);
                        break;
                    }
                }
            }
        }
        m_userManager->saveUserAlbumsState(m_currentUser, openAlbums);

        m_openAlbumNames.removeAll(m_currentAlbum->getName());
        m_currentUser->removeAlbum(m_currentAlbum);
        m_photoManager->deleteAlbum(m_currentAlbum);
        m_currentAlbum = nullptr;
        populateAlbumTree();
        clearPhotoGrid();
    }
}

void MainWindow::onAddPhotoClicked() {
    if (!m_currentAlbum) {
        QMessageBox::information(this, "Информация", "Выберите альбом для добавления фотографий.");
        return;
    }

    QStringList fileNames = QFileDialog::getOpenFileNames(this, "Выберите фотографии",
                                                         "", "Изображения (*.png *.jpg *.jpeg *.bmp *.gif)");
    for (const QString& fileName : fileNames) {
        Photo* photo = m_photoManager->loadPhoto(fileName);
        if (photo) {
            m_currentAlbum->addPhoto(photo);
        }
    }

    displayPhotos(m_currentAlbum);
    populateAlbumTree();
}

void MainWindow::onDeletePhotoClicked() {
    if (!m_selectedPhoto) {
        QMessageBox::information(this, "Информация", "Выберите фотографию для удаления.");
        return;
    }

    if (QMessageBox::question(this, "Подтверждение",
                             "Вы действительно хотите удалить эту фотографию?") == QMessageBox::Yes) {
        m_photoManager->deletePhoto(m_selectedPhoto);
        m_selectedPhoto = nullptr;
        if (m_currentAlbum) {
            displayPhotos(m_currentAlbum);
            populateAlbumTree();
        }
    }
}

void MainWindow::onFullscreenClicked() {
    if (!m_currentAlbum || m_currentAlbum->getPhotos().isEmpty()) {
        QMessageBox::information(this, "Информация", "Нет фотографий для просмотра.");
        return;
    }

    QVector<Photo*> photos = m_currentAlbum->getAllPhotos();
    int currentIndex = 0;

    if (m_selectedPhoto) {
        currentIndex = photos.indexOf(m_selectedPhoto);
        if (currentIndex == -1) currentIndex = 0;
    }

    PhotoViewer viewer(photos, currentIndex, this);
    viewer.exec();
}

void MainWindow::onSearchClicked() {
    QString query = m_searchEdit->text().trimmed();
    if (query.isEmpty()) {
        QMessageBox::information(this, "Информация", "Введите текст для поиска.");
        return;
    }

    if (!m_currentAlbum) {
        QMessageBox::information(this, "Информация", "Выберите альбом для поиска.");
        return;
    }

    QVector<Album*> searchAlbums = {m_currentAlbum};
    SearchStrategy* strategy = getCurrentSearchStrategy();
    QVector<Photo*> results = m_photoManager->searchPhotos(searchAlbums, query, strategy);

    if (results.isEmpty()) {
        QMessageBox::information(this, "Результаты поиска", "Фотографии не найдены в альбоме '" + m_currentAlbum->getName() + "'.");
        return;
    }

    SearchResultsDialog dialog(results, this);
    dialog.setWindowTitle("Результаты поиска в альбоме '" + m_currentAlbum->getName() + "' - найдено " + QString::number(results.size()) + " фото");
    connect(&dialog, &SearchResultsDialog::photoSelected, [this](Photo* photo) {
        // Открываем фото на полный экран
        QVector<Photo*> photos = {photo};
        PhotoViewer viewer(photos, 0, this);
        viewer.exec();
    });
    dialog.exec();
}

void MainWindow::onSearchAllAlbumsClicked() {
    QString query = m_searchEdit->text().trimmed();
    if (query.isEmpty()) {
        QMessageBox::information(this, "Информация", "Введите текст для поиска.");
        return;
    }

    QVector<Album*> searchAlbums = m_currentUser->getAlbums();
    SearchStrategy* strategy = getCurrentSearchStrategy();
    QVector<Photo*> results = m_photoManager->searchPhotos(searchAlbums, query, strategy);

    if (results.isEmpty()) {
        QMessageBox::information(this, "Результаты поиска", "Фотографии не найдены во всех альбомах.");
        return;
    }

    SearchResultsDialog dialog(results, this);
    dialog.setWindowTitle("Результаты поиска во всех альбомах - найдено " + QString::number(results.size()) + " фото");
    connect(&dialog, &SearchResultsDialog::photoSelected, [this](Photo* photo) {
        // Открываем фото на полный экран
        QVector<Photo*> photos = {photo};
        PhotoViewer viewer(photos, 0, this);
        viewer.exec();
    });
    dialog.exec();
}

void MainWindow::onImportAlbumClicked() {
    QString fileName = QFileDialog::getOpenFileName(this, "Импорт альбома", "", "JSON файлы (*.json)");
    if (fileName.isEmpty()) return;

    Album* importedAlbum = m_photoManager->importAlbum(fileName);
    if (importedAlbum) {
        m_currentUser->addAlbum(importedAlbum);
        populateAlbumTree();
        QMessageBox::information(this, "Успех", "Альбом успешно импортирован.");
    } else {
        QMessageBox::warning(this, "Ошибка", "Не удалось импортировать альбом.");
    }
}

void MainWindow::onExportAlbumClicked() {
    if (!m_currentAlbum) {
        QMessageBox::information(this, "Информация", "Выберите альбом для экспорта.");
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(this, "Экспорт альбома",
                                                   m_currentAlbum->getName() + ".json", "JSON файлы (*.json)");
    if (fileName.isEmpty()) return;

    if (m_photoManager->exportAlbum(m_currentAlbum, fileName)) {
        QMessageBox::information(this, "Успех", "Альбом успешно экспортирован.");
    } else {
        QMessageBox::warning(this, "Ошибка", "Не удалось экспортировать альбом.");
    }
}

void MainWindow::onSwitchUserClicked() {
    m_userManager->saveAppState();

    QApplication::exit(0);
}

void MainWindow::setupUI() {
    setWindowTitle("Фотоальбом - " + m_currentUser->getUsername());
    resize(1200, 800);
\
    QWidget* centralWidget = new QWidget();
    setCentralWidget(centralWidget);
\
    m_mainSplitter = new QSplitter(Qt::Horizontal, centralWidget);

    setupAlbumPanel();
    m_mainSplitter->addWidget(m_albumPanel);
    m_mainSplitter->setStretchFactor(0, 1);

    setupPhotoPanel();
    m_mainSplitter->addWidget(m_photoViewWidget);
    m_mainSplitter->setStretchFactor(1, 4);

    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->addWidget(m_mainSplitter);

    setupMenuBar();
}

void MainWindow::setupMenuBar() {
    m_menuBar = new QMenuBar(this);
    setMenuBar(m_menuBar);

    QMenu* fileMenu = m_menuBar->addMenu("Файл");
    m_importAction = fileMenu->addAction("Импорт альбома");
    m_exportAction = fileMenu->addAction("Экспорт альбома");
    fileMenu->addSeparator();
    m_switchUserAction = fileMenu->addAction("Сменить пользователя");

    connect(m_importAction, &QAction::triggered, this, &MainWindow::onImportAlbumClicked);
    connect(m_exportAction, &QAction::triggered, this, &MainWindow::onExportAlbumClicked);
    connect(m_switchUserAction, &QAction::triggered, this, &MainWindow::onSwitchUserClicked);
}

void MainWindow::setupAlbumPanel() {
    m_albumPanel = new QWidget();
    m_albumPanel->setMinimumWidth(250);
    m_albumPanel->setMaximumWidth(300);
    QVBoxLayout* layout = new QVBoxLayout(m_albumPanel);

    m_albumTree = new QTreeWidget();
    m_albumTree->setHeaderLabel("Альбомы");
    layout->addWidget(m_albumTree);

    QHBoxLayout* albumButtonLayout = new QHBoxLayout();
    m_createAlbumButton = new QPushButton("Создать");
    m_deleteAlbumButton = new QPushButton("Удалить");
    albumButtonLayout->addWidget(m_createAlbumButton);
    albumButtonLayout->addWidget(m_deleteAlbumButton);
    layout->addLayout(albumButtonLayout);

    setupSearchPanel();
    layout->addWidget(m_searchPanel);

    connect(m_albumTree, &QTreeWidget::itemClicked, this, &MainWindow::onAlbumSelected);
    connect(m_createAlbumButton, &QPushButton::clicked, this, &MainWindow::onCreateAlbumClicked);
    connect(m_deleteAlbumButton, &QPushButton::clicked, this, &MainWindow::onDeleteAlbumClicked);
}

void MainWindow::setupSearchPanel() {
    m_searchPanel = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(m_searchPanel);

    layout->addWidget(new QLabel("Поиск:"));

    m_searchEdit = new QLineEdit();
    layout->addWidget(m_searchEdit);

    m_searchTypeCombo = new QComboBox();
    m_searchTypeCombo->addItem("По описанию", 0);
    m_searchTypeCombo->addItem("По тегам", 1);
    m_searchTypeCombo->addItem("По дате", 2);
    layout->addWidget(m_searchTypeCombo);

    QHBoxLayout* searchButtonLayout = new QHBoxLayout();

    m_searchButton = new QPushButton("Поиск");
    m_searchButton->setToolTip("Поиск в выделенном альбоме");
    searchButtonLayout->addWidget(m_searchButton);

    m_searchAllButton = new QPushButton("Поиск везде");
    m_searchAllButton->setToolTip("Поиск во всех альбомах");
    
    searchButtonLayout->addWidget(m_searchAllButton);

    layout->addLayout(searchButtonLayout);

    connect(m_searchButton, &QPushButton::clicked, this, &MainWindow::onSearchClicked);
    connect(m_searchAllButton, &QPushButton::clicked, this, &MainWindow::onSearchAllAlbumsClicked);
}

void MainWindow::setupPhotoPanel() {
    m_photoViewWidget = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(m_photoViewWidget);
\
    QHBoxLayout* photoButtonLayout = new QHBoxLayout();
    m_addPhotoButton = new QPushButton("Добавить фото");
    m_deletePhotoButton = new QPushButton("Удалить фото");
    m_fullscreenButton = new QPushButton("Полный экран");
    photoButtonLayout->addWidget(m_addPhotoButton);
    photoButtonLayout->addWidget(m_fullscreenButton);
    photoButtonLayout->addStretch();
    photoButtonLayout->addWidget(m_deletePhotoButton);
    layout->addLayout(photoButtonLayout);

    m_scrollArea = new QScrollArea();
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QWidget* photoWidget = new QWidget();
    m_photoGrid = new QGridLayout(photoWidget);
    m_photoGrid->setSpacing(35);
    m_photoGrid->setContentsMargins(20, 20, 20, 20);

    m_scrollArea->setWidget(photoWidget);
    layout->addWidget(m_scrollArea);

    connect(m_addPhotoButton, &QPushButton::clicked, this, &MainWindow::onAddPhotoClicked);
    connect(m_deletePhotoButton, &QPushButton::clicked, this, &MainWindow::onDeletePhotoClicked);
    connect(m_fullscreenButton, &QPushButton::clicked, this, &MainWindow::onFullscreenClicked);
}

void MainWindow::populateAlbumTree() {
    m_albumTree->clear();

    QVector<Album*> albums = m_currentUser->getAlbums();
    for (Album* album : albums) {
        QTreeWidgetItem* item = new QTreeWidgetItem();
        item->setText(0, album->getName() + " (" + QString::number(album->getPhotoCount()) + ")");
        item->setData(0, Qt::UserRole, QVariant::fromValue(album));
        m_albumTree->addTopLevelItem(item);

    }
}

void MainWindow::displayPhotos(Album* album) {
    clearPhotoGrid();

    if (!album) return;

    QVector<Photo*> photos = album->getAllPhotos();
    const int maxCols = 8;

    for (int i = 0; i < photos.size(); i++) {
        QWidget* photoWidget = createPhotoWidget(photos[i]);
        int row = i / maxCols;
        int col = i % maxCols;
        m_photoGrid->addWidget(photoWidget, row, col);
    }

    m_photoGrid->setAlignment(Qt::AlignTop | Qt::AlignLeft);
}

void MainWindow::clearPhotoGrid() {
    QLayoutItem* item;
    while ((item = m_photoGrid->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
    m_selectedPhoto = nullptr;
}

QWidget* MainWindow::createPhotoWidget(Photo* photo) {
    QWidget* widget = new QWidget();
    widget->setFixedSize(165, 165);
    QVBoxLayout* layout = new QVBoxLayout(widget);
    layout->setContentsMargins(1, 1, 1, 1);
    layout->setSpacing(0);

    QLabel* imageLabel = new QLabel();
    imageLabel->setFixedSize(162, 162);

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

    layout->addWidget(imageLabel);

    imageLabel->installEventFilter(this);
    imageLabel->setContextMenuPolicy(Qt::CustomContextMenu);
    imageLabel->setMouseTracking(true);

    connect(imageLabel, &QLabel::customContextMenuRequested, this, &MainWindow::onPhotoRightClicked);

    return widget;
}


bool MainWindow::eventFilter(QObject* obj, QEvent* event) {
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
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::closeEvent(QCloseEvent* event) {
    m_userManager->saveAppState();

    QMainWindow::closeEvent(event);
}

SearchStrategy* MainWindow::getCurrentSearchStrategy() const {
    int index = m_searchTypeCombo->currentIndex();
    switch (index) {
    case 0: return new DescriptionSearchStrategy();
    case 1: return new TagSearchStrategy();
    case 2: return new DateSearchStrategy();
    default: return new DescriptionSearchStrategy();
    }
}
