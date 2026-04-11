#include "./DataLoader.h"
#include "../../crypto/core/AES256Decryptor.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QCoreApplication>

QString DataLoader::defaultFilePath()
{
    return QCoreApplication::applicationDirPath() + QStringLiteral("/static/data/credentials.aes");
}

QVector<Credential> DataLoader::loadDataFromFile(const QString &filePath, const QByteArray &key) const
{
    QFile file(filePath);
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return {};
    }

    QByteArray iv = file.read(16);
    if (iv.size() != 16) {
        return {};
    }

    AES256Decryptor decryptor;
    if (!decryptor.initDecrypt(key, iv)) {
        return {};
    }

    QByteArray decryptedData;

    while (!file.atEnd()) {
        QByteArray block = file.read(4096);
        if (block.isEmpty()) break;

        QByteArray decrypted = decryptor.decryptBlock(block);
        if (decrypted.isEmpty()) return {};

        decryptedData.append(decrypted);
    }

    decryptedData.append(decryptor.finalizeDecrypt());

    return parseJson(decryptedData);
}

QVector<Credential> DataLoader::parseJson(const QByteArray &jsonData) const
{
    const QJsonDocument doc = QJsonDocument::fromJson(jsonData);
    if (!doc.isObject()) return {};

    const QJsonObject root = doc.object();
    const QJsonValue credsVal = root.value(QStringLiteral("credentials"));
    if (!credsVal.isArray()) return {};

    const QJsonArray array = credsVal.toArray();

    QVector<Credential> credentials;
    credentials.reserve(array.size());

    for (const QJsonValue& value : array) {
        const QJsonObject obj = value.toObject();

        credentials.append({
            obj.value(QStringLiteral("url")).toString(),
            obj.value(QStringLiteral("login")).toString().toUtf8(),
            obj.value(QStringLiteral("password")).toString().toUtf8()
        });
    }

    return credentials;
}