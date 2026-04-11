#pragma once

#include <QString>
#include <QByteArray>

class CryptoHelpers {
public:
    /*
     * Вычисляет SHA-256 хеш от переданных данных.
     * @param data - входные данные
     * @return 32-байтовый хеш
     */
    static QByteArray sha256(const QByteArray& data);

    /*
     * Генерирует 256-битный AES ключ из PIN-кода пользователя.
     *
     * @param pin - PIN-код пользователя
     * @return QByteArray - 256-битный ключ для AES-256
     */
    static QByteArray generateFirstLayerKey(const QString& pin);

    /*
     * Генерирует ключ для второго слоя шифрования.
     * @param masterKey - мастер-ключ (из PIN)
     * @param salt - соль ("login" или "password")
     * @return 256-битный ключ
     */
    static QByteArray generateSecondLayerKey(const QByteArray& masterKey, const QString& salt);
};