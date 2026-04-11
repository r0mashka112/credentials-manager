#pragma once

#include "../../schemas/Credential.h"

#include <QString>
#include <QVector>
#include <QByteArray>

class DataLoader {
public:
    /*
     * Получает абсолютный путь до зашифрованного файла.
     */
    static QString defaultFilePath();

    /*
     * Загружает и расшифровывает файл с учётными данными.
     * @param filePath - путь к зашифрованному файлу
     * @param key - 256-битный ключ для расшифровки
     * @return true в случае успеха, false при ошибке
     */
    QVector<Credential> loadDataFromFile(const QString& filePath, const QByteArray& key) const;

private:
    /*
     * Парсит JSON из расшифрованных данных.
     */
    QVector<Credential> parseJson(const QByteArray& jsonData) const;
};