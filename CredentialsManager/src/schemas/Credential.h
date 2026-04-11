#pragma once

#include <QString>
#include <QByteArray>

struct Credential {
    QString url;
    QByteArray login;
    QByteArray password;

    /*
     * Расшифровывает логин, используя мастер-ключ.
     * @param masterKey - мастер-ключ, полученный из PIN-кода
     * @return расшифрованный логин или пустую строку при ошибке
     */
    QString decryptLogin(const QByteArray& masterKey) const;

    /*
     * Расшифровывает пароль, используя мастер-ключ.
     * @param masterKey - мастер-ключ, полученный из PIN-кода
     * @return расшифрованный пароль или пустую строку при ошибке
     */
    QString decryptPassword(const QByteArray& masterKey) const;

private:
    enum class Field {
        Login,
        Password
    };

    QString decrypt(const QByteArray& masterKey, Field field, const QByteArray& encryptedData) const;
};