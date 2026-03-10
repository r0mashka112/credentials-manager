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
