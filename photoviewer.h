#ifndef PHOTOVIEWER_H
#define PHOTOVIEWER_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QTextEdit>
#include <QSlider>
#include <QKeyEvent>
#include <QWheelEvent>
#include <QDialog>
#include "photo.h"
#include "album.h"

class PhotoViewer : public QDialog {
    Q_OBJECT

public:
    PhotoViewer(const QVector<Photo*>& photos, int currentIndex, QWidget* parent = nullptr);
    ~PhotoViewer();

private slots:
    void onPreviousClicked();
    void onNextClicked();
    void onZoomInClicked();
    void onZoomOutClicked();
    void onInfoClicked();
    void onCloseClicked();

private:
    void createInfoDialog();
    void updateInfoDialog();
    void resetZoom();

private:
    QVector<Photo*> m_photos;
    int m_currentIndex;

    QLabel* m_imageLabel;
    QScrollArea* m_scrollArea;
    QLabel* m_fileNameLabel;
    QTextEdit* m_descriptionEdit;
    QLabel* m_dateLabel;
    QLabel* m_tagsLabel;
    QDialog* m_infoDialog;
    bool m_userZoomActive;

    QPushButton* m_prevButton;
    QPushButton* m_nextButton;
    QPushButton* m_zoomInButton;
    QPushButton* m_zoomOutButton;
    QPushButton* m_infoButton;
    QPushButton* m_closeButton;

    QSlider* m_zoomSlider;
    double m_zoomFactor;

    void setupUI();
    void displayCurrentPhoto();
    void updateNavigationButtons();
    void updateZoom();

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void showEvent(QShowEvent* event) override;
};

#endif // PHOTOVIEWER_H
