#pragma once

#include <memory>
#include <QByteArray>
#include <openssl/evp.h>

class AES256Decryptor {
public:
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

private:
    struct EvpDeleter {
        void operator()(EVP_CIPHER_CTX* ctx) const { EVP_CIPHER_CTX_free(ctx); }
    };

    std::unique_ptr<EVP_CIPHER_CTX, EvpDeleter> m_ctx{EVP_CIPHER_CTX_new()};
};