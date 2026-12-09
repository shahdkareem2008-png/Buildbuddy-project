#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

HANDLE hSerial = INVALID_HANDLE_VALUE;

bool openSerial(const std::string& portName) {
    std::string fullPort = "\\\\.\\" + portName;
    hSerial = CreateFileA(
        fullPort.c_str(),
        GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (hSerial == INVALID_HANDLE_VALUE) {
        std::cerr << "Cannot open port " << portName << " - check Arduino is connected and Serial Monitor is CLOSED\n";
        return false;
    }

    DCB dcbSerialParams = { 0 };
    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);
    if (!GetCommState(hSerial, &dcbSerialParams)) {
        CloseHandle(hSerial);
        return false;
    }

    dcbSerialParams.BaudRate = CBR_9600;
    dcbSerialParams.ByteSize = 8;
    dcbSerialParams.StopBits = ONESTOPBIT;
    dcbSerialParams.Parity = NOPARITY;
    dcbSerialParams.fDtrControl = DTR_CONTROL_ENABLE;
    dcbSerialParams.fRtsControl = RTS_CONTROL_ENABLE;
    dcbSerialParams.fOutxCtsFlow = FALSE;
    dcbSerialParams.fOutxDsrFlow = FALSE;

    if (!SetCommState(hSerial, &dcbSerialParams)) {
        CloseHandle(hSerial);
        return false;
    }

    COMMTIMEOUTS timeouts = { 0 };
    timeouts.WriteTotalTimeoutConstant = 500;
    timeouts.WriteTotalTimeoutMultiplier = 10;
    SetCommTimeouts(hSerial, &timeouts);

    PurgeComm(hSerial, PURGE_TXCLEAR | PURGE_RXCLEAR);
    Sleep(2000);
    return true;
}

bool sendSerialChar(char ch) {
    if (hSerial == INVALID_HANDLE_VALUE) return false;
    DWORD bytesWritten = 0;
    BOOL ok = WriteFile(hSerial, &ch, 1, &bytesWritten, NULL);
    FlushFileBuffers(hSerial);
    return ok && bytesWritten == 1;
}

FILETIME getLastWrite(const std::string& path) {
    WIN32_FILE_ATTRIBUTE_DATA data{};
    FILETIME ft{ 0, 0 };
    if (GetFileAttributesExA(path.c_str(), GetFileExInfoStandard, &data)) {
        ft = data.ftLastWriteTime;
    }
    return ft;
}

bool hasCompileErrors(const std::string& cppPath) {
    // FIX 1: لازم call قبل vcvars64.bat
    // FIX 2: temp_errors.txt جنب البرنامج مش في C:\ عشان Access is denied
    std::string cmd = "call \"C:\\Program Files\\Microsoft Visual Studio\\18\\Insiders\\VC\\Auxiliary\\Build\\vcvars64.bat\" >nul 2>&1 && cl /Zs /EHsc \"" + cppPath + "\" > temp_errors.txt 2>&1";
    int code = std::system(cmd.c_str());
    std::cout << "cl exit code = " << code << "\n";
    if (code != 0) {
        std::ifstream f("temp_errors.txt");
        std::string line;
        int count = 0;
        while (std::getline(f, line) && count < 5) {
            if (line.find("error") != std::string::npos) {
                std::cout << line << "\n";
                count++;
            }
        }
    }
    return (code != 0);
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::string targetFile = R"(C:\Users\SaM\source\repos\ConsoleApplication16\ConsoleApplication16\ConsoleApplication16.cpp)";
    std::string comPort = "COM3";

    std::cout << "Monitoring: " << targetFile << " on " << comPort << "...\n";

    if (!openSerial(comPort)) {
        std::cout << "Press Enter to exit...\n";
        std::cin.get();
        return 1;
    }
    std::cout << "Port opened, waiting for change...\n";

    FILETIME lastFt = getLastWrite(targetFile);

    while (true) {
        Sleep(1000);
        FILETIME currentFt = getLastWrite(targetFile);

        if (CompareFileTime(&currentFt, &lastFt) != 0) {
            lastFt = currentFt;
            std::cout << "\nChange detected, checking...\n";

            char signal = hasCompileErrors(targetFile) ? 'E' : 'O';
            if (sendSerialChar(signal)) {
                std::cout << "Sent signal: " << signal << "\n";
            }
            else {
                std::cout << "Send failed\n";
            }
        }
    }
    CloseHandle(hSerial);
    return 0;
}
