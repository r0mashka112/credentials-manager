#pragma once

#include <QString>
#include <QByteArray>

class CryptoHelpers {
public:
    /*
     * Генерирует 256-битный AES ключ из PIN-кода пользователя.
     *
     * @param pin - PIN-код пользователя
     * @return QByteArray - 256-битный ключ для AES-256
     */
    static QByteArray generateAESKeyFromPIN(const QString& pin);
};