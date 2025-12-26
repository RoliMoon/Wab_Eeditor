#ifndef MAINWEWINDOW_H
#define MAINWEWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QFont>
#include <QMenu>
#include <QMenuBar>
#include <QGridLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QtWebEngineWidgets/QWebEngineView>

class MainWEWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWEWindow(QWidget *parent = nullptr);
    ~MainWEWindow();

private slots:
    void file_create();
    void file_open();
    void file_saive();
    void file_saive_as();

private:
    QFont* default_font;
    QMenu* file_menu;
    QMenu* edit_menu;
    QMenuBar* menu_bar;
    QGridLayout* WEW_layout;
    QLabel* text_edit_label;
    QPlainTextEdit* source_text_edit;
    QLabel* web_view_label;
    QWebEngineView* web_view;
};
#endif // MAINWEWINDOW_H
