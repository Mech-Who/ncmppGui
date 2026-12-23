#ifndef QLISTWIDGET_WITHDROP_H
#define QLISTWIDGET_WITHDROP_H

#include <QFileInfo>
#include <QListWidget>
#include <QStringList>

class QListWidget_withDrop : public QListWidget
{
    Q_OBJECT
public:
    explicit QListWidget_withDrop(QWidget *parent = nullptr);
    QString getNextFile();
    int getFileCount();
    void addFiles(const QStringList& files);
    static bool isNcmFile(const QFileInfo& info);

protected:
    void dragEnterEvent(QDragEnterEvent* ev) override;
    void dropEvent(QDropEvent* ev) override;

signals:
    void dropEnd();

private:
    QStringList filterNewFiles(const QStringList& files) const;
};

#endif // QLISTWIDGET_WITHDROP_H
