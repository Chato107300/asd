#include "spoofer.h"
#include <QProcess>
#include <QRandomGenerator>
#include <windows.h>
#include <QDebug>

Spoofer::Spoofer() {}

Spoofer::~Spoofer() {}

bool Spoofer::unlinkRockstarAccount() {
    // Spoof Rockstar Social Club data by modifying registry
    HKEY hKey;
    if (RegOpenKeyEx(HKEY_CURRENT_USER, "Software\\Rockstar Games\\Social Club", 0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
        QString newID = generateRandomID();
        RegSetValueEx(hKey, "AccountID", 0, REG_SZ, (BYTE*)newID.toStdString().c_str(), newID.length() + 1);
        RegCloseKey(hKey);
        return true;
    }
    return false;
}

bool Spoofer::removeBans() {
    // Clear ban data by deleting registry keys or spoofing
    HKEY hKey;
    if (RegOpenKeyEx(HKEY_CURRENT_USER, "Software\\Rockstar Games\\GTA V", 0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
        RegDeleteValue(hKey, "BanData");
        RegCloseKey(hKey);
        return true;
    }
    return false;
}

bool Spoofer::spoofHardwareID() {
    // Spoof CPU and GPU IDs in registry
    HKEY hKey;
    if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, "HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", 0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
        QString newCPU = generateRandomID();
        RegSetValueEx(hKey, "ProcessorNameString", 0, REG_SZ, (BYTE*)newCPU.toStdString().c_str(), newCPU.length() + 1);
        RegCloseKey(hKey);
    }
    if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, "HARDWARE\\DEVICEMAP\\VIDEO", 0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
        QString newGPU = generateRandomID();
        RegSetValueEx(hKey, "GPUID", 0, REG_SZ, (BYTE*)newGPU.toStdString().c_str(), newGPU.length() + 1);
        RegCloseKey(hKey);
    }
    return true;
}

bool Spoofer::injectScript() {
    // Run external script
    QProcess process;
    process.start("cmd.exe", QStringList() << "/c" << "inject_script.bat");
    if (process.waitForFinished()) {
        return process.exitCode() == 0;
    }
    return false;
}

QString Spoofer::generateRandomID() {
    return QString::number(QRandomGenerator::global()->generate64(), 16);
}