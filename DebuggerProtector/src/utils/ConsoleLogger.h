#pragma once

#include <windows.h>
#include <iostream>
#include <string>

class ConsoleLogger {
public:
    static void success(const std::wstring& message) {
        std::wcout << L"***" << message << std::endl;
    }

    static void success(const std::wstring& message, DWORD value) {
        std::wcout << L"***" << message << L" " << value << std::endl;
    }

    static void error(const std::wstring& message, DWORD errorCode) {
        std::wcerr << L"***" << message << L", error: " << errorCode << std::endl;
    }

    static void info(const std::wstring& message) {
        std::wcout << L"***" << message << std::endl;
    }

    static void info(const std::wstring& message, DWORD value) {
        std::wcout << L"***" << message << L" " << value << std::endl;
    }
};