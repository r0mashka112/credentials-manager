cmake_minimum_required(VERSION 3.19)
project(CredentialsManager LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_resources(RESOURCES resources.qrc)

qt_add_executable(CredentialsManager
    WIN32 MACOSX_BUNDLE
    src/main.cpp

    src/ui/main/MainWindow.h
    src/ui/main/MainWindow.cpp

    src/ui/login/LoginWindow.h
    src/ui/login/LoginWindow.cpp

    src/ui/common/RevealButton.h
    src/ui/common/RevealButton.cpp

    src/schemas/Credential.h

    src/services/DataLoader/DataLoader.h
    src/services/DataLoader/DataLoader.cpp

    src/crypto/core/AES256Decryptor.h
    src/crypto/core/AES256Decryptor.cpp

    src/crypto/helpers/CryptoHelpers.h
    src/crypto/helpers/CryptoHelpers.cpp

    static/data/credentials.aes
    static/data/credentials.json

    ${RESOURCES}
)

target_link_libraries(CredentialsManager
    PRIVATE
        Qt::Core
        Qt::Widgets
)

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

find_package(OpenSSL REQUIRED)
target_link_libraries(CredentialsManager PRIVATE OpenSSL::SSL OpenSSL::Crypto)

add_custom_command(TARGET CredentialsManager PRE_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        $<TARGET_FILE_DIR:CredentialsManager>/static/data
)

add_custom_command(TARGET CredentialsManager POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/static/data
        $<TARGET_FILE_DIR:CredentialsManager>/static/data
    COMMENT "Copying static/data to build directory"
)
