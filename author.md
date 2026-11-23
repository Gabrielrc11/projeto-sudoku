# Informações sobre o desenvolvimento do projeto

## Identificação Pessoal

_Preencha os dados abaixo para identificar a autoria do trabalho._

- Nome: Gabriel Henrique Rocha de Carvalho / Leandro...
- Email: gabrielhenriquerc11@gmail.com / ...
- Turma: T01

## Introdução

Projeto consiste em um jogo de Sudoku via CLI

## Dificuldades encontradas

Gabriel: Dificuldade com a serialização de binário.

## Pontuação do projeto

_Preencha os itens que você implementou, indicando qual a nota esperada para cada item._

| Item                                                                                                                                                                           | Valor máximo | Valor esperado |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | :----------: | :------------: |
| Trata corretamente os argumentos de linha de comando                                                                                                                           |    5 pts     |       ??       |
| Lê e armazena os vários puzzles contidos em um arquivo de entrada                                                                                                              |    5 pts     |       ??       |
| Exibe corretamente a tela principal com o menu de ações                                                                                                                        |    5 pts     |       ??       |
| Permite a escolha dos vários puzzles lidos do arquivo                                                                                                                          |    5 pts     |       ??       |
| Executa corretamente a ação de posicionamento de dígitos no tabuleiro (comando posicionar) identificação jogadas inválidas                                                     |    11 pts    |       ??       |
| Executa corretamente a remoção de dígitos posicionados pelo jogador (comando remover)                                                                                          |    10 pts    |       ??       |
| Executa corretamente o comando de desfazer ação                                                                                                                                |    12 pts    |       ??       |
| Executa corretamente o comando de verificação do tabuleiro                                                                                                                     |    12 pts    |       ??       |
| Salva corretamente, em arquivo externo, uma partida em andamento                                                                                                               |    7 pts     |       ??       |
| Carrega corretamente, de um arquivo externo, uma partida em andamento previamente salva e consegue retormar a partida                                                          |    8 pts     |       ??       |
| Exibe as regras do jogo quando solicitado                                                                                                                                      |    5 pts     |       ??       |
| Indica corretamente se uma partida finalizada foi vencida ou perdida                                                                                                           |    5 pts     |       ??       |
| Apresenta uma interface com usuário igual ou similar a que foi especificada nesse documento                                                                                    |    5 pts     |       ??       |
| Apresenta uma validação robusta dos comandos textuais de ação fornecidos pelo usuário                                                                                          |    5 pts     |       ??       |
| Exibe corretamente a lista de dígitos disponíveis, conforme o progresso do jogo                                                                                                |    5 pts     |       ??       |
| Apresenta as indicações com `setas` da coordenada da célula que foi alvo da última ação                                                                                        |    5 pts     |       ??       |
| Apresenta um fluxo correto entre telas, com opção de retomar uma partida suspensa e solicitação de confirmação de finalização de partida, caso exista uma partida em andamento |    5 pts     |       ??       |

## Compiling and Runnig

- Rode na raiz do projeto:
```bash
cmake -S . -B build
```

- Compile o executável `sudoku`:

```bash
cmake --build build
```

Execute o programa a partir da raiz do projeto:

```bash
./build/sudoku
```

## Utilização de Inteligência Artificial

Gabriel: Utilizei o Claude Code explicação de conceitos e sugestões de estratégias.