cmake_minimum_required(VERSION 3.19)
project(CredentialsManager LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)
find_package(OpenSSL REQUIRED)

qt_standard_project_setup()

qt_add_resources(RESOURCES resources.qrc)

qt_add_executable(CredentialsManager
    WIN32 MACOSX_BUNDLE
    src/main.cpp

    src/ui/main/MainWindow.h
    src/ui/main/MainWindow.cpp

    src/ui/login/LoginWindow.h
    src/ui/login/LoginWindow.cpp

    src/schemas/Credential.h
    src/schemas/Credential.cpp

    src/services/DataLoader.h
    src/services/DataLoader.cpp

    src/crypto/core/AES256Decryptor.h
    src/crypto/core/AES256Decryptor.cpp

    src/crypto/helpers/CryptoHelpers.h
    src/crypto/helpers/CryptoHelpers.cpp

    src/security/AntiDebug/AntiDebug.h
    src/security/AntiDebug/AntiDebug.cpp

    src/security/IntegrityCheck/IntegrityCheck.h
    src/security/IntegrityCheck/IntegrityCheck.cpp

    static/data/integrity.sig
    static/data/credentials.aes

    ${RESOURCES}
)

target_link_libraries(CredentialsManager PRIVATE
    Qt::Core
    Qt::Widgets
    OpenSSL::SSL
    OpenSSL::Crypto
)

# ===== Копирование данных =====
add_custom_command(TARGET CredentialsManager POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_BINARY_DIR}/static/data"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/static/data/credentials.aes"
        "${CMAKE_BINARY_DIR}/static/data/credentials.aes"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/static/data/integrity.sig"
        "${CMAKE_BINARY_DIR}/static/data/integrity.sig"
    COMMENT "Copying static/data files to build directory"
)

# ===== Deploy Qt библиотек =====
if(WINDEPLOYQT_EXECUTABLE AND WIN32)
    add_custom_command(TARGET CredentialsManager POST_BUILD
        COMMAND ${WINDEPLOYQT_EXECUTABLE}
            --no-translations
            --no-system-d3d-compiler
            --no-opengl-sw
            "$<TARGET_FILE:CredentialsManager>"
        COMMENT "Running windeployqt"
    )
endif()

# ===== Копирование OpenSSL DLL =====
if(OPENSSL_CRYPTO_DLL AND OPENSSL_SSL_DLL)
    add_custom_command(TARGET CredentialsManager POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${OPENSSL_CRYPTO_DLL}" "${CMAKE_BINARY_DIR}"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${OPENSSL_SSL_DLL}" "${CMAKE_BINARY_DIR}"
        COMMENT "Copying OpenSSL DLLs"
    )
endif()

# ===== Установка =====
install(TARGETS CredentialsManager
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET CredentialsManager
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})