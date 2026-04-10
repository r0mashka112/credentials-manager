#include "./DataLoader.h"
#include "../../crypto/core/AES256Decryptor.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

QString DataLoader::getAbsolutePathToFile()
{
    return QCoreApplication::applicationDirPath() + "/static/data/credentials.aes";
}

bool DataLoader::loadDataFromFile(const QString &filePath, const QByteArray &key)
{
    QFile file(filePath);
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return false;
    }

    QByteArray iv = file.read(16);
    if (iv.size() != 16) {
        return false;
    }

    AES256Decryptor decryptor;
    if (!decryptor.initDecrypt(key, iv)) {
        return false;
    }

    QByteArray decryptedData;
    while (!file.atEnd()) {
        QByteArray encryptedBlock = file.read(4096);
        if (encryptedBlock.isEmpty()) break;

        QByteArray decryptedBlock = decryptor.decryptBlock(encryptedBlock);
        if (decryptedBlock.isEmpty()) return false;

        decryptedData.append(decryptedBlock);
    }

    decryptedData.append(decryptor.finalizeDecrypt());
    return parseJson(decryptedData);
}

bool DataLoader::parseJson(const QByteArray &jsonData)
{
    QJsonDocument doc = QJsonDocument::fromJson(jsonData);
    if (!doc.isObject()) {
        return false;
    }

    QJsonObject rootObj = doc.object();
    if (!rootObj.contains("credentials") || !rootObj["credentials"].isArray()) {
        return false;
    }

    QJsonArray array = rootObj["credentials"].toArray();


    for (const QJsonValue& value : qAsConst(array)) {
        QJsonObject obj = value.toObject();

        Credential cred;
        cred.url = obj["url"].toString();
        cred.login = obj["login"].toString();
        cred.password = obj["password"].toString();

        m_credentials.append(cred);
    }

    return true;
}

QVector<Credential> DataLoader::getCredentials() const
{
    return m_credentials;
}