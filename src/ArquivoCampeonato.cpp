#include "ArquivoCampeonato.hpp"
#include <cstddef>
#include <fstream>
#include <stdexcept>
#include <vector>

ArquivoCampeonato::ArquivoCampeonato(const std::string& caminho)
    : caminho_(caminho) {
}

bool ArquivoCampeonato::existe() const {
    std::ifstream arquivo(caminho_.c_str());
    return arquivo.good();
}

void ArquivoCampeonato::salvar(const Campeonato& camp) const {
    // 1) Abre o arquivo para escrita (apaga o conteúdo antigo, se houver).
    std::ofstream arquivo(caminho_.c_str());
    if (!arquivo) {
        throw std::runtime_error("Nao foi possivel abrir o arquivo para gravacao.");
    }

    // 2) Uma linha por time: TIME;nome
    std::vector<std::string> times = camp.listarTimes();
    for (std::size_t i = 0; i < times.size(); ++i) {
        arquivo << "TIME;" << times[i] << '\n';
    }

    // 3) Uma linha por partida, na ordem em que foram registradas.
    std::vector<Partida> partidas = camp.listarPartidas();
    for (std::size_t i = 0; i < partidas.size(); ++i) {
        const Partida& p = partidas[i];
        arquivo << "PARTIDA;" << p.casa()
                << ';' << p.visitante()
                << ';' << p.golsCasa()
                << ';' << p.golsVisitante()
                << ';' << p.amarelosCasa()
                << ';' << p.vermelhosCasa()
                << ';' << p.amarelosVisitante()
                << ';' << p.vermelhosVisitante()
                << '\n';
    }

    // 4) Fecha e confere se a gravação deu certo (ex.: disco cheio).
    arquivo.close();
    if (arquivo.fail()) {
        throw std::runtime_error("Falha ao gravar o arquivo.");
    }
}
