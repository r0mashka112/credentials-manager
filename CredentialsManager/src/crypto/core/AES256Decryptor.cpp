#include "./AES256Decryptor.h"

bool AES256Decryptor::initDecrypt(const QByteArray& key, const QByteArray& iv)
{
    if (!m_ctx.get()) return false;
    if (key.size() != 32 || iv.size() != 16) return false;

    return EVP_DecryptInit_ex(
        m_ctx.get(),
        EVP_aes_256_cbc(),
        nullptr,
        reinterpret_cast<const unsigned char*>(key.constData()),
        reinterpret_cast<const unsigned char*>(iv.constData())
    ) == 1;
}

QByteArray AES256Decryptor::decryptBlock(const QByteArray& ciphertext)
{
    if (!m_ctx.get() || ciphertext.isEmpty()) return {};

    int outLen = 0;
    QByteArray plaintext(ciphertext.size() + EVP_CIPHER_CTX_block_size(m_ctx.get()), 0);

    if (EVP_DecryptUpdate(
        m_ctx.get(),
        reinterpret_cast<unsigned char*>(plaintext.data()), &outLen,
        reinterpret_cast<const unsigned char*>(ciphertext.constData()),
        ciphertext.size()) != 1)
    {
        return {};
    }

    plaintext.resize(outLen);
    return plaintext;
}

QByteArray AES256Decryptor::finalizeDecrypt()
{
    if (!m_ctx.get()) return {};

    int outLen = 0;
    QByteArray finalBlock(EVP_MAX_BLOCK_LENGTH, 0);

    if (EVP_DecryptFinal_ex(
        m_ctx.get(),
        reinterpret_cast<unsigned char*>(finalBlock.data()),
        &outLen) != 1)
    {
        return {};
    }

    finalBlock.resize(outLen);
    return finalBlock;
}