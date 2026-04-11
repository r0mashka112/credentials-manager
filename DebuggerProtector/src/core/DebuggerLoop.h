#pragma once

#include <windows.h>
#include <string>

class DebuggerLoop {
public:
    bool launchAndDebug(const std::wstring& targetPath);

private:
    bool createSuspendedProcess(const std::wstring& path, PROCESS_INFORMATION& pi);
    bool attachAsDebugger(DWORD processId, PROCESS_INFORMATION& pi);
    void resumeProcess(PROCESS_INFORMATION& pi);
    void runDebugLoop(DWORD processId, HANDLE hProcess);
    void handleDebugEvent(const DEBUG_EVENT& event, DWORD& continueStatus, bool& running);
};