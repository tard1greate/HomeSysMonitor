#include <iostream>
#include <Windows.h>
#include <string>
#include <iomanip>

DWORD GetCurrentProcessIdInfo() {
    return GetCurrentProcessId();
}

std::string GetComputerNameInfo() {
    char buffer[MAX_COMPUTERNAME_LENGTH + 1];
    DWORD size = sizeof(buffer) / sizeof(buffer[0]);

    if (GetComputerNameA(buffer, &size) == 0) {
        DWORD error = GetLastError();
        std::cerr << "Ошибка GetComputerNameA. Код: " << error << std::endl;
        return "Неизвестно";
    }
    return std::string(buffer);
}


DWORD GetProcessorCountInfo() {
    SYSTEM_INFO sysInfo{};
    GetSystemInfo(&sysInfo);   
    return sysInfo.dwNumberOfProcessors;
}


DWORD GetPageSizeInfo() {
    SYSTEM_INFO sysInfo{};
    GetSystemInfo(&sysInfo);
    return sysInfo.dwPageSize;
}


std::string GetProcessorArchitectureInfo() {
    SYSTEM_INFO sysInfo{};
    GetSystemInfo(&sysInfo);

    switch (sysInfo.wProcessorArchitecture) {
    case PROCESSOR_ARCHITECTURE_AMD64:   return "x64 (AMD64)";
    case PROCESSOR_ARCHITECTURE_INTEL:   return "x86 (Intel)";
    case PROCESSOR_ARCHITECTURE_ARM:     return "ARM";
    case PROCESSOR_ARCHITECTURE_ARM64:   return "ARM64";
    case PROCESSOR_ARCHITECTURE_IA64:    return "IA64";
    case PROCESSOR_ARCHITECTURE_UNKNOWN: return "Неизвестно";
    default: return "Другая (" + std::to_string(sysInfo.wProcessorArchitecture) + ")";
    }
}

ULONGLONG GetTotalPhysMemoryInfo() {
    MEMORYSTATUSEX memInfo{};
    memInfo.dwLength = sizeof(memInfo);

    if (GlobalMemoryStatusEx(&memInfo) == 0) {
        DWORD error = GetLastError();
        std::cerr << "Ошибка GlobalMemoryStatusEx. Код: " << error << std::endl;
        return 0;
    }
    return memInfo.ullTotalPhys;
}


ULONGLONG GetAvailablePhysMemoryInfo() {
    MEMORYSTATUSEX memInfo{};
    memInfo.dwLength = sizeof(memInfo);

    if (GlobalMemoryStatusEx(&memInfo) == 0) {
        DWORD error = GetLastError();
        std::cerr << "Ошибка GlobalMemoryStatusEx. Код: " << error << std::endl;
        return 0;
    }
    return memInfo.ullAvailPhys;
}


DWORD GetMemoryLoadPercentInfo() {
    MEMORYSTATUSEX memInfo{};
    memInfo.dwLength = sizeof(memInfo);

    if (GlobalMemoryStatusEx(&memInfo) == 0) {
        DWORD error = GetLastError();
        std::cerr << "Ошибка GlobalMemoryStatusEx. Код: " << error << std::endl;
        return 0;
    }
    return memInfo.dwMemoryLoad;
}



double BytesToMB(ULONGLONG bytes) {
    return bytes / (1024.0 * 1024.0);
}

double BytesToGB(ULONGLONG bytes) {
    return bytes / (1024.0 * 1024.0 * 1024.0);
}


int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << "==========================================" << std::endl;
    std::cout << "     ПАСПОРТ КОМПЬЮТЕРА" << std::endl;
    std::cout << "==========================================" << std::endl;

    DWORD pid = GetCurrentProcessIdInfo();
    std::cout << "PID текущего процесса: " << pid << std::endl;

    std::string computerName = GetComputerNameInfo();
    std::cout << "Имя компьютера: " << computerName << std::endl;

    DWORD cpuCount = GetProcessorCountInfo();
    std::cout << "Количество логических процессоров: " << cpuCount << std::endl;

    std::string arch = GetProcessorArchitectureInfo();
    std::cout << "Архитектура процессора: " << arch << std::endl;

    DWORD pageSize = GetPageSizeInfo();
    std::cout << "Размер страницы памяти: " << pageSize << " байт" << std::endl;

    std::cout << "------------------------------------------" << std::endl;
    std::cout << "     ОПЕРАТИВНАЯ ПАМЯТЬ" << std::endl;
    std::cout << "------------------------------------------" << std::endl;

    ULONGLONG totalPhys = GetTotalPhysMemoryInfo();
    ULONGLONG availPhys = GetAvailablePhysMemoryInfo();
    DWORD memoryLoad = GetMemoryLoadPercentInfo();

    ULONGLONG usedPhys = (totalPhys > availPhys) ? (totalPhys - availPhys) : 0;

    double availPercent = (totalPhys > 0) ? (availPhys * 100.0 / totalPhys) : 0.0;
    double usedPercent = (totalPhys > 0) ? (usedPhys * 100.0 / totalPhys) : 0.0;

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Общий объём ОЗУ:       "
        << BytesToGB(totalPhys) << " ГБ ("
        << BytesToMB(totalPhys) << " МБ)" << std::endl;

    std::cout << "Доступно ОЗУ:          "
        << BytesToGB(availPhys) << " ГБ ("
        << BytesToMB(availPhys) << " МБ) ["
        << availPercent << "%]" << std::endl;

    std::cout << "Занято ОЗУ:            "
        << BytesToGB(usedPhys) << " ГБ ("
        << BytesToMB(usedPhys) << " МБ) ["
        << usedPercent << "%]" << std::endl;

    std::cout << "Использование памяти:   " << memoryLoad << "%" << std::endl;

    std::cout << "==========================================" << std::endl;

    return 0;
}