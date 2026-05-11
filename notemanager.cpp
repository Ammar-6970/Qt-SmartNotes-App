#include "NoteManager.h"

#include <QSqlError>
#include <QDebug>

NoteManager::NoteManager()
{

}


void NoteManager::initializeDatabase()
{
    db = QSqlDatabase::addDatabase("QSQLITE");

    db.setDatabaseName("notes.db");

    if(db.open())
    {
        qDebug() << "Database opened successfully";

        QSqlQuery query;

        QString createTable =
            "CREATE TABLE IF NOT EXISTS notes ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "title TEXT UNIQUE,"
            "content TEXT"
            ");";

        if(query.exec(createTable))
        {
            qDebug() << "Table created successfully";
        }
        else
        {
            qDebug() << "Table creation failed";
            qDebug() << query.lastError().text();
        }
    }
    else
    {
        qDebug() << "Database failed to open";
        qDebug() << db.lastError().text();
    }
}


void NoteManager::addNote(const QString& title)
{
    notes[title] = "";

    QSqlQuery query;

    query.prepare(
        "INSERT INTO notes (title, content) "
        "VALUES (:title, :content)"
        );

    query.bindValue(":title", title);
    query.bindValue(":content", "");

    if(!query.exec())
    {
        qDebug() << "Add note failed";
        qDebug() << query.lastError().text();
    }
}

void NoteManager::removeNote(const QString& title)
{
    notes.remove(title);

    QSqlQuery query;

    query.prepare(
        "DELETE FROM notes "
        "WHERE title = :title"
        );

    query.bindValue(":title", title);

    if(!query.exec())
    {
        qDebug() << "Delete failed";
        qDebug() << query.lastError().text();
    }
}

void NoteManager::setNoteContent(
    const QString& title,
    const QString& content)
{
    notes[title] = content;

    QSqlQuery query;

    query.prepare(
        "UPDATE notes "
        "SET content = :content "
        "WHERE title = :title"
        );

    query.bindValue(":content", content);
    query.bindValue(":title", title);

    if(!query.exec())
    {
        qDebug() << "Update failed";
        qDebug() << query.lastError().text();
    }
}

QString NoteManager::getNoteContent(const QString& title)
{
    return notes[title];
}


void NoteManager::loadNotes()
{
    notes.clear();

    QSqlQuery query(
        "SELECT title, content FROM notes"
        );

    while(query.next())
    {
        QString title =
            query.value(0).toString();

        QString content =
            query.value(1).toString();

        notes[title] = content;
    }

    qDebug() << "Notes loaded from database";
}
QMap<QString, QString> NoteManager::getAllNotes()
{
    return notes;
}