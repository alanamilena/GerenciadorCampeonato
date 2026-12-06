#ifndef CAMPEONATO_HPP
#define CAMPEONATO_HPP

#include <map>
#include <list>
#include <vector>
#include <string>
#include "Time.hpp"
#include "Partida.hpp"

class Campeonato {
private:
    std::map<std::string, Time> times;
    std::list<Partida> partidas;
    
public:
    Campeonato() {}
    ~Campeonato() {}
    
    // Cadastra time: corta espaços das pontas e insere no campeonato.
    // Lança std::invalid_argument se o nome for vazio ou contiver ';'.
    // Lança std::runtime_error se já existir um time com esse nome.
    void cadastrarTime(const std::string& nome);
    
    // Retorna lista com nomes dos times em ordem alfabética (vêm do map)
    std::vector<std::string> listarTimes() const;

    // Retorna uma cópia do histórico de partidas, na ordem em que foram registradas
    std::vector<Partida> listarPartidas() const;
    
    // Registra uma partida. Valida todos os dados antes de alterar qualquer estatística:
    // se lançar exceção, nenhum time foi alterado e a partida não entra no histórico.
    // Lança std::invalid_argument se algum gol ou cartão for negativo
    // ou se os dois nomes se referirem ao mesmo time.
    // Lança std::runtime_error se um dos times não estiver cadastrado.
    void registrarPartida(const std::string& casa, const std::string& visitante,
                          int golsCasa, int golsVisitante,
                          int amarelosCasa, int vermelhosCasa,
                          int amarelosVisitante, int vermelhosVisitante);
    
    // Busca um time pelo nome (corta espaços das pontas). Se existir, copia para saida e retorna true.
    bool buscarTime(const std::string& nome, Time& saida) const;

    // Retorna todos os times ordenados pela classificação (std::sort + Time::operator<)
    std::vector<Time> classificacao() const;

    // Verifica se não há times cadastrados
    bool vazio() const;
};

#endif
