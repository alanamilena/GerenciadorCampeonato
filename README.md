# Gerenciador de Campeonato de Futebol

Atividade da Unidade 2 e 3 de Linguagem de Programação I. Leia `ENUNCIADO.md` antes de começar.

Sistema em C++ para cadastrar times de futebol, registrar partidas e acompanhar estatísticas e a classificação de um campeonato. A descrição completa está em `DESCRICAO.md`.

## Arquivos

```text
.
├── AGENTS.md       regras que a IA lê antes de cada pedido
├── DESCRICAO.md    a descrição do sistema, escrita por você
├── ENUNCIADO.md    a atividade
├── PLANO.md        plano de implementação do sistema
├── README.md       este arquivo
├── exemplos/       arquivos de entrada para testar
├── include/        arquivos .hpp das classes, incluindo ArquivoCampeonato
├── src/            arquivos .cpp das classes, incluindo ArquivoCampeonato, e da interface
└── testes/         testes automatizados das classes.
```

## Compilar e executar

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema
./sistema
```

O sistema carrega os dados do arquivo campeonato.txt ao iniciar e salva
o campeonato ao sair. Se o arquivo não existir, começa com um campeonato
vazio.

Também é possível informar outro arquivo pela linha de comando:

```bash
./sistema caminho/do/arquivo.txt
```

### Testes das classes Time e Partida

Os testes ficam em `testes/`, fora de `src/`, para não conflitar com o
`main.cpp` do sistema:

```bash
g++ -std=c++11 -Wall -Wextra testes/testes_time_partida.cpp src/Time.cpp src/Partida.cpp -Iinclude -o testes_time_partida
./testes_time_partida
```


### Testes da classe Campeonato

Para compilar e executar os testes da classe Campeonato:

```bash
g++ -std=c++11 -Wall -Wextra testes/testes_campeonato.cpp src/Campeonato.cpp src/Time.cpp src/Partida.cpp -Iinclude -o testes_campeonato
./testes_campeonato
```

O programa imprime `[OK]` em cada teste que passa e encerra com código
de saída 0 quando não há falhas (`Falhas: 0`).

### Testes da classe ArquivoCampeonato

Para compilar e executar os testes da classe ArquivoCampeonato:

```bash
g++ -std=c++11 -Wall -Wextra testes/testes_arquivo.cpp src/ArquivoCampeonato.cpp src/Campeonato.cpp src/Time.cpp src/Partida.cpp -Iinclude -o testes_arquivo
./testes_arquivo
```
Esses testes criam e apagam um arquivo temporário na pasta onde são executados.

## Cenários de teste

Os arquivos `cenario5.txt` e `cenario6.txt`, em `exemplos/`, foram criados
para testar as funcionalidades da Unidade 3.

O cenário 5 testa a entrada de texto no lugar de um número durante o
registro de uma partida:

```bash
rm -f /tmp/campeonato_cenario5.txt
./sistema /tmp/campeonato_cenario5.txt < exemplos/cenario5.txt
```
O cenário 6 testa a inicialização sem um arquivo de dados existente e
o funcionamento do campeonato vazio:

```bash
rm -f /tmp/campeonato_cenario6.txt
./sistema /tmp/campeonato_cenario6.txt < exemplos/cenario6.txt
```

## Onde uso a STL

| Onde             | O quê               | Por quê |
|---|---|---|
| `Campeonato.hpp` | `std::map`          | Busca times pelo nome com `find()` e mantém as chaves ordenadas, ao contrário do `unordered_map`. |
| `Campeonato.hpp` | `std::list`         | Armazena o histórico de partidas adicionadas sequencialmente, embora um `vector` também servisse. |
| `Campeonato.cpp` | `std::vector<std::string>` | Armazena os nomes para listagem; percorrer o `map` diretamente também seria possível.      |
| `Campeonato.cpp` | `std::vector<Time>` | Copia os times para permitir ordená-los pelos critérios do campeonato.                            |
| `Campeonato.cpp` | `std::sort`         | Ordena o `vector` pelos critérios definidos em `operator<`; exige acesso aleatório, disponível no `vector`, mas não na `list` ou no `map`. |


## Como usei a IA

- Modelo usado: OpenCode - Big Pickle
- Um pedido que deu certo, e por que você acha que deu certo: Um pedido que deu certo foi solicitar à IA que analisasse o funcionamento do sistema e ajudasse a identificar problemas durante os testes. Com isso, consegui verificar
 o comportamento do programa em diferentes situações e confirmar que o cadastro de times, o registro de partidas e a classificação funcionavam como esperado. Acredito que o pedido deu certo porque utilizei testes concretos para
 verificar as sugestões e conferir os resultados.
- Um pedido que deu errado, o que veio errado e como você mudou o pedido: Durante os testes finais, identifiquei que, quando a entrada do programa terminava sem que o usuário escolhesse a opção de sair, o menu continuava exibindo
 mensagens de erro indefinidamente. Para resolver o problema, direcionei a análise para o tratamento do EOF na função responsável pela leitura da opção do menu. A IA ajudou a identificar a causa e sugeriu uma alteração em
 `src/interface.cpp` para encerrar o programa quando a entrada acabasse. Depois, executamos o teste novamente e verificamos que o programa encerrava normalmente.
- Uma coisa que a IA sugeriu e você recusou, e por quê: A IA sugeriu alterar o arquivo `DESCRICAO.md` para ajustar a explicação sobre o cancelamento de partidas quando ocorre uma entrada inválida. Decidi não fazer essa alteração
 durante a Etapa 6, pois o foco era testar as funcionalidades do sistema e corrigir o problema de EOF. Preferi manter o escopo da etapa e evitar mudanças adicionais que não eram necessárias para resolver o problema identificado.

## Evolução
### Arquivo
- O que pedi à IA: Pedi ajuda para implementar a persistência dos dados do campeonato, criando uma classe chamada ArquivoCampeonato, responsável por salvar as informações em um arquivo de texto e carregá-las quando o programa
 fosse iniciado.
- O que encontrei ao ler o código (ela fez o que eu pedi? algo veio diferente?): Ao analisar o código, encontrei a classe responsável por salvar e carregar os times e as partidas. Os dados são gravados em linhas, com os campos
 separados por ponto e vírgula. Quando o programa inicia, ele tenta carregar os dados do arquivo. Se o arquivo não existir, começa com um campeonato vazio. Ao sair, salva os dados novamente. Também encontrei a possibilidade
 de informar outro caminho de arquivo ao executar o programa, além do arquivo padrão campeonato.txt, o que facilitou a realização dos testes. Percebi também que as estatísticas dos times não são salvas diretamente no arquivo,
 mas reconstruídas a partir do histórico de partidas durante o carregamento. Portanto, a implementação atendeu ao que foi solicitado.
### Exceções
- O que pedi à IA: Pedi ajuda para implementar o tratamento de exceções no sistema, utilizando invalid_argument e runtime_error para identificar situações inválidas e erros durante a execução. Também solicitei que o programa
 apresentasse mensagens em vez de simplesmente encerrar quando encontrasse algum problema.
- O que encontrei ao ler o código (onde lança, onde trata, o que o usuário vê): Encontrei exceções sendo lançadas principalmente nas classes Campeonato e ArquivoCampeonato. Na classe Campeonato, são lançadas exceções quando o
 usuário tenta cadastrar um time com nome vazio, cadastrar um time duplicado, registrar uma partida com valores negativos ou utilizar times que não estão cadastrados. Na classe ArquivoCampeonato, são lançadas exceções quando o
 arquivo apresenta informações inválidas ou ocorre algum problema ao abrir, ler ou salvar os dados. O tratamento dessas exceções fica na interface, em src/interface.cpp, utilizando try e catch. Assim, o usuário recebe mensagens
 informando o problema, como entrada inválida, time já cadastrado ou erro ao acessar o arquivo. Também observei que, quando o usuário digita texto no lugar de um número durante o registro de uma partida, a função de leitura
 identifica o erro e cancela o registro sem interromper o programa. Portanto, o tratamento permite informar os erros e continuar utilizando o sistema.
### Revisão
- O que a IA apontou, e os dois problemas que corrigi: Durante a revisão, a IA identificou um problema na ordem das operações ao registrar uma partida. As estatísticas dos times eram atualizadas antes de a partida ser adicionada
 ao histórico. Alterei essa ordem para primeiro registrar a partida e depois atualizar as estatísticas, evitando que os dados ficassem inconsistentes caso ocorresse um erro ao adicionar a partida ao histórico. O segundo problema
 estava no tratamento do fim da entrada (EOF) durante o registro de uma partida. Quando a entrada terminava antes de todos os dados serem informados, o programa não verificava corretamente essa situação. Corrigi a leitura para
 interromper o registro quando ocorre EOF, sem apresentar uma mensagem de entrada inválida. Fiz as duas correções em commits separados e executei novamente os testes para verificar o funcionamento.
- Um problema que a IA apontou e eu não corrigi, e por quê (ou, se ela só acertou, uma coisa que ela errou): A IA identificou um possível problema na gravação do arquivo, em src/ArquivoCampeonato.cpp. A função abre o arquivo
 diretamente para escrita, substituindo o conteúdo anterior. Se ocorrer uma falha durante a gravação, o arquivo antigo pode ficar incompleto ou ser perdido. Não corrigi esse ponto porque uma gravação mais segura, utilizando um
 arquivo temporário e uma substituição posterior, exigiria uma implementação adicional. Preferi manter a implementação atual e registrar essa questão como uma possível melhoria futura.
