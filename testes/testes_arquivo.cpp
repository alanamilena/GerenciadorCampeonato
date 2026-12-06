#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "ArquivoCampeonato.hpp"
#include "Campeonato.hpp"

int falhas = 0;

// Arquivo temporário usado pelos testes (apagado no fim de cada teste).
const std::string ARQUIVO_TESTE = "teste_arquivo_temporario.txt";

void verificar(const std::string& descricao, int esperado, int obtido) {
    if (esperado == obtido) {
        std::cout << "[OK]    " << descricao << std::endl;
    } else {
        std::cout << "[FALHA] " << descricao
                  << " (esperado: " << esperado
                  << ", obtido: " << obtido << ")" << std::endl;
        ++falhas;
    }
}

void verificarTexto(const std::string& descricao,
                    const std::string& esperado,
                    const std::string& obtido) {
    if (esperado == obtido) {
        std::cout << "[OK]    " << descricao << std::endl;
    } else {
        std::cout << "[FALHA] " << descricao
                  << " (esperado: \"" << esperado
                  << "\", obtido: \"" << obtido << "\")" << std::endl;
        ++falhas;
    }
}

// Lê o arquivo de texto e devolve suas linhas (sem o '\n' do fim).
std::vector<std::string> lerLinhas(const std::string& caminho) {
    std::vector<std::string> linhas;
    std::ifstream arquivo(caminho.c_str());
    std::string linha;
    while (std::getline(arquivo, linha)) {
        linhas.push_back(linha);
    }
    return linhas;
}

// Lê o arquivo inteiro como um único texto (para conferir os '\n').
std::string lerTudo(const std::string& caminho) {
    std::ifstream arquivo(caminho.c_str());
    std::string texto;
    std::string linha;
    while (std::getline(arquivo, linha)) {
        texto += linha + "\n";
    }
    return texto;
}

// Tenta salvar e informa qual exceção (se alguma) saiu.
const int NENHUMA = 0;
const int RUNTIME_ERROR = 2;
const int OUTRA = 3;

int tentarSalvar(const ArquivoCampeonato& arquivo, const Campeonato& camp, std::string& mensagem) {
    mensagem = "";
    try {
        arquivo.salvar(camp);
        return NENHUMA;
    } catch (const std::runtime_error& e) {
        mensagem = e.what();
        return RUNTIME_ERROR;
    } catch (...) {
        return OUTRA;
    }
}

void testarCampeonatoVazio() {
    std::cout << "Teste 1: campeonato vazio gera arquivo vazio" << std::endl;

    Campeonato camp;
    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    std::string msg;
    verificar("salvar campeonato vazio nao lanca excecao", NENHUMA, tentarSalvar(arquivo, camp, msg));
    verificar("arquivo foi criado", 1, arquivo.existe() ? 1 : 0);
    verificar("arquivo nao tem linhas", 0, static_cast<int>(lerLinhas(ARQUIVO_TESTE).size()));

    std::remove(ARQUIVO_TESTE.c_str());
}

void testarSoTimes() {
    std::cout << "Teste 2: so times (uma linha TIME por time, em ordem alfabetica)" << std::endl;

    Campeonato camp;
    camp.cadastrarTime("Vasco");
    camp.cadastrarTime("Flamengo");
    camp.cadastrarTime("Botafogo");

    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    std::string msg;
    verificar("salvar nao lanca excecao", NENHUMA, tentarSalvar(arquivo, camp, msg));

    std::vector<std::string> linhas = lerLinhas(ARQUIVO_TESTE);
    verificar("3 linhas", 3, static_cast<int>(linhas.size()));

if (linhas.size() >= 3) {
    verificarTexto("linha 1", "TIME;Botafogo", linhas[0]);
    verificarTexto("linha 2", "TIME;Flamengo", linhas[1]);
    verificarTexto("linha 3", "TIME;Vasco", linhas[2]);
}
    std::remove(ARQUIVO_TESTE.c_str());
}

