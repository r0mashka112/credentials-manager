#include "./core/DebuggerLoop.h"
#include "./utils/ConsoleLogger.h"

int main()
{
    std::wstring targetPath = L"CredentialsManager.exe";

    ConsoleLogger::info(L"Starting PasswordManager with self-debugging protection...");

    DebuggerLoop debugger;
    if (!debugger.launchAndDebug(targetPath)) {
        ConsoleLogger::error(L"Failed to launch or debug target.", 1);
        return 1;
    }

    return 0;
}