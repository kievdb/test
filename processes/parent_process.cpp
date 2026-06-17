// parent_process.cpp
#include "../headers/parent_process.h"
#include <windows.h>
#include <tlhelp32.h>
#include <iostream>
#include <unordered_map>
#include <string>

void list_parent_processes() {
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); // Crea un snapshot de todos los procesos en ejecución
    if (hSnapshot == INVALID_HANDLE_VALUE) { // Verifica si el snapshot se creó correctamente
        std::wcerr << L"Error al crear snapshot." << std::endl;
        return;
    }

    PROCESSENTRY32W pe32;
    pe32.dwSize = sizeof(pe32);

    std::unordered_map<DWORD, std::wstring> processMap; // Mapa para almacenar PID -> Nombre del proceso

    // Primer recorrido: llenar el mapa PID -> Nombre
    if (Process32FirstW(hSnapshot, &pe32)) {
        do {
            processMap[pe32.th32ProcessID] = pe32.szExeFile; // Almacena el nombre del proceso con su PID como clave
        } while (Process32NextW(hSnapshot, &pe32));
    }

    // Reiniciar la estructura para segundo recorrido
    pe32.dwSize = sizeof(pe32);

    // Segundo recorrido: imprimir procesos y resolver nombre del padre
    if (Process32FirstW(hSnapshot, &pe32)) { 
        do {
            std::wcout << L"PID: " << pe32.th32ProcessID << std::endl;
            std::wcout << L"PPID: " << pe32.th32ParentProcessID << std::endl;
            std::wcout << L"Nombre: " << pe32.szExeFile << std::endl;

            auto it = processMap.find(pe32.th32ParentProcessID); // Busca el nombre del proceso padre usando el PPID
            if (it != processMap.end()) { // Si se encuentra el PPID en el mapa, imprime el nombre del proceso padre
                std::wcout << L"Padre: " << it->second << std::endl; // Imprime el nombre del proceso padre
            } else {
                std::wcout << L"Padre: (no encontrado)" << std::endl;
            }

            std::wcout << L"-----------------------------" << std::endl;
        } while (Process32NextW(hSnapshot, &pe32)); // Continúa iterando hasta que no haya más procesos
    }

    CloseHandle(hSnapshot);
}