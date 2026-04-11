#include <windows.h>
#include <iostream>
#include <string>

bool launchAndDebug(const std::wstring& targetPath)
{
    STARTUPINFOW si = { sizeof(si) };
    PROCESS_INFORMATION pi = {};

    // Запускаем целевой процесс с флагом DEBUG_ONLY_THIS_PROCESS
    if (!CreateProcessW(
            targetPath.c_str(),
            nullptr,
            nullptr,
            nullptr,
            FALSE,
            DEBUG_ONLY_THIS_PROCESS,
            nullptr,
            nullptr,
            &si,
            &pi
            )) {
        std::wcerr << L"CreateProcess failed: " << GetLastError() << std::endl;
        return false;
    }

    std::wcout << L"Process created, PID: " << pi.dwProcessId << std::endl;
    std::wcout << L"Attached as debugger. Waiting for debug events..." << std::endl;

    CloseHandle(pi.hThread);

    DEBUG_EVENT debugEvent;
    DWORD continueStatus = DBG_CONTINUE;
    bool running = true;

    while (running) {
        if (!WaitForDebugEvent(&debugEvent, INFINITE)) {
            break;
        }

        continueStatus = DBG_CONTINUE;

        switch (debugEvent.dwDebugEventCode) {
        case EXCEPTION_DEBUG_EVENT:
            continueStatus = DBG_EXCEPTION_NOT_HANDLED;
            break;

        case CREATE_PROCESS_DEBUG_EVENT:
            std::wcout << L"Process created event" << std::endl;
            CloseHandle(debugEvent.u.CreateProcessInfo.hFile);
            break;

        case CREATE_THREAD_DEBUG_EVENT:
            break;

        case EXIT_THREAD_DEBUG_EVENT:
            break;

        case EXIT_PROCESS_DEBUG_EVENT:
            std::wcout << L"Target process exited with code: "
                       << debugEvent.u.ExitProcess.dwExitCode << std::endl;
            running = false;
            break;

        case LOAD_DLL_DEBUG_EVENT:
            CloseHandle(debugEvent.u.LoadDll.hFile);
            break;

        case UNLOAD_DLL_DEBUG_EVENT:
            break;

        case OUTPUT_DEBUG_STRING_EVENT:
            break;

        case RIP_EVENT:
            break;
        }

        ContinueDebugEvent(debugEvent.dwProcessId, debugEvent.dwThreadId, continueStatus);
    }

    CloseHandle(pi.hProcess);
    return true;
}

int main()
{
    // Путь к менеджеру паролей
    std::wstring targetPath = L"CredentialsManager.exe";

    std::wcout << L"Starting PasswordManager with self-debugging protection..." << std::endl;

    if (!launchAndDebug(targetPath)) {
        std::wcerr << L"Failed to launch or debug target." << std::endl;
        return 1;
    }

    return 0;
}