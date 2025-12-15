#ifndef PHOTOPROPERTIESDIALOG_H
#define PHOTOPROPERTIESDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QDateEdit>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include "photo.h"
#include "photomanager.h"

class PhotoPropertiesDialog : public QDialog {
    Q_OBJECT

public:
    PhotoPropertiesDialog(Photo* photo, PhotoManager* photoManager, QWidget* parent = nullptr);
    ~PhotoPropertiesDialog();

private slots:
    void onSaveClicked();
    void onCancelClicked();
    void onAddTagClicked();
    void onRemoveTagClicked();

private:
    Photo* m_photo;
    PhotoManager* m_photoManager;

    QLabel* m_fileNameLabel;
    QTextEdit* m_descriptionEdit;
    QDateEdit* m_dateEdit;
    QListWidget* m_tagsList;
    QLineEdit* m_newTagEdit;

    QPushButton* m_addTagButton;
    QPushButton* m_removeTagButton;
    QPushButton* m_saveButton;
    QPushButton* m_cancelButton;

    void setupUI();
    void populateTags();
};

#endif // PHOTOPROPERTIESDIALOG_H
