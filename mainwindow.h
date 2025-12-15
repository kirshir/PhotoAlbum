#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSplitter>
#include <QTreeWidget>
#include <QGridLayout>
#include <QScrollArea>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QMenuBar>
#include <QAction>
#include <QList>
#include <QComboBox>
#include <QKeyEvent>
#include <QEvent>
#include "user.h"
#include "photomanager.h"
#include "usermanager.h"
#include "searchstrategy.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(User* user, UserManager* userManager, PhotoManager* photoManager, QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onAlbumSelected(QTreeWidgetItem* item, int column);
    void onPhotoClicked(QLabel* label = nullptr);
    void onPhotoDoubleClicked(QLabel* label = nullptr);
    void onPhotoRightClicked(const QPoint& pos);
    void onCreateAlbumClicked();
    void onDeleteAlbumClicked();
    void onAddPhotoClicked();
    void onDeletePhotoClicked();
    void onFullscreenClicked();
    void onSearchClicked();
    void onSearchAllAlbumsClicked();
    void onImportAlbumClicked();
    void onExportAlbumClicked();
    void onSwitchUserClicked();

private:
    User* m_currentUser;
    UserManager* m_userManager;
    PhotoManager* m_photoManager;

    Album* m_currentAlbum;
    Photo* m_selectedPhoto;
    QVector<QString> m_openAlbumNames;

    // UI элементы
    QSplitter* m_mainSplitter;
    QTreeWidget* m_albumTree;
    QWidget* m_photoViewWidget;
    QGridLayout* m_photoGrid;
    QScrollArea* m_scrollArea;

    // Панель управления альбомами
    QWidget* m_albumPanel;
    QPushButton* m_createAlbumButton;
    QPushButton* m_deleteAlbumButton;

    // Панель поиска
    QWidget* m_searchPanel;
    QLineEdit* m_searchEdit;
    QComboBox* m_searchTypeCombo;
    QPushButton* m_searchButton;
    QPushButton* m_searchAllButton;

    // Панель управления фото
    QWidget* m_photoPanel;
    QPushButton* m_addPhotoButton;
    QPushButton* m_deletePhotoButton;
    QPushButton* m_fullscreenButton;

    // Меню
    QMenuBar* m_menuBar;
    QAction* m_importAction;
    QAction* m_exportAction;
    QAction* m_switchUserAction;

    void setupUI();
    void setupMenuBar();
    void setupAlbumPanel();
    void setupSearchPanel();
    void setupPhotoPanel();
    void populateAlbumTree();
    void displayPhotos(Album* album);
    void clearPhotoGrid();
    QWidget* createPhotoWidget(Photo* photo);

    SearchStrategy* getCurrentSearchStrategy() const;

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;
    void closeEvent(QCloseEvent* event) override;
};

#endif // MAINWINDOW_H
