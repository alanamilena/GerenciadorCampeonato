#include <iostream>
#include <sstream>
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

// Tenta registrar a partida e informa qual exceção (se alguma) foi lançada.
int tentarRegistrar(Campeonato& camp, const std::string& casa, const std::string& visitante,
                    int golsCasa, int golsVisitante,
                    int amarelosCasa, int vermelhosCasa,
                    int amarelosVisitante, int vermelhosVisitante,
                    std::string& mensagem) {
    mensagem = "";
    try {
        camp.registrarPartida(casa, visitante, golsCasa, golsVisitante,
                              amarelosCasa, vermelhosCasa,
                              amarelosVisitante, vermelhosVisitante);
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

// Junta as estatísticas de um time em um texto: pontos/J/GM/GS/SG/CA/CV.
// Serve para comparar o time antes e depois de uma operação.
std::string resumoDoTime(const Campeonato& camp, const std::string& nome) {
    Time t("");
    if (!camp.buscarTime(nome, t)) {
        return "time nao encontrado";
    }
    std::ostringstream saida;
    saida << t.pontos() << "/" << t.partidasJogadas() << "/"
          << t.golsMarcados() << "/" << t.golsSofridos() << "/"
          << t.saldo() << "/" << t.amarelos() << "/" << t.vermelhos();
    return saida.str();
}

// Cria um campeonato com os times Flamengo e Vasco, ainda sem partidas.
Campeonato criarCampeonatoComDoisTimes() {
    Campeonato camp;
    camp.cadastrarTime("Flamengo");
    camp.cadastrarTime("Vasco");
    return camp;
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

void testarPartidaVitoria() {
    std::cout << "Teste 8: partida valida (vitoria) atualiza os dois times" << std::endl;

    Campeonato camp = criarCampeonatoComDoisTimes();
    std::string msg;
    verificar("partida valida nao lanca excecao", NENHUMA,
              tentarRegistrar(camp, "Flamengo", "Vasco", 2, 1, 1, 0, 2, 1, msg));

    // formato: pontos/J/GM/GS/SG/CA/CV
    verificarTexto("Flamengo (venceu 2x1)", "3/1/2/1/1/1/0", resumoDoTime(camp, "Flamengo"));
    verificarTexto("Vasco (perdeu 1x2)", "0/1/1/2/-1/2/1", resumoDoTime(camp, "Vasco"));
}

void testarPartidaEmpate() {
    std::cout << "Teste 9: empate vale 1 ponto para cada time" << std::endl;

    Campeonato camp = criarCampeonatoComDoisTimes();
    std::string msg;
    verificar("empate 1x1 nao lanca excecao", NENHUMA,
              tentarRegistrar(camp, "Flamengo", "Vasco", 1, 1, 0, 0, 0, 0, msg));

    verificarTexto("Flamengo", "1/1/1/1/0/0/0", resumoDoTime(camp, "Flamengo"));
    verificarTexto("Vasco", "1/1/1/1/0/0/0", resumoDoTime(camp, "Vasco"));
}

void testarValoresNegativos() {
    std::cout << "Teste 10: valor negativo lanca invalid_argument e nada muda" << std::endl;

    const char* nomes[6] = {"gols da casa", "gols do visitante",
                            "amarelos da casa", "vermelhos da casa",
                            "amarelos do visitante", "vermelhos do visitante"};

    for (int i = 0; i < 6; ++i) {
        Campeonato camp = criarCampeonatoComDoisTimes();
        std::string msg;
        int valores[6] = {1, 0, 0, 0, 0, 0};
        valores[i] = -1; // só o campo i fica negativo

        std::string flaAntes = resumoDoTime(camp, "Flamengo");
        std::string vasAntes = resumoDoTime(camp, "Vasco");

        std::string descricao = std::string("negativo em ") + nomes[i];
        verificar(descricao, INVALID_ARGUMENT,
                  tentarRegistrar(camp, "Flamengo", "Vasco",
                                  valores[0], valores[1], valores[2],
                                  valores[3], valores[4], valores[5], msg));
        verificarTexto("mensagem do negativo", "Gols e cartoes nao podem ser negativos.", msg);
        verificarTexto("Flamengo nao mudou", flaAntes, resumoDoTime(camp, "Flamengo"));
        verificarTexto("Vasco nao mudou", vasAntes, resumoDoTime(camp, "Vasco"));
    }
}

void testarMesmoTime() {
    std::cout << "Teste 11: mesmo time nos dois lados lanca invalid_argument" << std::endl;

    Campeonato camp = criarCampeonatoComDoisTimes();
    std::string msg;
    std::string flaAntes = resumoDoTime(camp, "Flamengo");

    verificar("Flamengo x Flamengo", INVALID_ARGUMENT,
              tentarRegistrar(camp, "Flamengo", "Flamengo", 1, 0, 0, 0, 0, 0, msg));
    verificarTexto("mensagem do mesmo time", "Uma partida nao pode ser entre o mesmo time.", msg);

    // os espaços das pontas são cortados antes de comparar
    verificar("'  Flamengo ' x 'Flamengo' tambem e o mesmo time", INVALID_ARGUMENT,
              tentarRegistrar(camp, "  Flamengo ", "Flamengo", 1, 0, 0, 0, 0, 0, msg));

    verificarTexto("Flamengo nao mudou", flaAntes, resumoDoTime(camp, "Flamengo"));
}

void testarTimeInexistente() {
    std::cout << "Teste 12: time nao cadastrado lanca runtime_error e nada muda" << std::endl;

    Campeonato camp = criarCampeonatoComDoisTimes();
    std::string msg;
    std::string flaAntes = resumoDoTime(camp, "Flamengo");
    std::string vasAntes = resumoDoTime(camp, "Vasco");

    verificar("casa inexistente", RUNTIME_ERROR,
              tentarRegistrar(camp, "Corinthians", "Vasco", 1, 0, 0, 0, 0, 0, msg));
    verificarTexto("mensagem da casa inexistente", "Time nao encontrado.", msg);

    verificar("visitante inexistente", RUNTIME_ERROR,
              tentarRegistrar(camp, "Flamengo", "Corinthians", 1, 0, 0, 0, 0, 0, msg));
    verificarTexto("mensagem do visitante inexistente", "Time nao encontrado.", msg);

    verificar("os dois inexistentes", RUNTIME_ERROR,
              tentarRegistrar(camp, "Santos", "Corinthians", 1, 0, 0, 0, 0, 0, msg));

    // o time que existe nao pode ter sido alterado pela metade
    verificarTexto("Flamengo nao mudou", flaAntes, resumoDoTime(camp, "Flamengo"));
    verificarTexto("Vasco nao mudou", vasAntes, resumoDoTime(camp, "Vasco"));
}

void testarEspacosNosNomesDaPartida() {
    std::cout << "Teste 13: espacos nas pontas dos nomes sao cortados" << std::endl;

    Campeonato camp = criarCampeonatoComDoisTimes();
    std::string msg;
    verificar("'  Flamengo  ' x ' Vasco' funciona", NENHUMA,
              tentarRegistrar(camp, "  Flamengo  ", " Vasco", 3, 0, 0, 0, 0, 0, msg));
    verificarTexto("Flamengo recebeu a partida", "3/1/3/0/3/0/0", resumoDoTime(camp, "Flamengo"));
}

void testarOrdemDasVerificacoes() {
    std::cout << "Teste 14: ordem das verificacoes quando ha dois problemas" << std::endl;

    Campeonato camp = criarCampeonatoComDoisTimes();
    std::string msg;

    // negativo vem primeiro: mesmo com time inexistente, sai invalid_argument
    verificar("negativo + time inexistente", INVALID_ARGUMENT,
              tentarRegistrar(camp, "Fantasma", "Vasco", -1, 0, 0, 0, 0, 0, msg));
    verificarTexto("mensagem e a do negativo", "Gols e cartoes nao podem ser negativos.", msg);

    // existência vem antes de 'mesmo time': Fantasma x Fantasma nao esta cadastrado
    verificar("mesmo time nao cadastrado", RUNTIME_ERROR,
              tentarRegistrar(camp, "Fantasma", "Fantasma", 1, 0, 0, 0, 0, 0, msg));
    verificarTexto("mensagem e a de time nao encontrado", "Time nao encontrado.", msg);
}

void testarAcumuloDepoisDeFalhas() {
    std::cout << "Teste 15: so as partidas validas contam" << std::endl;

    Campeonato camp = criarCampeonatoComDoisTimes();
    std::string msg;

    tentarRegistrar(camp, "Flamengo", "Vasco", 2, 0, 0, 0, 0, 0, msg);        // valida
    tentarRegistrar(camp, "Flamengo", "Vasco", -5, 0, 0, 0, 0, 0, msg);       // falha
    tentarRegistrar(camp, "Flamengo", "Flamengo", 1, 0, 0, 0, 0, 0, msg);     // falha
    tentarRegistrar(camp, "Flamengo", "Santos", 1, 0, 0, 0, 0, 0, msg);       // falha
    verificar("partida valida depois das falhas", NENHUMA,
              tentarRegistrar(camp, "Vasco", "Flamengo", 1, 1, 0, 0, 0, 0, msg)); // valida

    // Flamengo: venceu 2x0 e empatou 1x1 = 4 pontos em 2 jogos
    verificarTexto("Flamengo acumulou 2 partidas", "4/2/3/1/2/0/0", resumoDoTime(camp, "Flamengo"));
    // Vasco: perdeu 0x2 e empatou 1x1 = 1 ponto em 2 jogos
    verificarTexto("Vasco acumulou 2 partidas", "1/2/1/3/-2/0/0", resumoDoTime(camp, "Vasco"));

    std::vector<Time> tabela = camp.classificacao();
    verificarTexto("lider da classificacao", "Flamengo", tabela[0].nome());
    verificarTexto("segundo da classificacao", "Vasco", tabela[1].nome());
}

void testarListarPartidas() {
    std::cout << "Teste 16: listarPartidas devolve o historico em ordem" << std::endl;

    Campeonato camp = criarCampeonatoComDoisTimes();
    std::string msg;
    verificar("campeonato novo nao tem partidas", 0, static_cast<int>(camp.listarPartidas().size()));

    tentarRegistrar(camp, "Flamengo", "Vasco", 2, 1, 1, 0, 2, 1, msg);        // valida
    tentarRegistrar(camp, "Flamengo", "Vasco", -1, 0, 0, 0, 0, 0, msg);       // falha: fora do historico
    tentarRegistrar(camp, "Flamengo", "Santos", 1, 0, 0, 0, 0, 0, msg);       // falha: fora do historico
    tentarRegistrar(camp, "  Vasco ", "Flamengo", 0, 0, 3, 1, 0, 2, msg);     // valida (nomes cortados)

    std::vector<Partida> historico = camp.listarPartidas();
    verificar("so as 2 partidas validas estao no historico", 2, static_cast<int>(historico.size()));

    verificarTexto("1a partida: casa", "Flamengo", historico[0].casa());
    verificarTexto("1a partida: visitante", "Vasco", historico[0].visitante());
    verificar("1a partida: gols da casa", 2, historico[0].golsCasa());
    verificar("1a partida: gols do visitante", 1, historico[0].golsVisitante());
    verificar("1a partida: amarelos da casa", 1, historico[0].amarelosCasa());
    verificar("1a partida: vermelhos da casa", 0, historico[0].vermelhosCasa());
    verificar("1a partida: amarelos do visitante", 2, historico[0].amarelosVisitante());
    verificar("1a partida: vermelhos do visitante", 1, historico[0].vermelhosVisitante());

    verificarTexto("2a partida: casa (sem espacos)", "Vasco", historico[1].casa());
    verificarTexto("2a partida: visitante", "Flamengo", historico[1].visitante());
    verificar("2a partida: amarelos da casa", 3, historico[1].amarelosCasa());
    verificar("2a partida: vermelhos do visitante", 2, historico[1].vermelhosVisitante());
}

int main() {
    std::cout << "=== Testes da classe Campeonato ===" << std::endl << std::endl;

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
    std::cout << std::endl;
    testarPartidaVitoria();
    std::cout << std::endl;
    testarPartidaEmpate();
    std::cout << std::endl;
    testarValoresNegativos();
    std::cout << std::endl;
    testarMesmoTime();
    std::cout << std::endl;
    testarTimeInexistente();
    std::cout << std::endl;
    testarEspacosNosNomesDaPartida();
    std::cout << std::endl;
    testarOrdemDasVerificacoes();
    std::cout << std::endl;
    testarAcumuloDepoisDeFalhas();
    std::cout << std::endl;
    testarListarPartidas();

    std::cout << std::endl << "Falhas: " << falhas << std::endl;
    return falhas == 0 ? 0 : 1;
}
