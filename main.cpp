
#include <iostream>
#include <string>

#include "checkpoint.h"

using namespace std;

// ==========================================
// EXIBIR AJUDA
// ==========================================

void exibirAjuda() {

    cout << endl;
    cout << "========================================" << endl;
    cout << "           BATCHECKPOINT v1.0           " << endl;
    cout << "========================================" << endl;

    cout << endl;
    cout << "COMANDOS DISPONIVEIS:" << endl;
    cout << endl;

    cout << "  batcheckpoint init <arquivo.json>" << endl;

    cout << "  batcheckpoint adicionar <json> <nome> <bat> [argumentos]" << endl;

    cout << "  batcheckpoint concluir <json> <nome>" << endl;

    cout << "  batcheckpoint status <json>" << endl;

    cout << "  batcheckpoint listar <json>" << endl;

    cout << "  batcheckpoint proximo <json>" << endl;

    cout << "  batcheckpoint executar <json>" << endl;

    cout << "  batcheckpoint executar-todos <json>" << endl;

    cout << endl;
    cout << "  batcheckpoint help" << endl;
    cout << endl;
}

// ==========================================
// PROGRAMA PRINCIPAL
// ==========================================

int main(int argc, char* argv[]) {

    try {

        // Verifica se foi informado algum comando

        if (argc < 2) {

            exibirAjuda();

            return 0;
        }

        string comando = argv[1];

        // ==================================
        // AJUDA
        // ==================================

        if (
            comando == "help" ||
            comando == "--help" ||
            comando == "-h"
        ) {

            exibirAjuda();

            return 0;
        }

        // ==================================
        // VALIDAR ARGUMENTOS
        // ==================================

        if (argc < 3) {

            cout << "ERRO: informe o arquivo JSON." << endl;

            exibirAjuda();

            return 1;
        }

        string arquivoJson = argv[2];

        // Instanciar gerenciador de checkpoints

        Checkpoint checkpoint(arquivoJson);

        // ==================================
        // INICIALIZAR
        // ==================================

        if (comando == "init") {

            checkpoint.inicializar();

        }

        // ==================================
        // ADICIONAR CHECKPOINT
        // ==================================

        else if (comando == "adicionar") {

            if (argc != 5 && argc != 6) {

                cout << "ERRO: parametros invalidos." << endl;

                cout << "Uso:" << endl;

                cout << "batcheckpoint adicionar "
                     << "<json> <nome> <bat> [argumentos]"
                     << endl;

                return 1;
            }

            string nome = argv[3];

            string bat = argv[4];

            string argumentos = "";

            // Verificar se foram informados argumentos

            if (argc == 6) {

                argumentos = argv[5];

            }

            checkpoint.adicionar(
                nome,
                bat,
                argumentos
            );

        }

        // ==================================
        // CONCLUIR CHECKPOINT
        // ==================================

        else if (comando == "concluir") {

            if (argc != 4) {

                cout << "ERRO: informe o nome do checkpoint."
                     << endl;

                return 1;
            }

            string nome = argv[3];

            checkpoint.concluir(nome);

        }

        // ==================================
        // CONSULTAR STATUS
        // ==================================

        else if (comando == "status") {

            checkpoint.status();

        }

        // ==================================
        // LISTAR CHECKPOINTS
        // ==================================

        else if (comando == "listar") {

            checkpoint.listar();

        }

        // ==================================
        // IDENTIFICAR PROXIMO BAT
        // ==================================

        else if (comando == "proximo") {

            checkpoint.proximo();

        }

        // ==================================
        // EXECUTAR PROXIMO BAT
        // ==================================

        else if (comando == "executar") {

            checkpoint.executar(false);

        }

        // ==================================
        // EXECUTAR TODOS OS BATS
        // ==================================

        else if (comando == "executar-todos") {

            checkpoint.executar(true);

        }

        // ==================================
        // COMANDO INVALIDO
        // ==================================

        else {

            cout << "ERRO: comando desconhecido: "
                 << comando << endl;

            exibirAjuda();

            return 1;
        }

    }

    catch (const exception& erro) {

        cerr << endl;
        cerr << "ERRO: " << erro.what() << endl;

        return 1;
    }

    return 0;
}

