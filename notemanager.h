#ifndef NOTEMANAGER_H
#define NOTEMANAGER_H

#include <QMap>
#include <QString>

#include <QSqlDatabase>
#include <QSqlQuery>

class NoteManager
{
public:
    NoteManager();

    void addNote(const QString& title);

    void removeNote(const QString& title);

    void setNoteContent(const QString& title,
                        const QString& content);

    QString getNoteContent(const QString& title);

    void saveNotes();

    void loadNotes();

    QMap<QString, QString> getAllNotes();

    void initializeDatabase();

private:
    QMap<QString, QString> notes;
    QSqlDatabase db;
};

#endif // NOTEMANAGER_H