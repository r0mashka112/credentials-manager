#include "AntiDebug.h"

#include <windows.h>
#include <tlhelp32.h>
#include <string>

namespace Security {

    static bool isParentOurProtector()
    {
        DWORD parentPid = 0;

        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snapshot == INVALID_HANDLE_VALUE) return false;

        PROCESSENTRY32W pe = { sizeof(pe) };
        DWORD myPid = GetCurrentProcessId();

        if (Process32FirstW(snapshot, &pe)) {
            do {
                if (pe.th32ProcessID == myPid) {
                    parentPid = pe.th32ParentProcessID;
                    break;
                }
            } while (Process32NextW(snapshot, &pe));
        }

        CloseHandle(snapshot);

        if (parentPid == 0) return false;

        HANDLE parentProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, parentPid);
        if (!parentProcess) return false;

        WCHAR parentName[MAX_PATH] = {};
        DWORD size = MAX_PATH;
        QueryFullProcessImageNameW(parentProcess, 0, parentName, &size);
        CloseHandle(parentProcess);

        std::wstring name(parentName);

        return name.find(L"DebuggerProtector.exe") != std::wstring::npos;
    }

    bool checkAntiDebug()
    {
        if (IsDebuggerPresent() && !isParentOurProtector())
        {
            MessageBoxW(
                NULL,
                L"Unauthorized debugger detected!\nApplication will be closed.",
                L"Security Alert",
                MB_OK | MB_ICONERROR
            );

            return false;
        }

        return true;
    }
}