void testarTimesEPartidas() {
    std::cout << "Teste 3: times e partidas (estatisticas nao sao gravadas)" << std::endl;

    Campeonato camp;
    camp.cadastrarTime("Flamengo");
    camp.cadastrarTime("Vasco");
    camp.registrarPartida("Flamengo", "Vasco", 2, 1, 1, 0, 2, 1);

    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    std::string msg;
    verificar("salvar nao lanca excecao", NENHUMA, tentarSalvar(arquivo, camp, msg));

    std::vector<std::string> linhas = lerLinhas(ARQUIVO_TESTE);
    verificar("3 linhas (2 times + 1 partida)", 3, static_cast<int>(linhas.size()));

if (linhas.size() >= 3) {
    verificarTexto("linha 1", "TIME;Flamengo", linhas[0]);
    verificarTexto("linha 2", "TIME;Vasco", linhas[1]);
    verificarTexto("linha 3", "PARTIDA;Flamengo;Vasco;2;1;1;0;2;1", linhas[2]);
}
    std::remove(ARQUIVO_TESTE.c_str());
}

void testarVariasPartidasEmOrdem() {
    std::cout << "Teste 4: varias partidas ficam na ordem do registro" << std::endl;

    Campeonato camp;
    camp.cadastrarTime("Alfa");
    camp.cadastrarTime("Bravo");
    camp.registrarPartida("Bravo", "Alfa", 0, 0, 0, 0, 0, 0);
    camp.registrarPartida("Alfa", "Bravo", 3, 2, 4, 1, 5, 0);

    // uma partida invalida nao pode ir para o arquivo
    try {
        camp.registrarPartida("Alfa", "Bravo", -1, 0, 0, 0, 0, 0);
    } catch (const std::exception&) {
    }

    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    std::string msg;
    verificar("salvar nao lanca excecao", NENHUMA, tentarSalvar(arquivo, camp, msg));

    std::vector<std::string> linhas = lerLinhas(ARQUIVO_TESTE);
    verificar("4 linhas (2 times + 2 partidas)", 4, static_cast<int>(linhas.size()));

if (linhas.size() >= 4) {
    verificarTexto("1a partida", "PARTIDA;Bravo;Alfa;0;0;0;0;0;0", linhas[2]);
    verificarTexto("2a partida", "PARTIDA;Alfa;Bravo;3;2;4;1;5;0", linhas[3]);
}
    std::remove(ARQUIVO_TESTE.c_str());
}

void testarNomesComEspacoEAcento() {
    std::cout << "Teste 5: nomes com espaco e acento, e espacos das pontas cortados" << std::endl;

    Campeonato camp;
    camp.cadastrarTime("  São Paulo  ");
    camp.cadastrarTime("Atlético Mineiro");
    camp.registrarPartida("São Paulo", "Atlético Mineiro", 1, 0, 0, 0, 0, 0);

    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    std::string msg;
    verificar("salvar nao lanca excecao", NENHUMA, tentarSalvar(arquivo, camp, msg));

    std::vector<std::string> linhas = lerLinhas(ARQUIVO_TESTE);
    verificar("3 linhas", 3, static_cast<int>(linhas.size()));

if (linhas.size() >= 3) {
    verificarTexto("time com acento e espaco", "TIME;Atlético Mineiro", linhas[0]);
    verificarTexto("time sem espacos nas pontas", "TIME;São Paulo", linhas[1]);
    verificarTexto("partida com nomes completos", "PARTIDA;São Paulo;Atlético Mineiro;1;0;0;0;0;0", linhas[2]);
}

    std::remove(ARQUIVO_TESTE.c_str());
}

void testarCadaLinhaTerminaComQuebra() {
    std::cout << "Teste 6: cada registro termina com quebra de linha" << std::endl;

    Campeonato camp;
    camp.cadastrarTime("Alfa");
    camp.cadastrarTime("Bravo");
    camp.registrarPartida("Alfa", "Bravo", 1, 1, 0, 0, 0, 0);

    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    std::string msg;
   verificar("salvar nao lanca excecao", NENHUMA, tentarSalvar(arquivo, camp, msg));

    verificarTexto("conteudo exato do arquivo",
                   "TIME;Alfa\nTIME;Bravo\nPARTIDA;Alfa;Bravo;1;1;0;0;0;0\n",
                   lerTudo(ARQUIVO_TESTE));

    std::remove(ARQUIVO_TESTE.c_str());
}

