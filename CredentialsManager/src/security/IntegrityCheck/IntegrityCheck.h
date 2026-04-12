#pragma once

#include <QByteArray>

namespace Security {
    /*
     * Проверяет целостность .text сегмента.
     * Читает эталонный хеш из файла integrity.sig рядом с .exe
     * @return true если файл подписи отсутствует или хеш совпадает
     */
    bool checkTextSegmentIntegrity();

    /*
     * Возвращает вычисленный хеш .text сегмента в Base64.
     */
    QByteArray getCurrentTextHash();

    /*
     * Служебный режим только для генерации контрольной суммы.
     */
    bool generateSignature();
}