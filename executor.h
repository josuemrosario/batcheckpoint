
#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <string>

class Executor {

public:

    // Executa um arquivo BAT e aguarda sua finalização.
    // Retorna o código de saída do processo.
    // Retorna -1 se não conseguir iniciar a execução.

    static int executarBAT(
        const std::string& bat,
        const std::string& diretorio
    );

};

#endif