void testarRegravarSubstituiOConteudo() {
    std::cout << "Teste 7: salvar de novo substitui o conteudo anterior" << std::endl;

    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    std::string msg;

    Campeonato grande;
    grande.cadastrarTime("Alfa");
    grande.cadastrarTime("Bravo");
    grande.cadastrarTime("Charlie");
    grande.registrarPartida("Alfa", "Bravo", 1, 0, 0, 0, 0, 0);
    verificar("1o salvamento nao lanca excecao", NENHUMA, tentarSalvar(arquivo, grande, msg));
    verificar("1a gravacao: 4 linhas", 4, static_cast<int>(lerLinhas(ARQUIVO_TESTE).size()));

    Campeonato pequeno;
    pequeno.cadastrarTime("Zeta");
    verificar("2o salvamento nao lanca excecao", NENHUMA, tentarSalvar(arquivo, pequeno, msg));

    std::vector<std::string> linhas = lerLinhas(ARQUIVO_TESTE);
    verificar("2a gravacao: so 1 linha (nada sobrou da anterior)", 1, static_cast<int>(linhas.size()));

if (!linhas.empty()) {
    verificarTexto("a linha e do campeonato novo", "TIME;Zeta", linhas[0]);
}
    std::remove(ARQUIVO_TESTE.c_str());
}

void testarExiste() {
    std::cout << "Teste 8: existe() acompanha a vida do arquivo" << std::endl;

    std::remove(ARQUIVO_TESTE.c_str()); // garante que comeca sem arquivo
    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    verificar("antes de salvar: nao existe", 0, arquivo.existe() ? 1 : 0);

    Campeonato camp;
    std::string msg;
    verificar("salvar nao lanca excecao", NENHUMA, tentarSalvar(arquivo, camp, msg));
    verificar("depois de salvar: existe", 1, arquivo.existe() ? 1 : 0);

    std::remove(ARQUIVO_TESTE.c_str());
    verificar("depois de apagar: nao existe mais", 0, arquivo.existe() ? 1 : 0);
}

void testarCaminhoInvalido() {
    std::cout << "Teste 9: caminho invalido lanca runtime_error" << std::endl;

    // a pasta nao existe, entao o arquivo nao pode ser criado
    ArquivoCampeonato arquivo("pasta_que_nao_existe/dados.txt");
    Campeonato camp;
    camp.cadastrarTime("Alfa");
    std::string msg;

    verificar("salvar em pasta inexistente", RUNTIME_ERROR, tentarSalvar(arquivo, camp, msg));
    verificarTexto("mensagem do erro", "Nao foi possivel abrir o arquivo para gravacao.", msg);
    verificar("o arquivo nao foi criado", 0, arquivo.existe() ? 1 : 0);

    // o campeonato continua intacto depois do erro
    verificar("campeonato continua com 1 time", 1, static_cast<int>(camp.listarTimes().size()));
}

int main() {
    std::cout << "=== Testes da classe ArquivoCampeonato (salvar) ===" << std::endl << std::endl;

    testarCampeonatoVazio();
    std::cout << std::endl;
    testarSoTimes();
    std::cout << std::endl;
    testarTimesEPartidas();
    std::cout << std::endl;
    testarVariasPartidasEmOrdem();
    std::cout << std::endl;
    testarNomesComEspacoEAcento();
    std::cout << std::endl;
    testarCadaLinhaTerminaComQuebra();
    std::cout << std::endl;
    testarRegravarSubstituiOConteudo();
    std::cout << std::endl;
    testarExiste();
    std::cout << std::endl;
    testarCaminhoInvalido();

    std::cout << std::endl << "Falhas: " << falhas << std::endl;
    return falhas == 0 ? 0 : 1;
}
