#include "ArquivoCampeonato.hpp"
#include <cstddef>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

// Quebra o texto nos separadores. Campos vazios são mantidos:
// "a;b;" vira {"a", "b", ""} (assim a contagem de campos detecta o ';' sobrando).
static std::vector<std::string> dividir(const std::string& texto, char separador) {
    std::vector<std::string> campos;
    std::size_t inicio = 0;
    while (true) {
        std::size_t pos = texto.find(separador, inicio);
        if (pos == std::string::npos) {
            campos.push_back(texto.substr(inicio)); // último campo
            break;
        }
        campos.push_back(texto.substr(inicio, pos - inicio));
        inicio = pos + 1;
    }
    return campos;
}

// Converte um texto em int. Só aceita dígitos, com '-' opcional na frente.
// Retorna false para texto vazio, letras, espaços, decimais ou número grande demais.
static bool converterInteiro(const std::string& texto, int& valor) {
    if (texto.empty()) {
        return false;
    }
    std::size_t i = 0;
    if (texto[0] == '-') {
        i = 1;
    }
    if (i >= texto.size()) {
        return false; // só o '-'
    }
    for (; i < texto.size(); ++i) {
        if (texto[i] < '0' || texto[i] > '9') {
            return false;
        }
    }
    std::istringstream conversor(texto);
    int v = 0;
    if (!(conversor >> v)) {
        return false; // não coube em um int
    }
    valor = v;
    return true;
}

// Monta o começo das mensagens de erro de formato: "Linha 3: "
static std::string prefixoDaLinha(int numeroLinha) {
    std::ostringstream texto;
    texto << "Linha " << numeroLinha << ": ";
    return texto.str();
}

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

Campeonato ArquivoCampeonato::carregar() const {
    // 1) Abre o arquivo para leitura.
    std::ifstream arquivo(caminho_.c_str());
    if (!arquivo) {
        throw std::runtime_error("Nao foi possivel abrir o arquivo para leitura.");
    }

    // 2) Tudo é montado em um Campeonato novo e local: se algo der errado no meio,
    //    a função é abandonada e ele é descartado (nada pela metade sai daqui).
    Campeonato camp;

    // 3) Lê uma linha por vez.
    std::string linha;
    int numeroLinha = 0;
    while (std::getline(arquivo, linha)) {
        ++numeroLinha;

        // arquivos que passaram pelo Windows podem terminar a linha com '\r'
        if (!linha.empty() && linha[linha.size() - 1] == '\r') {
            linha.erase(linha.size() - 1);
        }

        if (linha.empty()) {
            throw std::invalid_argument(prefixoDaLinha(numeroLinha) + "linha vazia.");
        }

        std::vector<std::string> campos = dividir(linha, ';');

        if (campos[0] == "TIME") {
            // TIME;nome  -> 2 campos
            if (campos.size() != 2) {
                throw std::invalid_argument(prefixoDaLinha(numeroLinha) +
                                            "registro TIME deve ter 2 campos (TIME;nome).");
            }
            camp.cadastrarTime(campos[1]);

        } else if (campos[0] == "PARTIDA") {
            // PARTIDA;casa;visitante;6 números  -> 9 campos
            if (campos.size() != 9) {
                throw std::invalid_argument(prefixoDaLinha(numeroLinha) +
                                            "registro PARTIDA deve ter 9 campos.");
            }
            int numeros[6] = {0, 0, 0, 0, 0, 0};
            for (int i = 0; i < 6; ++i) {
                if (!converterInteiro(campos[3 + i], numeros[i])) {
                    throw std::invalid_argument(prefixoDaLinha(numeroLinha) +
                                                "valor numerico invalido.");
                }
            }
            camp.registrarPartida(campos[1], campos[2],
                                  numeros[0], numeros[1],
                                  numeros[2], numeros[3],
                                  numeros[4], numeros[5]);

        } else {
            throw std::invalid_argument(prefixoDaLinha(numeroLinha) +
                                        "tipo de registro desconhecido.");
        }
    }

    // 4) A leitura para no fim do arquivo (normal) ou por falha de verdade (badbit).
    if (arquivo.bad()) {
        throw std::runtime_error("Falha ao ler o arquivo.");
    }

    return camp;
}
