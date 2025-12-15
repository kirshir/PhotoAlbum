#ifndef ALBUMDIALOG_H
#define ALBUMDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QRadioButton>
#include "album.h"
#include "photomanager.h"

class AlbumDialog : public QDialog {
    Q_OBJECT

public:
    AlbumDialog(PhotoManager* photoManager, Album* album = nullptr, QWidget* parent = nullptr);
    ~AlbumDialog();

    Album* getAlbum() const;

private slots:
    void onSaveClicked();
    void onCancelClicked();
    void onAddTagClicked();
    void onRemoveTagClicked();

private:
    PhotoManager* m_photoManager;
    Album* m_album;
    bool m_isNewAlbum;

    QLineEdit* m_nameEdit;
    QListWidget* m_tagsList;
    QLineEdit* m_newTagEdit;

    QPushButton* m_addTagButton;
    QPushButton* m_removeTagButton;
    QPushButton* m_saveButton;
    QPushButton* m_cancelButton;

    void setupUI();
    void populateTags();
};

#endif // ALBUMDIALOG_H
