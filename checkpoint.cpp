
#include "checkpoint.h"
#include "executor.h"

#include <iostream>
#include <fstream>
#include <stdexcept>
#include <windows.h>

using namespace std;

// ==========================================
// FUNCOES AUXILIARES DE CAMINHO
// ==========================================

// Verificar se arquivo existe

bool existeArquivo(const string& caminho) {

    DWORD atributos = GetFileAttributesA(caminho.c_str());

    return atributos != INVALID_FILE_ATTRIBUTES;
}

// Obter caminho absoluto

string caminhoAbsoluto(const string& caminho) {

    char buffer[MAX_PATH];

    DWORD tamanho = GetFullPathNameA(
        caminho.c_str(),
        MAX_PATH,
        buffer,
        NULL
    );

    if (tamanho == 0 || tamanho >= MAX_PATH) {

        throw runtime_error(
            "Erro ao obter caminho absoluto."
        );

    }

    return string(buffer);
}

// Obter diretorio do arquivo

string obterDiretorio(const string& caminho) {

    string absoluto = caminhoAbsoluto(caminho);

    size_t posicao = absoluto.find_last_of("\\/");

    if (posicao == string::npos) {
        return ".";
    }

    return absoluto.substr(0, posicao);
}

// Combinar diretorio e arquivo

string combinarCaminho(
    const string& diretorio,
    const string& arquivo
) {

    if (
        arquivo.find(':') != string::npos ||
        arquivo[0] == '\\' ||
        arquivo[0] == '/'
    ) {

        return arquivo;

    }

    return diretorio + "\\" + arquivo;
}

// ==========================================
// CONSTRUTOR
// ==========================================

Checkpoint::Checkpoint(const string& arquivo) {

    this->arquivo = arquivo;

}

// ==========================================
// INICIALIZAR CHECKPOINT
// ==========================================

void Checkpoint::inicializar() {

    if (existeArquivo(arquivo)) {

        throw runtime_error(
            "O arquivo de checkpoint ja existe."
        );

    }

    json dadosIniciais = {

        {"checkpointatual", nullptr},

        {"checkpoints", json::array()}

    };

    ofstream saida(arquivo.c_str());

    if (!saida.is_open()) {

        throw runtime_error(
            "Nao foi possivel criar o arquivo JSON."
        );

    }

    saida << dadosIniciais.dump(4) << endl;

    saida.close();

    cout << "Checkpoint criado com sucesso!" << endl;

}

// ==========================================
// ADICIONAR CHECKPOINT
// ==========================================

void Checkpoint::adicionar(
    const string& nome,
    const string& bat,
    const string& argumentos
) {

    ifstream entrada(arquivo.c_str());

    if (!entrada.is_open()) {

        throw runtime_error(
            "Arquivo JSON nao encontrado."
        );

    }

    entrada >> dados;

    entrada.close();

    // Verificar nome duplicado

    for (const auto& cp : dados["checkpoints"]) {

        if (cp["nome"] == nome) {

            throw runtime_error(
                "Checkpoint ja cadastrado."
            );

        }

    }

    // Cadastrar checkpoint

    dados["checkpoints"].push_back({

        {"nome", nome},

        {"bat", bat},

        {"argumentos", argumentos},

        {"concluido", false}

    });

    // Salvar JSON

    ofstream saida(arquivo.c_str());

    if (!saida.is_open()) {

        throw runtime_error(
            "Erro ao salvar arquivo JSON."
        );

    }

    saida << dados.dump(4) << endl;

    saida.close();

    cout << "Checkpoint cadastrado: "
         << nome << endl;

}

// ==========================================
// CONCLUIR CHECKPOINT
// ==========================================

void Checkpoint::concluir(const string& nome) {

    ifstream entrada(arquivo.c_str());

    if (!entrada.is_open()) {

        throw runtime_error(
            "Arquivo JSON nao encontrado."
        );

    }

    entrada >> dados;

    entrada.close();

    bool encontrado = false;

    // Procurar checkpoint

    for (auto& cp : dados["checkpoints"]) {

        if (cp["nome"] == nome) {

            cp["concluido"] = true;

            encontrado = true;

            break;

        }

    }

    if (!encontrado) {

        throw runtime_error(
            "Checkpoint nao encontrado."
        );

    }

    // Atualizar ultimo checkpoint sequencial

    dados["checkpointatual"] = nullptr;

    for (const auto& cp : dados["checkpoints"]) {

        if (!cp["concluido"].get<bool>()) {

            break;

        }

        dados["checkpointatual"] = cp["nome"];

    }

    // Salvar JSON

    ofstream saida(arquivo.c_str());

    if (!saida.is_open()) {

        throw runtime_error(
            "Erro ao salvar checkpoint."
        );

    }

    saida << dados.dump(4) << endl;

    saida.close();

    cout << "Checkpoint concluido: "
         << nome << endl;

}

