#ifndef SEARCHRESULTSDIALOG_H
#define SEARCHRESULTSDIALOG_H

#include <QDialog>
#include <QGridLayout>
#include <QScrollArea>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QKeyEvent>
#include "photo.h"

class SearchResultsDialog : public QDialog {
    Q_OBJECT

public:
    SearchResultsDialog(const QVector<Photo*>& photos, QWidget* parent = nullptr);
    ~SearchResultsDialog();

signals:
    void photoSelected(Photo* photo);

private slots:
    void onPhotoClicked(QLabel* label = nullptr);
    void onPhotoDoubleClicked(QLabel* label = nullptr);
    void onOpenClicked();
    void onCloseClicked();

private:
    QVector<Photo*> m_photos;
    Photo* m_selectedPhoto;

    QGridLayout* m_photoGrid;
    QScrollArea* m_scrollArea;
    QPushButton* m_openButton;
    QPushButton* m_closeButton;

    void setupUI();
    void displayPhotos();
    QWidget* createPhotoWidget(Photo* photo);

protected:
    void keyPressEvent(QKeyEvent* event) override;
    bool eventFilter(QObject* obj, QEvent* event) override;
};

#endif // SEARCHRESULTSDIALOG_H
