#include "./Credential.h"
#include "../crypto/core/AES256Decryptor.h"
#include "../crypto/helpers/CryptoHelpers.h"

QString Credential::decrypt(const QByteArray &masterKey, Field field, const QByteArray &encryptedData) const
{
    const QString salt = (field == Field::Login) ?
        QStringLiteral("login") :
        QStringLiteral("password");

    QByteArray key = CryptoHelpers::generateSecondLayerKey(masterKey, salt);

    QByteArray decoded = QByteArray::fromBase64(encryptedData);
    if (decoded.size() <= 16) return {};

    QByteArray iv = decoded.left(16);
    QByteArray encrypted = decoded.mid(16);

    AES256Decryptor decryptor;
    if (!decryptor.initDecrypt(key, iv)) return {};

    QByteArray decrypted = decryptor.decryptBlock(encrypted);
    decrypted.append(decryptor.finalizeDecrypt());

    return QString::fromUtf8(decrypted);
}

QString Credential::decryptLogin(const QByteArray &masterKey) const
{
    return decrypt(masterKey, Field::Login, login);
}

QString Credential::decryptPassword(const QByteArray &masterKey) const
{
    return decrypt(masterKey, Field::Password, password);
}