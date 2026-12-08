#include "Campeonato.hpp"
#include "ArquivoCampeonato.hpp"
#include "interface.hpp"
#include <string>

int main(int argc, char* argv[]) {
    Campeonato camp;

    std::string caminho = "campeonato.txt";

    // Permite informar outro arquivo pela linha de comando.
    if (argc > 1) {
        caminho = argv[1];
    }

    ArquivoCampeonato arquivo(caminho);

    interface::executar(camp, arquivo);

    return 0;
}
