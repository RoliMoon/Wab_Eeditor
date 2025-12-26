#include <QFile>
#include <QFileDialog>

#include "mainwewindow.h"

MainWEWindow::MainWEWindow(QWidget *parent)
    : QMainWindow(parent) {
    WEW_layout = new QGridLayout;
    text_edit_label = new QLabel;
    source_text_edit = new QPlainTextEdit;
    web_view_label = new QLabel;
    web_view = new QWebEngineView;

  // Font settings
    default_font = new QFont;
    default_font->setFamily("System");
    default_font->setPointSize(12);

  // Menu bar initialising
    menu_bar = menuBar();

  // Menu parteetions
    file_menu = menu_bar->addMenu("File");
  // File menu parteetion
    QAction *create_action = file_menu->addAction("Create");
    QAction *open_action = file_menu->addAction("Open");
    QAction *saive_action = file_menu->addAction("Saive");
    QAction *saive_as_action = file_menu->addAction("Saive as");

    edit_menu = menu_bar->addMenu("Eedit");
  // Eedit menu parteetion
    QAction *cut_text = edit_menu->addAction("Cut");
    QAction *copie_text = edit_menu->addAction("Copie");
    QAction *paste_text = edit_menu->addAction("Paste");

  // Adding widgets
    WEW_layout->addWidget(text_edit_label, 0, 0);
    WEW_layout->addWidget(source_text_edit, 1, 0);
    WEW_layout->addWidget(web_view_label, 0, 1);
    WEW_layout->addWidget(web_view, 1, 1);
    WEW_layout->setColumnStretch(0, 1);
    WEW_layout->setColumnStretch(1, 1);

    QWidget* central_widget = new QWidget;
    central_widget->setLayout(WEW_layout);
    setCentralWidget(central_widget);

  // Poseetioning o widgets
    text_edit_label->setText("Soorce text eedit");
    text_edit_label->setFont(*default_font);
    //text_edit_label->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    source_text_edit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    web_view_label->setText("Уab view");
    web_view_label->setFont(*default_font);
    //web_view_label->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    web_view->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    connect(source_text_edit, &QPlainTextEdit::textChanged, this, [this]() {
        web_view->setHtml(source_text_edit->toPlainText());
    });

  // Connectin signals an slots
    connect(create_action, &QAction::triggered, this, &MainWEWindow::file_create);
    connect(open_action, &QAction::triggered, this, &MainWEWindow::file_open);
    connect(saive_action, &QAction::triggered, this, &MainWEWindow::file_saive);
    connect(saive_as_action, &QAction::triggered, this, &MainWEWindow::file_saive_as);
    connect(cut_text, &QAction::triggered, source_text_edit, &QPlainTextEdit::cut);
    connect(copie_text, &QAction::triggered, source_text_edit, &QPlainTextEdit::copy);
    connect(paste_text, &QAction::triggered, source_text_edit, &QPlainTextEdit::paste);
}

MainWEWindow::~MainWEWindow() {

}

void MainWEWindow::file_create() {
    source_text_edit->clear();
    setWindowTitle("New Wab-page - Wab Eeditor");
}

void MainWEWindow::file_open() {
    QString file_path = QFileDialog::getOpenFileName(this, "Open html", "", "Wab-pages (*.html)");
    if (!file_path.isEmpty()) {
        QFile file(file_path);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            source_text_edit->setPlainText(file.readAll());
            file.close();

            web_view->setUrl(QUrl::fromLocalFile(file_path));
        }
    }
}

void MainWEWindow::file_saive() {
    QString file_path = QFileDialog::getSaveFileName(this, "Saive html", "", "Wab-pages (*.html)");
    if (!file_path.isEmpty()) {
        QFile file(file_path);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            file.write(source_text_edit->toPlainText().toUtf8());
            file.close();
        }
    }
}

void MainWEWindow::file_saive_as() {
    QString file_path = QFileDialog::getSaveFileName(this, "Saive html", "", "Wab-pages (*.html)");
    if (!file_path.isEmpty()) {
        QFile file(file_path);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QFile file(file_path);
            file.write(source_text_edit->toPlainText().toUtf8());
            file.close();
        }
    }
}
