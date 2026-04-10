#pragma once

#include "../../schemas/Credential.h"

#include <QString>
#include <QVector>
#include <QByteArray>
#include <QCoreApplication>

class DataLoader {
public:
    /*
     * Получает абсолютный путь до зашифрованного файла.
     */
    QString getAbsolutePathToFile();

    /*
     * Загружает и расшифровывает файл с учётными данными.
     * @param filePath - путь к зашифрованному файлу
     * @param key - 256-битный ключ для расшифровки
     * @return true в случае успеха, false при ошибке
     */
    bool loadDataFromFile(const QString& filePath, const QByteArray& key);

    /*
     * Возвращает список загруженных учётных данных.
     */
    QVector<Credential> getCredentials() const;

private:
    QVector<Credential> m_credentials;

    /*
     * Парсит JSON из расшифрованных данных.
     */
    bool parseJson(const QByteArray& jsonData);
};