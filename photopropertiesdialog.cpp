#include "photopropertiesdialog.h"
#include <QMessageBox>

PhotoPropertiesDialog::PhotoPropertiesDialog(Photo* photo, PhotoManager* photoManager, QWidget* parent)
    : QDialog(parent), m_photo(photo), m_photoManager(photoManager) {
    setupUI();
    populateTags();
}

PhotoPropertiesDialog::~PhotoPropertiesDialog() {}

void PhotoPropertiesDialog::onSaveClicked() {
    m_photo->setDescription(m_descriptionEdit->toPlainText());

    m_photo->setDateAdded(m_dateEdit->dateTime());

    m_photo->clearTags();

    for (int i = 0; i < m_tagsList->count(); ++i) {
        QListWidgetItem* item = m_tagsList->item(i);
        if (item->checkState() == Qt::Checked) {
            Tag* tag = m_photoManager->findTag(item->text());
            if (tag) {
                m_photo->addTag(tag);
            }
        }
    }

    accept();
}

void PhotoPropertiesDialog::onCancelClicked() {
    reject();
}

void PhotoPropertiesDialog::onAddTagClicked() {
    QString tagName = m_newTagEdit->text().trimmed();
    if (tagName.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите имя тега.");
        return;
    }

    for (int i = 0; i < m_tagsList->count(); ++i) {
        if (m_tagsList->item(i)->text() == tagName) {
            QMessageBox::warning(this, "Ошибка", "Такой тег уже существует.");
            return;
        }
    }

    m_photoManager->createTag(tagName);
\
    QListWidgetItem* item = new QListWidgetItem(tagName);
    item->setCheckState(Qt::Checked);
    m_tagsList->addItem(item);

    m_newTagEdit->clear();
}

void PhotoPropertiesDialog::onRemoveTagClicked() {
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

void PhotoPropertiesDialog::setupUI() {
    setWindowTitle("Свойства фотографии");
    setModal(true);
    setFixedSize(500, 600);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // Информация о файле
    QGroupBox* fileGroup = new QGroupBox("Файл");
    QVBoxLayout* fileLayout = new QVBoxLayout(fileGroup);

    m_fileNameLabel = new QLabel("Имя файла: " + m_photo->getFileName());
    fileLayout->addWidget(m_fileNameLabel);

    mainLayout->addWidget(fileGroup);

    // Описание
    QGroupBox* descGroup = new QGroupBox("Описание");
    QVBoxLayout* descLayout = new QVBoxLayout(descGroup);

    m_descriptionEdit = new QTextEdit();
    m_descriptionEdit->setPlainText(m_photo->getDescription());
    descLayout->addWidget(m_descriptionEdit);

    mainLayout->addWidget(descGroup);

    // Дата
    QGroupBox* dateGroup = new QGroupBox("Дата добавления");
    QVBoxLayout* dateLayout = new QVBoxLayout(dateGroup);

    m_dateEdit = new QDateEdit();
    m_dateEdit->setDateTime(m_photo->getDateAdded());
    dateLayout->addWidget(m_dateEdit);

    mainLayout->addWidget(dateGroup);

    // Теги
    QGroupBox* tagsGroup = new QGroupBox("Теги");
    QVBoxLayout* tagsLayout = new QVBoxLayout(tagsGroup);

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

    // Кнопки
    QHBoxLayout* buttonLayout = new QHBoxLayout();

    m_saveButton = new QPushButton("Сохранить");
    m_saveButton->setDefault(true);
    buttonLayout->addWidget(m_saveButton);

    m_cancelButton = new QPushButton("Отмена");
    buttonLayout->addWidget(m_cancelButton);

    mainLayout->addLayout(buttonLayout);

    // Подключаем сигналы
    connect(m_saveButton, &QPushButton::clicked, this, &PhotoPropertiesDialog::onSaveClicked);
    connect(m_cancelButton, &QPushButton::clicked, this, &PhotoPropertiesDialog::onCancelClicked);
    connect(m_addTagButton, &QPushButton::clicked, this, &PhotoPropertiesDialog::onAddTagClicked);
    connect(m_removeTagButton, &QPushButton::clicked, this, &PhotoPropertiesDialog::onRemoveTagClicked);
}

void PhotoPropertiesDialog::populateTags() {
    QVector<Tag*> allTags = m_photoManager->getAllTags();
    const QVector<Tag*>& photoTags = m_photo->getTags();

    for (Tag* tag : allTags) {
        QListWidgetItem* item = new QListWidgetItem(tag->getName());
        item->setCheckState(photoTags.contains(tag) ? Qt::Checked : Qt::Unchecked);
        m_tagsList->addItem(item);
    }
}
