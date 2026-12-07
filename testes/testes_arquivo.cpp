#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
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

// Códigos que dizem qual exceção (se alguma) saiu.
const int NENHUMA = 0;
const int INVALID_ARGUMENT = 1;
const int RUNTIME_ERROR = 2;
const int OUTRA = 3;

// Cria o arquivo de teste com EXATAMENTE este conteúdo (para simular arquivos
// de dados escritos à mão, inclusive corrompidos). Modo binário: não troca '\n'.
void escreverArquivo(const std::string& conteudo) {
    std::ofstream arquivo(ARQUIVO_TESTE.c_str(), std::ios::binary);
    arquivo << conteudo;
}

// Tenta carregar e guardar o resultado em 'destino'.
// Se der erro, 'destino' fica como estava (a atribuição nem chega a acontecer).
int tentarCarregar(const ArquivoCampeonato& arquivo, Campeonato& destino, std::string& mensagem) {
    mensagem = "";
    try {
        destino = arquivo.carregar();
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

// Transforma o campeonato inteiro em um texto: classificação com todas as
// estatísticas, seguida do histórico de partidas. Dois campeonatos iguais
// geram o mesmo texto, então dá para compará-los de uma vez.
std::string descrever(const Campeonato& camp) {
    std::ostringstream saida;
    std::vector<Time> tabela = camp.classificacao();
    for (std::size_t i = 0; i < tabela.size(); ++i) {
        const Time& t = tabela[i];
        saida << t.nome() << ":" << t.pontos() << "/" << t.partidasJogadas() << "/"
              << t.golsMarcados() << "/" << t.golsSofridos() << "/" << t.saldo() << "/"
              << t.amarelos() << "/" << t.vermelhos() << "\n";
    }
    std::vector<Partida> partidas = camp.listarPartidas();
    for (std::size_t i = 0; i < partidas.size(); ++i) {
        const Partida& p = partidas[i];
        saida << p.casa() << ">" << p.visitante() << ":"
              << p.golsCasa() << "," << p.golsVisitante() << ","
              << p.amarelosCasa() << "," << p.vermelhosCasa() << ","
              << p.amarelosVisitante() << "," << p.vermelhosVisitante() << "\n";
    }
    return saida.str();
}

// Cria um campeonato com 4 times e 5 partidas variadas.
Campeonato criarCampeonatoCompleto() {
    Campeonato camp;
    camp.cadastrarTime("Flamengo");
    camp.cadastrarTime("Vasco");
    camp.cadastrarTime("São Paulo");
    camp.cadastrarTime("Atlético Mineiro");
    camp.registrarPartida("Flamengo", "Vasco", 2, 1, 1, 0, 2, 1);
    camp.registrarPartida("São Paulo", "Flamengo", 0, 0, 0, 0, 3, 0);
    camp.registrarPartida("Vasco", "Atlético Mineiro", 1, 3, 2, 1, 0, 0);
    camp.registrarPartida("Atlético Mineiro", "São Paulo", 2, 2, 1, 0, 1, 1);
    camp.registrarPartida("Flamengo", "Atlético Mineiro", 4, 0, 0, 0, 5, 2);
    return camp;
}

// Escreve o conteúdo no arquivo de teste, tenta carregar e confere o tipo
// da exceção e a mensagem. Cada caso de erro vira uma linha de teste.
void verificarErroAoCarregar(const std::string& descricao, const std::string& conteudo,
                             int excecaoEsperada, const std::string& mensagemEsperada) {
    escreverArquivo(conteudo);
    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    Campeonato resultado;
    std::string msg;
    verificar(descricao + ": tipo da excecao", excecaoEsperada, tentarCarregar(arquivo, resultado, msg));
    verificarTexto(descricao + ": mensagem", mensagemEsperada, msg);
}

// Tenta salvar e informa qual exceção (se alguma) saiu.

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
    verificar("salvar nao lanca excecao", NENHUMA, tentarSalvar(arquivo, grande, msg));
    verificar("1a gravacao: 4 linhas", 4, static_cast<int>(lerLinhas(ARQUIVO_TESTE).size()));

    Campeonato pequeno;
    pequeno.cadastrarTime("Zeta");
    verificar("salvar nao lanca excecao", NENHUMA, tentarSalvar(arquivo, pequeno, msg));

    std::vector<std::string> linhas = lerLinhas(ARQUIVO_TESTE);
    verificar("2a gravacao: so 1 linha (nada sobrou da anterior)", 1, static_cast<int>(linhas.size()));

    if (linhas.size() >= 1) {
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

void testarIdaEVolta() {
    std::cout << "Teste 10: salvar e carregar devolve o mesmo campeonato" << std::endl;

    Campeonato original = criarCampeonatoCompleto();
    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    arquivo.salvar(original);

    Campeonato carregado;
    std::string msg;
    verificar("carregar nao lanca excecao", NENHUMA, tentarCarregar(arquivo, carregado, msg));

    verificar("mesma quantidade de times", 4, static_cast<int>(carregado.listarTimes().size()));
    verificar("mesma quantidade de partidas", 5, static_cast<int>(carregado.listarPartidas().size()));
    verificarTexto("classificacao e historico identicos", descrever(original), descrever(carregado));

    // estatisticas de um time conferidas a mao: Flamengo = 2x1, 0x0, 4x0 -> 7 pontos em 3 jogos
    Time fla("");
    carregado.buscarTime("Flamengo", fla);
    verificar("Flamengo: pontos", 7, fla.pontos());
    verificar("Flamengo: partidas jogadas", 3, fla.partidasJogadas());

    std::remove(ARQUIVO_TESTE.c_str());
}

void testarIdaEVoltaVazio() {
    std::cout << "Teste 11: campeonato vazio salva e carrega sem erro" << std::endl;

    Campeonato vazio;
    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    arquivo.salvar(vazio);

    Campeonato carregado;
    carregado.cadastrarTime("Sobra"); // o resultado deve SUBSTITUIR isto
    std::string msg;
    verificar("carregar arquivo vazio nao lanca excecao", NENHUMA, tentarCarregar(arquivo, carregado, msg));
    verificar("campeonato carregado esta vazio", 1, carregado.vazio() ? 1 : 0);
    verificar("nenhuma partida", 0, static_cast<int>(carregado.listarPartidas().size()));

    std::remove(ARQUIVO_TESTE.c_str());
}

void testarSemDuplicarEstatisticas() {
    std::cout << "Teste 12: carregar nao soma estatisticas duas vezes" << std::endl;

    Campeonato original;
    original.cadastrarTime("Flamengo");
    original.cadastrarTime("Vasco");
    original.registrarPartida("Flamengo", "Vasco", 2, 1, 1, 0, 2, 1);
    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    arquivo.salvar(original);

    std::string antes = descrever(original);

    // carregar duas vezes seguidas gera dois campeonatos iguais, cada um com 1 jogo
    Campeonato primeiro = arquivo.carregar();
    Campeonato segundo = arquivo.carregar();
    verificarTexto("1o carregamento igual ao original", antes, descrever(primeiro));
    verificarTexto("2o carregamento igual ao 1o", descrever(primeiro), descrever(segundo));

    Time fla("");
    segundo.buscarTime("Flamengo", fla);
    verificar("Flamengo tem 1 partida (nao 2)", 1, fla.partidasJogadas());
    verificar("Flamengo tem 3 pontos (nao 6)", 3, fla.pontos());
    verificar("historico tem 1 partida (nao 2)", 1, static_cast<int>(segundo.listarPartidas().size()));

    // carregar NAO altera o campeonato original
    verificarTexto("original continua igual", antes, descrever(original));

    // carregar por cima de um campeonato que ja tem dados SUBSTITUI, nao soma
    Campeonato atual = original;
    std::string msg;
    verificar("carregar por cima de dados existentes", NENHUMA, tentarCarregar(arquivo, atual, msg));
    atual.buscarTime("Flamengo", fla);
    verificar("Flamengo continua com 1 partida", 1, fla.partidasJogadas());
    verificarTexto("atual igual ao original", antes, descrever(atual));

    std::remove(ARQUIVO_TESTE.c_str());
}

void testarNomesEspecialNaIdaEVolta() {
    std::cout << "Teste 13: nomes com espaco e acento sobrevivem a ida e volta" << std::endl;

    Campeonato original;
    original.cadastrarTime("  São Paulo  ");
    original.cadastrarTime("Atlético Mineiro");
    original.registrarPartida(" São Paulo", "Atlético Mineiro ", 1, 0, 0, 0, 0, 0);
    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    arquivo.salvar(original);

    Campeonato carregado = arquivo.carregar();
    std::vector<std::string> nomes = carregado.listarTimes();
    verificar("2 times", 2, static_cast<int>(nomes.size()));

    if (nomes.size() >= 2) {
        verificarTexto("1o time", "Atlético Mineiro", nomes[0]);
        verificarTexto("2o time (sem espacos nas pontas)", "São Paulo", nomes[1]);
    }
    verificarTexto("campeonato identico", descrever(original), descrever(carregado));

    std::remove(ARQUIVO_TESTE.c_str());
}

void testarArquivoInexistente() {
    std::cout << "Teste 14: arquivo inexistente lanca runtime_error" << std::endl;

    std::remove(ARQUIVO_TESTE.c_str()); // garante que nao existe
    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    Campeonato resultado;
    std::string msg;
    verificar("tipo da excecao", RUNTIME_ERROR, tentarCarregar(arquivo, resultado, msg));
    verificarTexto("mensagem", "Nao foi possivel abrir o arquivo para leitura.", msg);
}

void testarArquivosValidosEscritosAMao() {
    std::cout << "Teste 15: arquivos validos escritos a mao" << std::endl;

    ArquivoCampeonato arquivo(ARQUIVO_TESTE);
    std::string msg;

    // sem quebra de linha no fim do arquivo
    escreverArquivo("TIME;Alfa\nTIME;Bravo");
    Campeonato a;
    verificar("sem quebra de linha no fim", NENHUMA, tentarCarregar(arquivo, a, msg));
    verificar("2 times", 2, static_cast<int>(a.listarTimes().size()));

    // quebras de linha no estilo Windows (\r\n)
    escreverArquivo("TIME;Alfa\r\nTIME;Bravo\r\nPARTIDA;Alfa;Bravo;1;0;0;0;0;0\r\n");
    Campeonato b;
    verificar("quebras de linha \\r\\n", NENHUMA, tentarCarregar(arquivo, b, msg));
    verificar("2 times", 2, static_cast<int>(b.listarTimes().size()));
    verificar("1 partida", 1, static_cast<int>(b.listarPartidas().size()));

    // partida pode vir antes de outros times, desde que os seus dois times ja existam
    escreverArquivo("TIME;Alfa\nTIME;Bravo\nPARTIDA;Alfa;Bravo;1;0;0;0;0;0\nTIME;Charlie\n");
    Campeonato c;
    verificar("time cadastrado depois da partida", NENHUMA, tentarCarregar(arquivo, c, msg));
    verificar("3 times", 3, static_cast<int>(c.listarTimes().size()));

    // espacos em volta dos nomes sao cortados, como no cadastro normal
    escreverArquivo("TIME;  Alfa \nTIME;Bravo\nPARTIDA; Alfa ;Bravo;2;2;0;0;0;0\n");
    Campeonato d;
    verificar("espacos em volta dos nomes", NENHUMA, tentarCarregar(arquivo, d, msg));
    std::vector<std::string> nomesD = d.listarTimes();
    verificar("2 times no campeonato d", 2, static_cast<int>(nomesD.size()));

    if (nomesD.size() >= 1) {
        verificarTexto("nome sem espacos", "Alfa", nomesD[0]);
    }

    std::remove(ARQUIVO_TESTE.c_str());
}

void testarTipoDeRegistroDesconhecido() {
    std::cout << "Teste 16: tipo de registro desconhecido lanca invalid_argument" << std::endl;

    verificarErroAoCarregar("tipo desconhecido", "TIME;Alfa\nJOGADOR;Bravo\n",
                            INVALID_ARGUMENT, "Linha 2: tipo de registro desconhecido.");
    verificarErroAoCarregar("minusculas nao valem", "time;Alfa\n",
                            INVALID_ARGUMENT, "Linha 1: tipo de registro desconhecido.");
    verificarErroAoCarregar("texto solto", "lixo qualquer\n",
                            INVALID_ARGUMENT, "Linha 1: tipo de registro desconhecido.");

    std::remove(ARQUIVO_TESTE.c_str());
}

void testarLinhaVazia() {
    std::cout << "Teste 17: linha vazia lanca invalid_argument" << std::endl;

    verificarErroAoCarregar("linha vazia no meio", "TIME;Alfa\n\nTIME;Bravo\n",
                            INVALID_ARGUMENT, "Linha 2: linha vazia.");
    verificarErroAoCarregar("linha vazia no comeco", "\nTIME;Alfa\n",
                            INVALID_ARGUMENT, "Linha 1: linha vazia.");

    std::remove(ARQUIVO_TESTE.c_str());
}

void testarQuantidadeDeCampos() {
    std::cout << "Teste 18: quantidade errada de campos lanca invalid_argument" << std::endl;

    const std::string msgTime = "registro TIME deve ter 2 campos (TIME;nome).";
    const std::string msgPartida = "registro PARTIDA deve ter 9 campos.";

    verificarErroAoCarregar("TIME sem nome", "TIME\n",
                            INVALID_ARGUMENT, "Linha 1: " + msgTime);
    verificarErroAoCarregar("TIME com campo a mais", "TIME;Alfa;Bravo\n",
                            INVALID_ARGUMENT, "Linha 1: " + msgTime);
    verificarErroAoCarregar("PARTIDA com 8 campos", "TIME;A\nTIME;B\nPARTIDA;A;B;1;0;0;0;0\n",
                            INVALID_ARGUMENT, "Linha 3: " + msgPartida);
    verificarErroAoCarregar("PARTIDA com 10 campos", "TIME;A\nTIME;B\nPARTIDA;A;B;1;0;0;0;0;0;0\n",
                            INVALID_ARGUMENT, "Linha 3: " + msgPartida);
    verificarErroAoCarregar("PARTIDA so com o tipo", "PARTIDA\n",
                            INVALID_ARGUMENT, "Linha 1: " + msgPartida);

    std::remove(ARQUIVO_TESTE.c_str());
}

void testarValorNumericoInvalido() {
    std::cout << "Teste 19: texto no lugar de numero lanca invalid_argument" << std::endl;

    const std::string inicio = "TIME;A\nTIME;B\n";
    const std::string msg = "Linha 3: valor numerico invalido.";

    verificarErroAoCarregar("letra", inicio + "PARTIDA;A;B;x;0;0;0;0;0\n", INVALID_ARGUMENT, msg);
    verificarErroAoCarregar("decimal", inicio + "PARTIDA;A;B;1.5;0;0;0;0;0\n", INVALID_ARGUMENT, msg);
    verificarErroAoCarregar("campo vazio", inicio + "PARTIDA;A;B;1;;0;0;0;0\n", INVALID_ARGUMENT, msg);
    verificarErroAoCarregar("espaco no numero", inicio + "PARTIDA;A;B;1;0; 2;0;0;0\n", INVALID_ARGUMENT, msg);
    verificarErroAoCarregar("so o sinal de menos", inicio + "PARTIDA;A;B;-;0;0;0;0;0\n", INVALID_ARGUMENT, msg);
    verificarErroAoCarregar("numero grande demais", inicio + "PARTIDA;A;B;99999999999;0;0;0;0;0\n", INVALID_ARGUMENT, msg);
    verificarErroAoCarregar("erro no ultimo campo", inicio + "PARTIDA;A;B;1;0;0;0;0;abc\n", INVALID_ARGUMENT, msg);

    std::remove(ARQUIVO_TESTE.c_str());
}

void testarErrosVindosDeCampeonato() {
    std::cout << "Teste 20: regras de Campeonato tambem valem ao carregar" << std::endl;

    // mesmas excecoes que cadastrarTime e registrarPartida lancam no uso normal
    verificarErroAoCarregar("nome de time vazio", "TIME;\n",
                            INVALID_ARGUMENT, "Nome do time invalido.");
    verificarErroAoCarregar("nome so com espacos", "TIME;   \n",
                            INVALID_ARGUMENT, "Nome do time invalido.");
    verificarErroAoCarregar("time duplicado", "TIME;Alfa\nTIME;Alfa\n",
                            RUNTIME_ERROR, "Time ja esta cadastrado.");
    verificarErroAoCarregar("duplicado com espacos", "TIME;Alfa\nTIME;  Alfa \n",
                            RUNTIME_ERROR, "Time ja esta cadastrado.");
    verificarErroAoCarregar("partida com time inexistente", "TIME;Alfa\nPARTIDA;Alfa;Bravo;1;0;0;0;0;0\n",
                            RUNTIME_ERROR, "Time nao encontrado.");
    verificarErroAoCarregar("partida antes dos times", "PARTIDA;Alfa;Bravo;1;0;0;0;0;0\nTIME;Alfa\nTIME;Bravo\n",
                            RUNTIME_ERROR, "Time nao encontrado.");
    verificarErroAoCarregar("partida do time contra ele mesmo", "TIME;Alfa\nPARTIDA;Alfa;Alfa;1;0;0;0;0;0\n",
                            INVALID_ARGUMENT, "Uma partida nao pode ser entre o mesmo time.");
    verificarErroAoCarregar("gols negativos", "TIME;A\nTIME;B\nPARTIDA;A;B;-1;0;0;0;0;0\n",
                            INVALID_ARGUMENT, "Gols e cartoes nao podem ser negativos.");
    verificarErroAoCarregar("cartao negativo", "TIME;A\nTIME;B\nPARTIDA;A;B;1;0;0;0;0;-3\n",
                            INVALID_ARGUMENT, "Gols e cartoes nao podem ser negativos.");

    std::remove(ARQUIVO_TESTE.c_str());
}

void testarErroNaoAlteraCampeonatoAtual() {
    std::cout << "Teste 21: arquivo com erro nao altera o campeonato atual" << std::endl;

    // o arquivo tem 2 times e 1 partida validos, mas a ULTIMA linha esta errada
    escreverArquivo("TIME;Alfa\nTIME;Bravo\nPARTIDA;Alfa;Bravo;1;0;0;0;0;0\nXYZ;1\n");
    ArquivoCampeonato arquivo(ARQUIVO_TESTE);

    Campeonato atual;
    atual.cadastrarTime("Original");
    atual.cadastrarTime("Outro");
    atual.registrarPartida("Original", "Outro", 3, 3, 0, 0, 0, 0);
    std::string antes = descrever(atual);

    std::string msg;
    verificar("carregar lanca invalid_argument", INVALID_ARGUMENT, tentarCarregar(arquivo, atual, msg));
    verificarTexto("mensagem aponta a linha do erro", "Linha 4: tipo de registro desconhecido.", msg);
    verificarTexto("campeonato atual ficou intacto", antes, descrever(atual));
    verificar("continua com 2 times", 2, static_cast<int>(atual.listarTimes().size()));

    std::remove(ARQUIVO_TESTE.c_str());
}

int main() {
    std::cout << "=== Testes da classe ArquivoCampeonato (salvar e carregar) ===" << std::endl << std::endl;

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
    std::cout << std::endl;
    testarIdaEVolta();
    std::cout << std::endl;
    testarIdaEVoltaVazio();
    std::cout << std::endl;
    testarSemDuplicarEstatisticas();
    std::cout << std::endl;
    testarNomesEspecialNaIdaEVolta();
    std::cout << std::endl;
    testarArquivoInexistente();
    std::cout << std::endl;
    testarArquivosValidosEscritosAMao();
    std::cout << std::endl;
    testarTipoDeRegistroDesconhecido();
    std::cout << std::endl;
    testarLinhaVazia();
    std::cout << std::endl;
    testarQuantidadeDeCampos();
    std::cout << std::endl;
    testarValorNumericoInvalido();
    std::cout << std::endl;
    testarErrosVindosDeCampeonato();
    std::cout << std::endl;
    testarErroNaoAlteraCampeonatoAtual();

    std::cout << std::endl << "Falhas: " << falhas << std::endl;
    return falhas == 0 ? 0 : 1;
}
