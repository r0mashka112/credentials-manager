#include "./AES256Decryptor.h"

AES256Decryptor::AES256Decryptor()
    : m_ctx(nullptr)
{
    m_ctx = EVP_CIPHER_CTX_new();
}

AES256Decryptor::~AES256Decryptor()
{
    if (m_ctx) {
        EVP_CIPHER_CTX_free(m_ctx);
    }
}

bool AES256Decryptor::initDecrypt(const QByteArray& key, const QByteArray& iv)
{
    if (!m_ctx) return false;
    if (key.size() != 32) return false;
    if (iv.size() != 16) return false;

    int result = EVP_DecryptInit_ex(
        m_ctx,
        EVP_aes_256_cbc(),
        nullptr,
        reinterpret_cast<const unsigned char*>(key.constData()),
        reinterpret_cast<const unsigned char*>(iv.constData())
        );

    return result == 1;
}

QByteArray AES256Decryptor::decryptBlock(const QByteArray& ciphertext)
{
    if (!m_ctx || ciphertext.isEmpty()) {
        return QByteArray();
    }

    int outLen = 0;
    QByteArray plaintext(ciphertext.size() + EVP_CIPHER_CTX_block_size(m_ctx), 0);

    int result = EVP_DecryptUpdate(
        m_ctx,
        reinterpret_cast<unsigned char*>(plaintext.data()),
        &outLen,
        reinterpret_cast<const unsigned char*>(ciphertext.constData()),
        ciphertext.size()
        );

    if (result != 1) {
        return QByteArray();
    }

    plaintext.resize(outLen);
    return plaintext;
}

QByteArray AES256Decryptor::finalizeDecrypt()
{
    if (!m_ctx) {
        return QByteArray();
    }

    int outLen = 0;
    QByteArray finalBlock(EVP_MAX_BLOCK_LENGTH, 0);

    int result = EVP_DecryptFinal_ex(
        m_ctx,
        reinterpret_cast<unsigned char*>(finalBlock.data()),
        &outLen
        );

    if (result != 1) {
        return QByteArray();
    }

    finalBlock.resize(outLen);
    return finalBlock;
}

void AES256Decryptor::reset()
{
    if (m_ctx) {
        EVP_CIPHER_CTX_cleanup(m_ctx);
        EVP_CIPHER_CTX_init(m_ctx);
    }
}