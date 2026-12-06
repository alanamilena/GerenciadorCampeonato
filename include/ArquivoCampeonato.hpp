#ifndef ARQUIVOCAMPEONATO_HPP
#define ARQUIVOCAMPEONATO_HPP

#include <string>
#include "Campeonato.hpp"

// Cuida do arquivo de texto onde os dados do campeonato ficam guardados.
// Formato: uma linha por registro, campos separados por ';'.
//   TIME;nome
//   PARTIDA;casa;visitante;golsCasa;golsVisitante;amarelosCasa;vermelhosCasa;amarelosVisitante;vermelhosVisitante
//  Só times e partidas são gravados; as estatísticas não são armazenadas.
class ArquivoCampeonato {
public:
    // Guarda o caminho do arquivo (não abre nada ainda).
    ArquivoCampeonato(const std::string& caminho);

    // Retorna true se o arquivo existe e pode ser aberto para leitura.
    bool existe() const;

    // Grava o campeonato no arquivo, substituindo o conteúdo anterior.
    // Lança std::runtime_error se não conseguir abrir ou gravar o arquivo.
    void salvar(const Campeonato& camp) const;

private:
    std::string caminho_;
};

#endif
