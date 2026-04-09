#include "filecounter.h"
#include <QDir>
#include <QFileInfo>

void countFilesAndFolders(const QString& path, int& filesCount, int& foldersCount)
{
    QDir dir(path);
    if (!dir.exists()) return;

    QFileInfoList entries = dir.entryInfoList(QDir::NoDotAndDotDot | QDir::Files | QDir::Dirs);

    for (const QFileInfo& entry : entries) {
        if (entry.isFile()) {
            filesCount++;
        } else if (entry.isDir()) {
            foldersCount++;
            countFilesAndFolders(entry.filePath(), filesCount, foldersCount);
        }
    }
}
