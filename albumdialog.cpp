#include "albumdialog.h"
#include <QMessageBox>

AlbumDialog::AlbumDialog(PhotoManager* photoManager, Album* album, QWidget* parent)
    : QDialog(parent), m_photoManager(photoManager), m_album(album),
      m_isNewAlbum(album == nullptr) {
    setupUI();
    populateTags();
}

AlbumDialog::~AlbumDialog() {}

Album* AlbumDialog::getAlbum() const {
    return m_album;
}

void AlbumDialog::onSaveClicked() {
    QString name = m_nameEdit->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите название альбома.");
        return;
    }

    if (m_isNewAlbum) {
        // Создаем новый альбом
            m_album = m_photoManager->createAlbum(name);
    } else {
        // Обновляем существующий альбом
        m_album->setName(name);
    }

    m_album->getTags().clear();

    for (int i = 0; i < m_tagsList->count(); ++i) {
        QListWidgetItem* item = m_tagsList->item(i);
        if (item->checkState() == Qt::Checked) {
            Tag* tag = m_photoManager->findTag(item->text());
            if (tag) {
                m_album->addTag(tag);
            }
        }
    }

    accept();
}

void AlbumDialog::onCancelClicked() {
    reject();
}

void AlbumDialog::onAddTagClicked() {
    QString tagName = m_newTagEdit->text().trimmed();
    if (tagName.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите имя тега.");
        return;
    }

    // Проверяем, есть ли уже такой тег
    for (int i = 0; i < m_tagsList->count(); ++i) {
        if (m_tagsList->item(i)->text() == tagName) {
            QMessageBox::warning(this, "Ошибка", "Такой тег уже существует.");
            return;
        }
    }

    m_photoManager->createTag(tagName);

    QListWidgetItem* item = new QListWidgetItem(tagName);
    item->setCheckState(Qt::Checked);
    m_tagsList->addItem(item);

    m_newTagEdit->clear();
}

void AlbumDialog::onRemoveTagClicked() {
    QListWidgetItem* currentItem = m_tagsList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "Информация", "Выберите тег для удаления.");
        return;
    }

    if (QMessageBox::question(this, "Подтверждение",
                             "Вы действительно хотите удалить тег '" + currentItem->text() + "'?") == QMessageBox::Yes) {
        delete m_tagsList->takeItem(m_tagsList->row(currentItem));
    }
}

void AlbumDialog::setupUI() {
    setWindowTitle(m_isNewAlbum ? "Создание альбома" : "Редактирование альбома");
    setModal(true);
    setFixedSize(500, 500);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    QGroupBox* nameGroup = new QGroupBox("Название");
    QVBoxLayout* nameLayout = new QVBoxLayout(nameGroup);

    m_nameEdit = new QLineEdit();
    if (m_album) {
        m_nameEdit->setText(m_album->getName());
    }
    nameLayout->addWidget(m_nameEdit);

    mainLayout->addWidget(nameGroup);


    QGroupBox* tagsGroup = new QGroupBox("Теги");
    QVBoxLayout* tagsLayout = new QVBoxLayout(tagsGroup);

    QLabel* tagHintLabel = new QLabel("Отмеченные теги будут автоматически добавлены ко всем фотографиям в альбоме");
    tagHintLabel->setWordWrap(true);
    tagHintLabel->setStyleSheet("color: #666; font-style: italic; margin-bottom: 5px;");
    tagsLayout->addWidget(tagHintLabel);

    m_tagsList = new QListWidget();
    m_tagsList->setMaximumHeight(150);
    tagsLayout->addWidget(m_tagsList);

    QHBoxLayout* tagButtonLayout = new QHBoxLayout();

    m_newTagEdit = new QLineEdit();
    m_newTagEdit->setPlaceholderText("Новый тег");
    m_newTagEdit->setFixedHeight(44);
    tagButtonLayout->addWidget(m_newTagEdit);

    m_addTagButton = new QPushButton("Добавить");
    tagButtonLayout->addWidget(m_addTagButton);

    m_removeTagButton = new QPushButton("Удалить");
    tagButtonLayout->addWidget(m_removeTagButton);

    tagsLayout->addLayout(tagButtonLayout);

    mainLayout->addWidget(tagsGroup);

    QHBoxLayout* buttonLayout = new QHBoxLayout();

    m_saveButton = new QPushButton("Сохранить");
    m_saveButton->setDefault(true);
    buttonLayout->addWidget(m_saveButton);

    m_cancelButton = new QPushButton("Отмена");
    buttonLayout->addWidget(m_cancelButton);

    mainLayout->addLayout(buttonLayout);

    connect(m_saveButton, &QPushButton::clicked, this, &AlbumDialog::onSaveClicked);
    connect(m_cancelButton, &QPushButton::clicked, this, &AlbumDialog::onCancelClicked);
    connect(m_addTagButton, &QPushButton::clicked, this, &AlbumDialog::onAddTagClicked);
    connect(m_removeTagButton, &QPushButton::clicked, this, &AlbumDialog::onRemoveTagClicked);
}

void AlbumDialog::populateTags() {
    QVector<Tag*> allTags = m_photoManager->getAllTags();
    QVector<Tag*> albumTags;

    if (m_album) {
        albumTags = m_album->getTags();
    }

    for (Tag* tag : allTags) {
        QListWidgetItem* item = new QListWidgetItem(tag->getName());
        item->setCheckState(albumTags.contains(tag) ? Qt::Checked : Qt::Unchecked);
        m_tagsList->addItem(item);
    }
}
