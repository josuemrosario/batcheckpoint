
#include "executor.h"

#include <windows.h>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int Executor::executarBAT(
    const string& bat,
    const string& diretorio,
    const string& argumentos
) {

    // Montar comando de execução
    string comando =
        "cmd.exe /d /s /c \"\"" +
        bat +
        "\" " +
        argumentos +
        "\"";

    // Converter comando para buffer modificável
    vector<char> buffer(
        comando.begin(),
        comando.end()
    );

    buffer.push_back('\0');

    // Estruturas do Windows
    STARTUPINFOA startup = {};
    PROCESS_INFORMATION processo = {};

    startup.cb = sizeof(startup);

    cout << "\nExecutando BAT: " << bat << endl;

    if (!argumentos.empty()) {
        cout << "Argumentos: " << argumentos << endl;
    }

    // Criar processo
    BOOL criado = CreateProcessA(
        NULL,
        buffer.data(),
        NULL,
        NULL,
        FALSE,
        0,
        NULL,
        diretorio.c_str(),
        &startup,
        &processo
    );

    // Verificar criação
    if (!criado) {

        DWORD erro = GetLastError();

        cerr << "Erro ao iniciar BAT." << endl;
        cerr << "Codigo Windows: " << erro << endl;

        return -1;
    }

    // Aguardar finalização
    WaitForSingleObject(
        processo.hProcess,
        INFINITE
    );

    // Capturar código de saída
    DWORD codigoSaida = 0;

    GetExitCodeProcess(
        processo.hProcess,
        &codigoSaida
    );

    // Liberar recursos
    CloseHandle(processo.hProcess);
    CloseHandle(processo.hThread);

    cout << "BAT finalizado." << endl;
    cout << "Codigo de saida: "
         << codigoSaida << endl;

    return static_cast<int>(codigoSaida);
}

