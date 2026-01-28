#include <stdio.h>
#include <windows.h>

void launchApp(const char *app) {
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    if (!CreateProcess(
            NULL,           // Application name
            (LPSTR)app,     // Command line
            NULL,           // Process security
            NULL,           // Thread security
            FALSE,          // Inherit handles
            0,              // Creation flags
            NULL,           // Environment
            NULL,           // Current directory
            &si,            // Startup info
            &pi             // Process info
        )) {
        printf("Failed to launch %s. Error: %lu\n", app, GetLastError());
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

int main() {
    int choice;

    printf("Simple App Launcher \n");
    printf("------------------------------------\n");
    printf("1. Open Calculator\n");
    printf("2. Open Notepad\n");
    printf("3. Open Command Prompt\n");
    printf("4. Exit\n");

    printf("\nChoose an option: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            launchApp("calc.exe");
            break;
        case 2:
            launchApp("notepad.exe");
            break;
        case 3:
            launchApp("cmd.exe");
            break;
        case 4:
            ExitProcess(0);
        default:
            printf("Invalid option\n");
    }

    return 0;
}
