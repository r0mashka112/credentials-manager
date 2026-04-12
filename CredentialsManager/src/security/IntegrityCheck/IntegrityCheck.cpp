#include "./IntegrityCheck.h"

#include <windows.h>
#include <QFile>
#include <QCoreApplication>
#include <QCryptographicHash>

namespace Security {
    QByteArray getCurrentTextHash()
    {
        // 1. Определить начало сегмента .text
        ULONGLONG imageBase = reinterpret_cast<ULONGLONG>(GetModuleHandle(NULL));

        PIMAGE_DOS_HEADER dosHeader = reinterpret_cast<PIMAGE_DOS_HEADER>(imageBase);
        PIMAGE_NT_HEADERS peHeader = reinterpret_cast<PIMAGE_NT_HEADERS>(
            imageBase + dosHeader->e_lfanew
        );

        // Адрес начала кода (обычно 0x1000, но берём из PE заголовка)
        ULONGLONG baseOfCode = peHeader->OptionalHeader.BaseOfCode;
        ULONGLONG textBase = imageBase + baseOfCode;

        // 2. Определить размер сегмента .text
        ULONGLONG textSize = peHeader->OptionalHeader.SizeOfCode;

        // 3. Посчитать хеш
        QByteArray textSegmentContents = QByteArray::fromRawData(
            reinterpret_cast<const char*>(textBase),
            static_cast<int>(textSize)
        );

        QByteArray hash = QCryptographicHash::hash(
            textSegmentContents,
            QCryptographicHash::Sha256
        );

        return hash.toBase64();
    }

    QByteArray readReferenceHash()
    {
        QString sigPath = QCoreApplication::applicationDirPath() + "/static/data/integrity.sig";

        QFile file(sigPath);
        if (!file.open(QIODevice::ReadOnly)) {
            return {};
        }

        return file.readAll().trimmed();
    }

    bool checkTextSegmentIntegrity()
    {
        QByteArray currentHash = getCurrentTextHash();
        QByteArray referenceHash = readReferenceHash();

        if (referenceHash.isEmpty()) {
            return false;
        }

        return (currentHash == referenceHash);
    }

    bool generateSignature()
    {
        QByteArray hash = getCurrentTextHash();
        QFile f(QCoreApplication::applicationDirPath() + "/static/data/integrity.sig");

        if (!f.open(QIODevice::WriteOnly)) {
            return false;
        }

        f.write(hash);
        return true;
    }
}