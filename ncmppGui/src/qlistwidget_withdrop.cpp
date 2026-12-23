#include "qlistwidget_withdrop.h"

#include <QDir>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFileInfo>
#include <QList>
#include <QListWidgetItem>
#include <QMimeData>
#include <QSet>
#include <QString>
#include <QUrl>

QListWidget_withDrop::QListWidget_withDrop(QWidget *parent)
    : QListWidget(parent)
{
}

bool QListWidget_withDrop::isNcmFile(const QFileInfo& info)
{
    return info.suffix().compare(QStringLiteral("ncm"), Qt::CaseInsensitive) == 0;
}

void QListWidget_withDrop::dragEnterEvent(QDragEnterEvent* ev)
{
    if (ev->mimeData()->hasUrls())
    {
        ev->acceptProposedAction();
    }
    else
    {
        ev->ignore();
    }
}

void QListWidget_withDrop::dropEvent(QDropEvent* ev)
{
    if (!ev->mimeData()->hasUrls())
    {
        return;
    }

    QStringList files;
    const QList<QUrl> url_list = ev->mimeData()->urls();
    files.reserve(url_list.size());
    for (const QUrl& url : url_list)
    {
        const QFileInfo info(url.toLocalFile());
        if (!info.isDir() && isNcmFile(info))
        {
            files.append(info.absoluteFilePath());
        }
    }
    addFiles(files);
    emit dropEnd();
}

QString QListWidget_withDrop::getNextFile()
{
    QListWidgetItem* item = this->takeItem(0);
    QString t = item->text();
    delete item;
    return t;
}

int QListWidget_withDrop::getFileCount()
{
    return this->count();
}

QStringList QListWidget_withDrop::filterNewFiles(const QStringList& files) const
{
    QSet<QString> existing;
    existing.reserve(count() + files.size());
    for (int i = 0, n = count(); i < n; ++i) {
        if (const QListWidgetItem* item = this->item(i)) {
            existing.insert(QDir::cleanPath(item->text()));
        }
    }
    QStringList toAdd;
    toAdd.reserve(files.size());
    for (const QString& file : files) {
        const QString cleaned = QDir::cleanPath(file);
        if (!existing.contains(cleaned)) {
            existing.insert(cleaned);
            toAdd.append(cleaned);
        }
    }
    return toAdd;
}

void QListWidget_withDrop::addFiles(const QStringList& files)
{
    if (files.isEmpty()) {
        return;
    }
    const QStringList toAdd = filterNewFiles(files);
    if (toAdd.isEmpty()) {
        return;
    }
    const bool wasSorting = isSortingEnabled();
    setUpdatesEnabled(false);
    if (wasSorting) {
        setSortingEnabled(false);
    }
    addItems(toAdd);
    if (wasSorting) {
        setSortingEnabled(true);
    }
    setUpdatesEnabled(true);
}
