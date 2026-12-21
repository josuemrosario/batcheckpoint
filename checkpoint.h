
#ifndef CHECKPOINT_H
#define CHECKPOINT_H

#include <string>
#include "json.hpp"

using json = nlohmann::json;

class Checkpoint {

private:

    json dados;

    std::string arquivo;

public:

    // Construtor
    Checkpoint(const std::string& arquivo);

    // Criar arquivo JSON
    void inicializar();

    // Cadastrar checkpoint
	void adicionar(
	    const std::string& nome,
	    const std::string& bat,
	    const std::string& argumentos = ""
	);    
    

    // Marcar checkpoint como concluído
    void concluir(const std::string& nome);

    // Consultar situação atual
    void status();

    // Listar checkpoints
    void listar();

    // Identificar próximo BAT
    void proximo();

    // Retornar caminho do próximo BAT
    std::string obterProximoBAT();

    // Executar próximo ou todos os BATs
    void executar(bool todos);

};

#endif

