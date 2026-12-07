#ifndef ARQUIVOCAMPEONATO_HPP
#define ARQUIVOCAMPEONATO_HPP

#include <string>
#include "Campeonato.hpp"

// Cuida do arquivo de texto onde os dados do campeonato ficam guardados.
// Formato: uma linha por registro, campos separados por ';'.
//   TIME;nome
//   PARTIDA;casa;visitante;golsCasa;golsVisitante;amarelosCasa;vermelhosCasa;amarelosVisitante;vermelhosVisitante
// Só times e partidas são gravados; as estatísticas são recalculadas ao carregar.
class ArquivoCampeonato {
public:
    // Guarda o caminho do arquivo (não abre nada ainda).
    ArquivoCampeonato(const std::string& caminho);

    // Retorna true se o arquivo existe e pode ser aberto para leitura.
    bool existe() const;

    // Grava o campeonato no arquivo, substituindo o conteúdo anterior.
    // Lança std::runtime_error se não conseguir abrir ou gravar o arquivo.
    void salvar(const Campeonato& camp) const;

    // Lê o arquivo e reconstrói os dados em um Campeonato NOVO (nenhum outro é alterado).
    // Cada TIME é cadastrado e cada PARTIDA é registrada, então as estatísticas são
    // recalculadas do zero e nada é somado duas vezes. Arquivo vazio = campeonato vazio.
    // Lança std::runtime_error se não conseguir abrir ou ler o arquivo.
    // Lança std::invalid_argument se o formato de uma linha estiver errado
    // (a mensagem informa o número da linha).
    // Deixa passar as exceções de Campeonato::cadastrarTime e registrarPartida
    // (ex.: time duplicado, partida com time que não existe).
    Campeonato carregar() const;

private:
    std::string caminho_;
};

#endif
