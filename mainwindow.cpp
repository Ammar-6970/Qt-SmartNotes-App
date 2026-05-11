#include "mainwindow.h"
#include "ui_mainwindow.h"


#include <QListWidgetItem>
#include <qfiledevice.h>
#include <qjsonobject.h>
#include <QFile>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    //constructure begins

    ui->setupUi(this);


    this->setStyleSheet(
        "QMainWindow {"
        "    background-color: #1e1e1e;"
        "}"

        "QListWidget {"
        "    background-color: #252526;"
        "    color: white;"
        "    border: 1px solid #333;"
        "    font-size: 14px;"
        "}"

        "QListWidget::item:selected {"
        "    background-color: #3a3d41;"
        "}"

        "QTextEdit {"
        "    background-color: #1e1e1e;"
        "    color: white;"
        "    border: 1px solid #333;"
        "    font-size: 14px;"
        "    padding: 10px;"
        "}"

        "QPushButton {"
        "    background-color: #3c3c3c;"
        "    color: white;"
        "    border: none;"
        "    padding: 8px;"
        "    border-radius: 5px;"
        "}"

        "QPushButton:hover {"
        "    background-color: #505050;"
        "}"

        "QLineEdit {"
        "    background-color: #252526;"
        "    color: white;"
        "    border: 1px solid #333;"
        "    padding: 5px;"
        "    font-size: 14px;"
        "}"
        );

    noteManager.initializeDatabase();

    noteManager.loadNotes(); // to load previous data

    QMap<QString, QString> allNotes =
        noteManager.getAllNotes();

    for(auto it = allNotes.begin();
         it != allNotes.end();
         ++it)
    {
        ui->notesListWidget->addItem(it.key());
    }

    noteCounter = noteManager.getAllNotes().size();

    ui->noteTextEdit->setPlaceholderText("What you think just type here.....");


    connect(ui->addNoteButton, &QPushButton::clicked, this, [=]()
            {
                noteCounter++;

                QString noteName = "Note " + QString::number(noteCounter);

                ui->notesListWidget->addItem(noteName);
                noteManager.addNote(noteName);

                QListWidgetItem* newItem =
                    ui->notesListWidget->item(ui->notesListWidget->count() - 1);

                ui->notesListWidget->setCurrentItem(newItem);

                ui->noteTextEdit->clear();

                ui->noteTextEdit->setFocus();


            });

    connect(ui->deleteNoteButton, &QPushButton::clicked, this, [=]()
            {
                QListWidgetItem* item = ui->notesListWidget->currentItem();

        if(item)
        {
            QString noteName = item->text();

            noteManager.removeNote(noteName);

            delete item;

            ui->noteTextEdit->blockSignals(true);

            ui->noteTextEdit->clear();

            ui->noteTextEdit->blockSignals(false);
        }


            });

    connect(ui->notesListWidget, &QListWidget::itemClicked,
            this, [=](QListWidgetItem* item)
            {
        QString noteName = item->text();

        ui->noteTextEdit->setText(
            noteManager.getNoteContent(noteName)
            );

            });

    connect(ui->noteTextEdit, &QTextEdit::textChanged,
            this, [=]()
            {
                QListWidgetItem* currentItem = ui->notesListWidget->currentItem();

                if(currentItem)
                {
                    QString noteName = currentItem->text();

                    noteManager.setNoteContent(
                        noteName,
                        ui->noteTextEdit->toPlainText()
                        );
                }


            });

    //search operations

    connect(ui->searchLineEdit, &QLineEdit::textChanged,
            this, [=](const QString& text)
            {
                QListWidgetItem* firstVisibleItem = nullptr;

                for(int i = 0;
                     i < ui->notesListWidget->count();
                     ++i)
                {
                    QListWidgetItem* item =
                        ui->notesListWidget->item(i);

                    bool match =
                        item->text().contains(text,
                                              Qt::CaseInsensitive);

                    item->setHidden(!match);

                    if(match && firstVisibleItem == nullptr)
                    {
                        firstVisibleItem = item;
                    }
                }

                if(firstVisibleItem)
                {
                    ui->notesListWidget
                        ->setCurrentItem(firstVisibleItem);

                    QString noteName =
                        firstVisibleItem->text();

                    ui->noteTextEdit->blockSignals(true);

                    ui->noteTextEdit->setText(
                        noteManager.getNoteContent(noteName)
                        );

                    ui->noteTextEdit->blockSignals(false);
                }
                else
                {
                    ui->noteTextEdit->blockSignals(true);

                    ui->noteTextEdit->clear();

                    ui->noteTextEdit->blockSignals(false);
                }
            });
/*

    //styling

    QFile styleFile("darktheme.qss");

    if(styleFile.open(QFile::ReadOnly))
    {
        QString styleSheet =
            QLatin1String(styleFile.readAll());

        this->setStyleSheet(styleSheet);
    }

*/
}

MainWindow::~MainWindow()
{
    delete ui;
}



