[Campeonato NBA.md](https://github.com/user-attachments/files/36129974/Campeonato.NBA.md)
# Campeonato NBA — Sistema de gerenciamento

## Integrantes

- Mateus Jochims Becker.

- Matheus de Mello.

## Descrição do sistema

Programa de terminal em C para cadastrar e administrar equipes e partidas de um campeonato de basquete inspirado na NBA. O sistema permite incluir, listar, buscar, alterar e excluir equipes e partidas; salvar e recuperar os registros em arquivos de texto; e calcular a classificação por conferência a partir dos jogos finalizados.

É um projeto acadêmico demonstrativo, não um sistema oficial da NBA. Os resultados incluídos nos arquivos são fictícios e servem apenas para teste.

## Como compilar e executar

O ambiente usado para compilar e executar é o [OnlineGDB](https://www.onlinegdb.com/#), que aceita projetos com vários arquivos-fonte. Para testar o projeto:

1. Abra o [OnlineGDB](https://www.onlinegdb.com/#) e selecione a linguagem **C**.

1. Mantenha o arquivo principal com o nome `main.c`. Use **New File** (ou `Ctrl+M`) para criar os demais arquivos e cole o conteúdo correspondente: `dados.h`, `util.c`, `equipes.c`, `partidas.c`, `arquivo.c` e `classificacao.c`. O OnlineGDB compila os arquivos-fonte adicionados ao mesmo projeto.

1. Crie ou envie também `equipes.txt` e `partidas.txt` para o projeto, ao lado dos fontes. O programa abre esses arquivos por nomes relativos. Use o conteúdo de exemplo incluído neste repositório.

1. Em **Extra Compiler Flags**, informe `-std=c11 -Wall -Wextra -pedantic`.

1. Clique em **Run** e use o console interativo para responder às perguntas do menu. Os arquivos `.c` devem permanecer separados; não inclua um arquivo `.c` dentro de outro.

O OnlineGDB permite adicionar vários arquivos ao mesmo projeto e os compila juntos [guia oficial do OnlineGDB](https://www.onlinegdb.com/blog/introducing-multifile-project/). Arquivos `.txt` também precisam ser adicionados ao projeto para que o programa consiga abri-los [orientação do fórum OnlineGDB](https://question.onlinegdb.com/16297/how-to-read-from-a-file-txt-in-c-online-gdb). Não é necessário banco de dados nem biblioteca externa.

## Módulos do projeto

| Arquivo | Responsabilidade |
| --- | --- |
| `dados.h` | Include guard, constantes, structs e protótipos compartilhados pelos módulos |
| `main.c` | Menu, fluxo principal, validação de opções e chamadas das funções; não inclui arquivos `.c` |
| `util.c` | Leitura de dados, busca por ID, conversão de ID para nome e validação |
| `equipes.c` | Cadastro, listagem, busca por nome, alteração e exclusão lógica de equipes |
| `partidas.c` | Cadastro, listagem, alteração e exclusão de partidas |
| `arquivo.c` | Leitura e gravação de equipes e partidas nos arquivos texto |
| `classificacao.c` | Apuração e ordenação da classificação por conferência |
| `equipes.txt` | Base inicial de oito equipes de demonstração, quatro por conferência |
| `partidas.txt` | Base inicial de partidas concluídas e agendadas para demonstração |

`dados.h` possui include guard (`#ifndef`, `#define`, `#endif`). Cada `.c` é compilado separadamente na linha de comando; nenhum `.c` é incluído com `#include`.

## Principais structs utilizadas

- `Equipe`: `id`, `ativo`, `nome`, `conferencia` e `divisao`. O ID relaciona a equipe às partidas; `ativo` permite exclusão lógica.

- `Partida`: `id`, IDs de `casa` e `visitante`, `pontos_casa`, `pontos_visitante`, `data` e `realizada`.

- `Estatistica` (privada ao módulo `classificacao.c`): índice da equipe e totais de vitórias, derrotas, pontos feitos e sofridos, usados no cálculo da tabela.

## Principais funções

- `ler_numero`, `ler_texto`, `indice_equipe`, `indice_partida`, `nome_equipe`, `ler_equipe`, `ler_partida`, `equipe_valida` e `partida_valida` — entrada, busca e validação (`util.c`).

- `cadastrar_equipe`, `listar_equipes`, `buscar_equipe_nome`, `alterar_equipe` e `excluir_equipe` — operações de equipes (`equipes.c`).

- `cadastrar_partida`, `listar_partidas`, `alterar_partida` e `excluir_partida` — operações de partidas (`partidas.c`).

- `carregar_dados` e `salvar_dados` — persistência (`arquivo.c`).

- `mostrar_classificacao` — cálculo de vitórias, derrotas, aproveitamento e saldo (`classificacao.c`).

## Arquivos utilizados para armazenamento

Os registros são guardados em texto, com campos separados por ponto e vírgula (`;`):

- `equipes.txt`: `id;nome;conferencia;divisao;ativo`

- `partidas.txt`: `id;id_casa;id_visitante;pontos_casa;pontos_visitante;data;realizada`

O repositório inclui dados de exemplo em ambos os arquivos: oito equipes (quatro por conferência) e partidas agendadas/finalizadas. Os nomes/campos textuais não devem conter `;`, que é o separador usado pelo leitor.

## Regras de negócio implementadas

- Cada equipe e partida tem um ID positivo e único.

- Uma partida envolve duas equipes diferentes, cadastradas e ativas.

- Pontuações não podem ser negativas; uma partida finalizada não pode terminar empatada.

- A classificação considera apenas jogos finalizados e contabiliza resultados contra equipes de qualquer conferência. As tabelas são separadas por Leste e Oeste.

- Saldo = pontos feitos − pontos sofridos. Aproveitamento = vitórias / (vitórias + derrotas); se a equipe não tiver jogos, o aproveitamento mostrado é 0.000.

- A classificação é ordenada por mais vitórias, depois maior saldo e, por fim, ordem alfabética. O aproveitamento é exibido, mas não é critério de desempate. O sistema não atribui pontos de tabela por vitória.

- A exclusão de equipe é lógica (`ativo = 0`), preservando seus dados e referências históricas; partidas são removidas do vetor e do arquivo na gravação.

- A unicidade é garantida pelo ID; nomes duplicados não são bloqueados pelo programa.

## Principais decisões tomadas durante o desenvolvimento

- Os participantes são equipes, em vez de atletas, para manter o escopo compatível com o trabalho introdutório.

- Os módulos compartilham estruturas e protótipos por `dados.h`, com include guard. O menu e a coordenação ficam em `main.c`; regras e persistência foram separadas por responsabilidade.

- Os IDs são guardados nas partidas para relacioná-las às equipes sem duplicar seus nomes.

- Arquivos texto separados por `;` atendem à exigência de persistência sem banco de dados.

- A classificação é recalculada a partir dos jogos em vez de armazenar totais redundantes nas equipes.

- A equipe é inativada em vez de apagada para preservar o histórico. As buscas são sequenciais (O(n)); para os limites deste exercício (60 equipes e 500 partidas), são simples e suficientes.

- Os dados são gravados depois de cada opção do menu e novamente ao sair, reduzindo o risco de perder alterações em caso de encerramento inesperado. O retorno de `salvar_dados` é verificado para informar falha.

### Exemplo do cálculo da classificação

Em cada jogo finalizado, cada equipe soma como pontos feitos o próprio lado do placar e como pontos sofridos o placar do adversário. A equipe com mais pontos recebe uma vitória; a outra recebe uma derrota. Jogos agendados não entram nos cálculos. Jogos entre conferências contam para as duas equipes, cada uma na sua tabela.

Com o jogo de demonstração Celtics 120 × 110 Mavericks, Boston termina com 2 vitórias, 0 derrotas, 232 pontos feitos e 215 sofridos. Seu saldo é **+17** e seu aproveitamento é **1.000**, equivalente a 100%. Dallas termina com 0 vitórias, 2 derrotas, 216 pontos feitos e 230 sofridos. Seu saldo é **−14** e seu aproveitamento é **0.000**, equivalente a 0%.

## Registro do uso de ferramentas de IA

Os alunos definiram o tema, os requisitos e o escopo do sistema. Também decidiram trabalhar com oito equipes, organizar o programa em módulos e preparar uma demonstração de operações, classificação e persistência. A IA Manus foi usada como ferramenta de apoio para sugerir e revisar trechos de código, auxiliar na modularização, preparar dados fictícios e colaborar na documentação. As decisões finais, a revisão e os testes do projeto, assim como a compreensão e a apresentação do código, são responsabilidades dos alunos.