// ==========================================
// OBTER PROXIMO BAT
// ==========================================

string Checkpoint::obterProximoBAT() {

    ifstream entrada(arquivo.c_str());

    if (!entrada.is_open()) {

        throw runtime_error(
            "Arquivo JSON nao encontrado."
        );

    }

    entrada >> dados;

    entrada.close();

    for (const auto& cp : dados["checkpoints"]) {

        if (!cp["concluido"].get<bool>()) {

            return cp["bat"].get<string>();

        }

    }

    return "";

}

// ==========================================
// MOSTRAR PROXIMO BAT
// ==========================================

void Checkpoint::proximo() {

    string bat = obterProximoBAT();

    if (bat.empty()) {

        cout << "Todos os checkpoints foram concluidos."
             << endl;

    } else {

        cout << "Proximo BAT: "
             << bat << endl;

    }

}

// ==========================================
// MOSTRAR STATUS
// ==========================================

void Checkpoint::status() {

    ifstream entrada(arquivo.c_str());

    if (!entrada.is_open()) {

        throw runtime_error(
            "Arquivo JSON nao encontrado."
        );

    }

    entrada >> dados;

    entrada.close();

    cout << endl;
    cout << "====================================" << endl;
    cout << "       BATCHECKPOINT - STATUS       " << endl;
    cout << "====================================" << endl;

    cout << endl;
    cout << "Checkpoint atual: ";

    if (dados["checkpointatual"].is_null()) {

        cout << "Nenhum" << endl;

    } else {

        cout << dados["checkpointatual"] << endl;

    }

    listar();

}

// ==========================================
// LISTAR CHECKPOINTS
// ==========================================

void Checkpoint::listar() {

    ifstream entrada(arquivo.c_str());

    if (!entrada.is_open()) {

        throw runtime_error(
            "Arquivo JSON nao encontrado."
        );

    }

    entrada >> dados;

    entrada.close();

    cout << endl;
    cout << "CHECKPOINTS CADASTRADOS" << endl;
    cout << "------------------------------------" << endl;

    for (const auto& cp : dados["checkpoints"]) {

        bool concluido = cp["concluido"].get<bool>();

        cout << (concluido ? "[OK] " : "[PENDENTE] ");

        cout << cp["nome"].get<string>() << endl;

        cout << "BAT: "
             << cp["bat"].get<string>() << endl;

        // Exibir argumentos, quando existirem

        string argumentos = cp.value(
            "argumentos",
            string("")
        );

        if (!argumentos.empty()) {

            cout << "ARGUMENTOS: "
                 << argumentos << endl;

        }

        cout << "------------------------------------" << endl;

    }

}

// ==========================================
// EXECUTAR BAT
// ==========================================

void Checkpoint::executar(bool todos) {

    string diretorio = obterDiretorio(arquivo);

    while (true) {

        // Carregar estado atualizado

        ifstream entrada(arquivo.c_str());

        if (!entrada.is_open()) {

            throw runtime_error(
                "Arquivo JSON nao encontrado."
            );

        }

        entrada >> dados;

        entrada.close();

        bool encontrou = false;

        string nome;
        string bat;
        string argumentos;

        // Procurar primeiro checkpoint pendente

        for (const auto& cp : dados["checkpoints"]) {

            if (!cp["concluido"].get<bool>()) {

                nome = cp["nome"].get<string>();

                bat = cp["bat"].get<string>();

                // Campo opcional: compatibilidade com JSON antigo

                argumentos = cp.value(
                    "argumentos",
                    string("")
                );

                encontrou = true;

                break;

            }

        }

        if (!encontrou) {

            cout << endl;
            cout << "Todos os checkpoints foram concluidos!"
                 << endl;

            return;

        }

        // Resolver caminho do BAT

        string caminhoBAT = combinarCaminho(
            diretorio,
            bat
        );

        if (!existeArquivo(caminhoBAT)) {

            cerr << endl;
            cerr << "BAT nao encontrado: "
                 << caminhoBAT << endl;

            return;

        }

        cout << endl;
        cout << "====================================" << endl;
        cout << "EXECUTANDO CHECKPOINT: " << nome << endl;
        cout << "====================================" << endl;

        // Executar BAT com argumentos

        int resultado = Executor::executarBAT(
            caminhoBAT,
            diretorio,
            argumentos
        );

        // Verificar resultado

        if (resultado != 0) {

            cerr << endl;
            cerr << "Falha na execucao do BAT." << endl;

            cerr << "Codigo de saida: "
                 << resultado << endl;

            cerr << "Checkpoint nao concluido." << endl;

            return;

        }

        // Registrar conclusao automaticamente

        concluir(nome);

        cout << "Checkpoint registrado com sucesso!"
             << endl;

        // Executar somente um BAT

        if (!todos) {

            return;

        }

    }

}

