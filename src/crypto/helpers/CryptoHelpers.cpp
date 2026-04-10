#include "./CryptoHelpers.h"

#include <openssl/sha.h>

/*
 * Генерирует 256-битный AES ключ из PIN-кода пользователя.
 *
 * @param pin - PIN-код пользователя
 * @return QByteArray - 256-битный ключ для AES-256
*/
QByteArray CryptoHelpers::generateAESKeyFromPIN(const QString &pin)
{
    // Конвертация PIN в байты UTF-8
    QByteArray pinBytes = pin.toUtf8();

    // Буфер для хранения SHA-256 хеша
    // SHA256_DIGEST_LENGTH = 32 байта (256 бит)
    unsigned char hash[SHA256_DIGEST_LENGTH];

    // Вычисление SHA-256 хеша от байт PIN-кода
    SHA256(reinterpret_cast<const unsigned char*>(pinBytes.constData()), pinBytes.size(), hash);

    // Создание и возврат QByteArray из сырых байт хеша
    return QByteArray(reinterpret_cast<char*>(hash), SHA256_DIGEST_LENGTH);
}