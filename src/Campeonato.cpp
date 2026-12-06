#include "Campeonato.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>

// Função auxiliar para cortar espaços das pontas
static std::string trim(const std::string& s) {
    if (s.empty()) return s;
    size_t inicio = 0;
    size_t fim = s.size();
    // Remove espaços do início
    while (inicio < fim && (s[inicio] == ' ' || s[inicio] == '\t' || s[inicio] == '\r' || s[inicio] == '\n')) {
        ++inicio;
    }
    // Remove espaços do fim
    while (fim > inicio && (s[fim - 1] == ' ' || s[fim - 1] == '\t' || s[fim - 1] == '\r' || s[fim - 1] == '\n')) {
        --fim;
    }
    if (inicio >= fim) return std::string();
    return s.substr(inicio, fim - inicio);
}

void Campeonato::cadastrarTime(const std::string& nome) {
    std::string nomeCortado = trim(nome);
    if (nomeCortado.empty()) {
        // nome errado por si só: invalid_argument
        throw std::invalid_argument("Nome do time invalido.");
    }
    if (nomeCortado.find(';') != std::string::npos) {
        // o ';' separa os campos do arquivo de dados (Unidade 3)
        throw std::invalid_argument("Nome do time nao pode conter ponto e virgula.");
    }
    // Verifica duplicado
    std::map<std::string, Time>::iterator it = times.find(nomeCortado);
    if (it != times.end()) {
        // nome válido, mas conflita com o estado atual: runtime_error
        throw std::runtime_error("Time ja esta cadastrado.");
    }
    // Insere: chave = nome cortado, valor = Time(nome cortado)
    times.insert(std::make_pair(nomeCortado, Time(nomeCortado)));
}

std::vector<std::string> Campeonato::listarTimes() const {
    std::vector<std::string> lista;
    lista.clear();
    // map mantém chaves em ordem alfabética
    for (std::map<std::string, Time>::const_iterator it = times.begin(); it != times.end(); ++it) {
        lista.push_back(it->first);
    }
    return lista;
}

std::vector<Partida> Campeonato::listarPartidas() const {
    std::vector<Partida> historico;
    // a list guarda as partidas na ordem em que foram registradas
    for (std::list<Partida>::const_iterator it = partidas.begin(); it != partidas.end(); ++it) {
        historico.push_back(*it); // copia cada Partida para o vector
    }
    return historico;
}

void Campeonato::registrarPartida(const std::string& casa, const std::string& visitante,
                                  int golsCasa, int golsVisitante,
                                  int amarelosCasa, int vermelhosCasa,
                                  int amarelosVisitante, int vermelhosVisitante) {
    // 1) Valida os dados numéricos: nada de gols ou cartões negativos.
    if (golsCasa < 0 || golsVisitante < 0 ||
        amarelosCasa < 0 || vermelhosCasa < 0 ||
        amarelosVisitante < 0 || vermelhosVisitante < 0) {
        throw std::invalid_argument("Gols e cartoes nao podem ser negativos.");
    }

    // 2) Corta os espaços das pontas dos nomes, como no cadastro.
    std::string casaCortada = trim(casa);
    std::string visitanteCortado = trim(visitante);

    // 3) Confere se os dois times estão cadastrados.
    std::map<std::string, Time>::iterator itCasa = times.find(casaCortada);
    std::map<std::string, Time>::iterator itVisitante = times.find(visitanteCortado);
    if (itCasa == times.end() || itVisitante == times.end()) {
        // depende do estado do campeonato (quem está cadastrado): runtime_error
        throw std::runtime_error("Time nao encontrado.");
    }

    // 4) Um time não pode jogar contra ele mesmo.
    if (casaCortada == visitanteCortado) {
        throw std::invalid_argument("Uma partida nao pode ser entre o mesmo time.");
    }

    // Só chega aqui se todas as validações passaram: agora sim altera as estatísticas.
    // O time da casa marca golsCasa e sofre golsVisitante; o visitante é o inverso.
    itCasa->second.atualizar(golsCasa, golsVisitante, amarelosCasa, vermelhosCasa);
    itVisitante->second.atualizar(golsVisitante, golsCasa, amarelosVisitante, vermelhosVisitante);

    // Guarda o confronto no histórico.
    partidas.push_back(Partida(casaCortada, visitanteCortado,
                               golsCasa, golsVisitante,
                               amarelosCasa, vermelhosCasa,
                               amarelosVisitante, vermelhosVisitante));
}

bool Campeonato::vazio() const {
    return times.empty();
}

bool Campeonato::buscarTime(const std::string& nome, Time& saida) const {
    std::string nomeCortado = trim(nome);
    std::map<std::string, Time>::const_iterator it = times.find(nomeCortado);
    if (it == times.end()) {
        return false; // time não encontrado
    }
    saida = it->second; // copia o time para a saída
    return true;
}

std::vector<Time> Campeonato::classificacao() const {
    std::vector<Time> tabela;
    for (std::map<std::string, Time>::const_iterator it = times.begin();
         it != times.end(); ++it) {
        tabela.push_back(it->second); // copia cada Time do map para o vector
    }
    // std::sort usa o operator< do Time, sem lambda.
    std::sort(tabela.begin(), tabela.end());
    return tabela;
}
