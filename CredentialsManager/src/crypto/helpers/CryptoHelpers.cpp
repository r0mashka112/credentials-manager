#include "./CryptoHelpers.h"

#include <openssl/sha.h>

QByteArray CryptoHelpers::sha256(const QByteArray& data)
{
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(data.constData()), data.size(), hash);
    return QByteArray(reinterpret_cast<char*>(hash), SHA256_DIGEST_LENGTH);
}

/*
 * Генерирует 256-битный AES ключ из PIN-кода пользователя.
 *
 * @param pin - PIN-код пользователя
 * @return QByteArray - 256-битный ключ для AES-256
*/
QByteArray CryptoHelpers::generateFirstLayerKey(const QString& pin)
{
    return sha256(pin.toUtf8());
}

QByteArray CryptoHelpers::generateSecondLayerKey(const QByteArray& masterKey, const QString& salt)
{
    return sha256(masterKey + salt.toUtf8());
}