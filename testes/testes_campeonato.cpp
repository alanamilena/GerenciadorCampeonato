#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include "Campeonato.hpp"

int falhas = 0;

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

// Códigos devolvidos por tentarCadastrar: dizem qual exceção saiu.
const int NENHUMA = 0;
const int INVALID_ARGUMENT = 1;
const int RUNTIME_ERROR = 2;
const int OUTRA = 3;

// Tenta cadastrar o time e informa qual exceção (se alguma) foi lançada.
// A mensagem da exceção vai para o parâmetro 'mensagem'.
int tentarCadastrar(Campeonato& camp, const std::string& nome, std::string& mensagem) {
    mensagem = "";
    try {
        camp.cadastrarTime(nome);
        return NENHUMA;
    } catch (const std::invalid_argument& e) {
        mensagem = e.what();
        return INVALID_ARGUMENT;
    } catch (const std::runtime_error& e) {
        mensagem = e.what();
        return RUNTIME_ERROR;
    } catch (...) {
        return OUTRA;
    }
}

void testarCadastroValido() {
    std::cout << "Teste 1: cadastro valido nao lanca excecao" << std::endl;

    Campeonato camp;
    std::string msg;
    verificar("campeonato novo esta vazio", 1, camp.vazio() ? 1 : 0);
    verificar("cadastrar Flamengo nao lanca excecao", NENHUMA, tentarCadastrar(camp, "Flamengo", msg));
    verificar("campeonato deixa de estar vazio", 0, camp.vazio() ? 1 : 0);

    std::vector<std::string> lista = camp.listarTimes();
    verificar("1 time na lista", 1, static_cast<int>(lista.size()));
    verificarTexto("o time cadastrado e Flamengo", "Flamengo", lista[0]);
}

void testarCorteDeEspacos() {
    std::cout << "Teste 2: espacos das pontas sao cortados" << std::endl;

    Campeonato camp;
    std::string msg;
    verificar("cadastrar '  Sao Paulo  ' funciona", NENHUMA, tentarCadastrar(camp, "  Sao Paulo  ", msg));

    std::vector<std::string> lista = camp.listarTimes();
    verificarTexto("nome guardado sem espacos nas pontas", "Sao Paulo", lista[0]);

    // espaço no meio do nome continua permitido
    verificar("espaco no meio e permitido", NENHUMA, tentarCadastrar(camp, "Atletico Mineiro", msg));
}

void testarNomeVazio() {
    std::cout << "Teste 3: nome vazio lanca invalid_argument" << std::endl;

    Campeonato camp;
    std::string msg;
    verificar("nome vazio lanca invalid_argument", INVALID_ARGUMENT, tentarCadastrar(camp, "", msg));
    verificarTexto("mensagem do nome vazio", "Nome do time invalido.", msg);

    verificar("so espacos lanca invalid_argument", INVALID_ARGUMENT, tentarCadastrar(camp, "    ", msg));
    verificarTexto("mensagem de so espacos", "Nome do time invalido.", msg);

    verificar("nada foi cadastrado", 1, camp.vazio() ? 1 : 0);
}

void testarPontoEVirgula() {
    std::cout << "Teste 4: nome com ponto e virgula lanca invalid_argument" << std::endl;

    Campeonato camp;
    std::string msg;
    verificar("nome com ; no meio", INVALID_ARGUMENT, tentarCadastrar(camp, "Time;Um", msg));
    verificarTexto("mensagem do ;", "Nome do time nao pode conter ponto e virgula.", msg);

    verificar("nome so com ;", INVALID_ARGUMENT, tentarCadastrar(camp, ";", msg));
    verificar("nome com ; no fim", INVALID_ARGUMENT, tentarCadastrar(camp, "Vasco;", msg));

    verificar("nada foi cadastrado", 1, camp.vazio() ? 1 : 0);
}

void testarDuplicado() {
    std::cout << "Teste 5: nome duplicado lanca runtime_error" << std::endl;

    Campeonato camp;
    std::string msg;
    tentarCadastrar(camp, "Vasco", msg);

    verificar("repetir Vasco lanca runtime_error", RUNTIME_ERROR, tentarCadastrar(camp, "Vasco", msg));
    verificarTexto("mensagem do duplicado", "Time ja esta cadastrado.", msg);

    verificar("duplicado com espacos nas pontas", RUNTIME_ERROR, tentarCadastrar(camp, "  Vasco  ", msg));

    std::vector<std::string> lista = camp.listarTimes();
    verificar("continua com 1 time so", 1, static_cast<int>(lista.size()));
}

void testarMaiusculasEMinusculas() {
    std::cout << "Teste 6: maiusculas e minusculas contam" << std::endl;

    Campeonato camp;
    std::string msg;
    verificar("cadastrar Flamengo", NENHUMA, tentarCadastrar(camp, "Flamengo", msg));
    verificar("cadastrar flamengo (outro time)", NENHUMA, tentarCadastrar(camp, "flamengo", msg));

    std::vector<std::string> lista = camp.listarTimes();
    verificar("2 times na lista", 2, static_cast<int>(lista.size()));
}

void testarErroNaoAlteraOsTimes() {
    std::cout << "Teste 7: cadastro com erro nao atrapalha os outros times" << std::endl;

    Campeonato camp;
    std::string msg;
    tentarCadastrar(camp, "Alfa", msg);
    tentarCadastrar(camp, "", msg);          // erro
    tentarCadastrar(camp, "Alfa", msg);      // erro
    tentarCadastrar(camp, "A;B", msg);       // erro
    tentarCadastrar(camp, "Bravo", msg);

    std::vector<std::string> lista = camp.listarTimes();
    verificar("so 2 times foram cadastrados", 2, static_cast<int>(lista.size()));
    verificarTexto("primeiro da lista", "Alfa", lista[0]);
    verificarTexto("segundo da lista", "Bravo", lista[1]);
}

int main() {
    std::cout << "=== Testes da classe Campeonato (cadastrarTime) ===" << std::endl << std::endl;

    testarCadastroValido();
    std::cout << std::endl;
    testarCorteDeEspacos();
    std::cout << std::endl;
    testarNomeVazio();
    std::cout << std::endl;
    testarPontoEVirgula();
    std::cout << std::endl;
    testarDuplicado();
    std::cout << std::endl;
    testarMaiusculasEMinusculas();
    std::cout << std::endl;
    testarErroNaoAlteraOsTimes();

    std::cout << std::endl << "Falhas: " << falhas << std::endl;
    return falhas == 0 ? 0 : 1;
}
