#pragma once

#include <QString>
#include <QByteArray>
#include <openssl/evp.h>

class AES256Decryptor {
public:
    AES256Decryptor();
    ~AES256Decryptor();

    // Запрет копирования
    AES256Decryptor(const AES256Decryptor&) = delete;
    AES256Decryptor& operator=(const AES256Decryptor&) = delete;

    /*
     * Инициализация для расшифровки.
     * @param key - 256-битный ключ (32 байта)
     * @param iv - вектор инициализации (16 байт)
     * @return true в случае успеха
     */
    bool initDecrypt(const QByteArray& key, const QByteArray& iv);

    /*
     * Расшифровка блока данных.
     * @param ciphertext - зашифрованные данные
     * @return расшифрованные данные или пустой QByteArray при ошибке
     */
    QByteArray decryptBlock(const QByteArray& ciphertext);

    /*
     * Завершение расшифровки и получение оставшихся данных.
     * @return финальный блок расшифрованных данных
     */
    QByteArray finalizeDecrypt();

    /*
     * Очистка контекста.
     */
    void reset();

private:
    EVP_CIPHER_CTX* m_ctx;
};