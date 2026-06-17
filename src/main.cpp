#include "../headers/filesystem__utils.h"
#include "../headers/parent_process.h"
#include "../headers/createsnapshot32.h"

#include <filesystem>
#include <windows.h>

namespace fs = std::filesystem;

// Función principal que lista el contenido de un directorio dado como argumento o el directorio actual si no se proporciona ninguno
int main(int argc, char* argv[]){
    // Si se proporciona un argumento, úsalo como ruta de inicio; de lo contrario, usa el directorio actual
    fs::path start_path = argc > 1 ? argv[1] : fs::current_path();
    list_directory(start_path);
    list_parent_processes();


    return 0;
}