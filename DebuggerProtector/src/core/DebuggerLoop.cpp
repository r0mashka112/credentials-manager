#include "./DebuggerLoop.h"
#include "../utils/ConsoleLogger.h"

#include <iostream>

bool DebuggerLoop::createSuspendedProcess(const std::wstring& path, PROCESS_INFORMATION& pi)
{
    STARTUPINFOW si = { sizeof(si) };

    if (!CreateProcessW(
            path.c_str(),
            nullptr, nullptr, nullptr, FALSE,
            CREATE_SUSPENDED,
            nullptr, nullptr, &si, &pi
            )) {
        ConsoleLogger::error(L"CreateProcessW() FAILED", GetLastError());
        return false;
    }

    ConsoleLogger::success(L"CreateProcessW() success! pid = ", pi.dwProcessId);
    return true;
}

bool DebuggerLoop::attachAsDebugger(DWORD processId, PROCESS_INFORMATION& pi)
{
    if (!DebugActiveProcess(processId)) {
        ConsoleLogger::error(L"DebugActiveProcess() FAILED", GetLastError());
        TerminateProcess(pi.hProcess, 1);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        return false;
    }

    ConsoleLogger::success(L"DebugActiveProcess() success!");
    return true;
}

void DebuggerLoop::resumeProcess(PROCESS_INFORMATION& pi)
{
    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);
    ConsoleLogger::info(L"Process resumed. Waiting for debug events...");
}

void DebuggerLoop::handleDebugEvent(const DEBUG_EVENT& event, DWORD& continueStatus, bool& running)
{
    switch (event.dwDebugEventCode) {
    case EXCEPTION_DEBUG_EVENT:
        continueStatus = DBG_EXCEPTION_NOT_HANDLED;
        break;

    case EXIT_PROCESS_DEBUG_EVENT:
        ConsoleLogger::info(L"Target process exited, code: ", event.u.ExitProcess.dwExitCode);
        running = false;
        break;

    case CREATE_PROCESS_DEBUG_EVENT:
        CloseHandle(event.u.CreateProcessInfo.hFile);
        break;

    case LOAD_DLL_DEBUG_EVENT:
        CloseHandle(event.u.LoadDll.hFile);
        break;

    default:
        break;
    }
}

void DebuggerLoop::runDebugLoop(DWORD processId, HANDLE hProcess)
{
    DEBUG_EVENT debugEvent;
    bool running = true;

    while (running) {
        if (!WaitForDebugEvent(&debugEvent, INFINITE)) {
            break;
        }

        DWORD continueStatus = DBG_CONTINUE;
        handleDebugEvent(debugEvent, continueStatus, running);

        ContinueDebugEvent(debugEvent.dwProcessId, debugEvent.dwThreadId, continueStatus);
    }
}

bool DebuggerLoop::launchAndDebug(const std::wstring& targetPath)
{
    PROCESS_INFORMATION pi = {};

    if (!createSuspendedProcess(targetPath, pi)) {
        return false;
    }

    if (!attachAsDebugger(pi.dwProcessId, pi)) {
        return false;
    }

    resumeProcess(pi);
    runDebugLoop(pi.dwProcessId, pi.hProcess);

    CloseHandle(pi.hProcess);
    return true;
}