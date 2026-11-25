# Informações sobre o desenvolvimento do projeto

## Identificação Pessoal

- Nome: Gabriel Henrique Rocha de Carvalho / Leandro Antony Batista Lemos
- Email: gabrielhenriquerc11@gmail.com / leanttonny@gmail.com
- Turma: DIM0176 - PROGRAMAÇÃO I - T01 (2026.2)

## Troca de duplas
Os dois discentes presentes na dupla atual deste projeto estavam em duplas diferentes no projeto da unidade 2.
### Duplas anteriores
- **Gabriel Henrique** e Loren Montilla
- **Leandro Antony** e Maria Alice

## Introdução

Este projeto consiste no desenvolvimento do jogo Sudoku em C++, executado e podendo ser jogado inteiramente no terminal. O jogo permite iniciar partidas, realizar e desfazer jogadas, verificar respostas e salvar a sua partida atual para continuar jogando posteriormente. Sua estrutura modular separa as responsabilidades do tabuleiro, controle do jogo, interpretação dos comandos e também exibição da interface.

## Dificuldades encontradas

Gabriel: Dificuldade com a serialização de binário.
Leandro: Hovue dificuldade com com a implementação so salvamento e carregamento das partidas, devido ser o primeiro contato com a serialização binária, foi bem trabalhoso de cuidar disso. Não tanto uma dificuldade, mas algo que parou por um momento a produção para reflexão foi a implementação do MVC e gerir os arquivos dentro desse modelo de execução.

## Pontuação do projeto

| Item                                                                                                                                                                           | Valor máximo | Valor esperado |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | :----------: | :------------: |
| Trata corretamente os argumentos de linha de comando                                                                                                                           |    5 pts     |       5 pts       |
| Lê e armazena os vários puzzles contidos em um arquivo de entrada                                                                                                              |    5 pts     |       5 pts       |
| Exibe corretamente a tela principal com o menu de ações                                                                                                                        |    5 pts     |       5 pts       |
| Permite a escolha dos vários puzzles lidos do arquivo                                                                                                                          |    5 pts     |       5 pts       |
| Executa corretamente a ação de posicionamento de dígitos no tabuleiro (comando posicionar) identificação jogadas inválidas                                                     |    11 pts    |       11 pts       |
| Executa corretamente a remoção de dígitos posicionados pelo jogador (comando remover)                                                                                          |    10 pts    |       10 pts       |
| Executa corretamente o comando de desfazer ação                                                                                                                                |    12 pts    |       12 pts       |
| Executa corretamente o comando de verificação do tabuleiro                                                                                                                     |    12 pts    |       12 pts       |
| Salva corretamente, em arquivo externo, uma partida em andamento                                                                                                               |    7 pts     |       7 pts       |
| Carrega corretamente, de um arquivo externo, uma partida em andamento previamente salva e consegue retormar a partida                                                          |    8 pts     |       8 pts       |
| Exibe as regras do jogo quando solicitado                                                                                                                                      |    5 pts     |       5 pts       |
| Indica corretamente se uma partida finalizada foi vencida ou perdida                                                                                                           |    5 pts     |       5 pts       |
| Apresenta uma interface com usuário igual ou similar a que foi especificada nesse documento                                                                                    |    5 pts     |       5 pts       |
| Apresenta uma validação robusta dos comandos textuais de ação fornecidos pelo usuário                                                                                          |    5 pts     |       5 pts       |
| Exibe corretamente a lista de dígitos disponíveis, conforme o progresso do jogo                                                                                                |    5 pts     |       5 pts       |
| Apresenta as indicações com `setas` da coordenada da célula que foi alvo da última ação                                                                                        |    5 pts     |       5 pts       |
| Apresenta um fluxo correto entre telas, com opção de retomar uma partida suspensa e solicitação de confirmação de finalização de partida, caso exista uma partida em andamento |    5 pts     |       2 pts       |

## Compiling and Running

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

## Funções e Estruturas

### `command_parser.hpp`

| Elemento | Tipo | Descrição | Responsável |
|---|---|---|---|
| `command_e` | Enum | Define os tipos de comandos disponíveis no jogo. | Gabriel Henrique
| `Command` | Struct | Armazena as informações de um comando interpretado. | Gabriel Henrique
| `parse_command()` | Função | Interpreta os comandos digitados pelo jogador e valida seus argumentos. | Gabriel Henrique

### `module_cli.hpp`

| Elemento | Tipo | Descrição | Responsável |
|---|---|---|---|
| `RunningOptions` | Struct | Armazena as opções de execução recebidas pela linha de comando. | Leandro Antony
| `parse_cli_arguments()` | Função | Processa os argumentos fornecidos na inicialização do programa. | Leandro Antony

### `sudoku_gm.hpp`

| Elemento | Tipo | Descrição | Responsável |
|---|---|---|---|
| `SudokuGame` | Classe | Gerencia o fluxo do jogo, as partidas, os comandos e o histórico de movimentos. | Ambos
| `game_state_e` | Enum | Define os possíveis estados de execução do jogo. | Gabriel Henrique
| `Move` | Struct | Representa uma jogada e armazena informações necessárias para desfazê-la. | Leandro Antony
| `SudokuGame()` | Construtor | Inicializa o objeto do jogo. | Ambos
| `usage()` | Função estática | Exibe as instruções de utilização e eventuais mensagens de erro. | Leandro Antony
| `setup()` | Função | Configura o jogo a partir das opções de execução. | Ambos
| `update()` | Função | Atualiza o estado do jogo e controla seu fluxo. | Ambos
| `process_events()` | Função | Processa as entradas do jogador e executa as ações correspondentes. | Ambos
| `render()` | Função | Apresenta a interface visual de acordo com o estado atual do jogo. | Ambos
| `game_over()` | Função | Verifica se o jogo atingiu o estado de encerramento. | Gabriel Henrique
| `save_match()` | Função privada | Salva o estado atual da partida em um arquivo binário. | Gabriel Henrique
| `load_match()` | Função privada | Carrega uma partida salva e restaura seu estado. | Leandro Antony
| `next_untitled_name()` | Função privada | Gera um nome de arquivo disponível para salvar uma nova partida. | Gabriel Henrique

### `puzzle_loader.hpp`

| Elemento | Tipo | Descrição | Responsável |
|---|---|---|---|
| `read_puzzles()` | Função | Lê um arquivo de entrada e retorna os tabuleiros de Sudoku encontrados. | Ambos

### `sudoku_board.hpp`

| Elemento | Tipo | Descrição | Responsável |
|---|---|---|---|
| `SudokuBoard` | Classe | Representa o tabuleiro, armazenando sua configuração original e seu estado atual. | Ambos
| `SudokuBoard()` | Construtor | Inicializa um tabuleiro vazio. | Ambos
| `get()` | Função | Retorna o valor de uma posição do tabuleiro. | Leandro Antony
| `set()` | Função | Define o valor de uma posição, atualizando também sua configuração original. | Leandro Antony
| `is_const()` | Função | Verifica se uma célula pertence à configuração original e não pode ser modificada. | Leandro Antony
| `solution()` | Função | Retorna o valor correspondente à solução de uma célula. | Gabriel Henrique
| `is_correct()` | Função | Verifica se o valor atual de uma célula está correto. | Gabriel Henrique
| `place()` | Função | Insere um dígito em uma posição editável do tabuleiro. | Leandro Antony
| `remove()` | Função | Remove um dígito inserido pelo jogador. | Leandro Antony
| `undo()` | Função | Restaura o valor anterior de uma célula. | Leandro Antony
| `digits_left()` | Função | Retorna os dígitos que ainda não aparecem nove vezes no tabuleiro. | Gabriel Henrique
| `is_full()` | Função | Verifica se todas as células estão preenchidas. | Gabriel Henrique
| `is_solved()` | Função | Verifica se o tabuleiro corresponde integralmente à solução. | Gabriel Henrique
| `write_binary()` | Função | Escreve os dados do tabuleiro em um fluxo binário. | Gabriel Henrique
| `read_binary()` | Função | Lê e restaura os dados de um tabuleiro a partir de um fluxo binário. | Leandro Antony
| `getOriginal()` | Função | Retorna os valores da configuração original do tabuleiro. | Leandro Antony

### `sudoku_view.hpp`

| Elemento | Tipo | Descrição | Responsável |
|---|---|---|---|
| `sudoku_view` | Namespace | Agrupa as funções responsáveis pela apresentação visual do jogo. | Ambos
| `screen_flush()` | Função | Limpa a tela do terminal. | Leandro Antony
| `print_welcome()` | Função | Exibe a tela inicial do jogo. | Gabriel Henrique
| `print_resume_welcome()` | Função | Exibe a tela inicial ao carregar uma partida salva. | Leandro Antony
| `print_menu()` | Função | Exibe o menu principal e suas opções. | Gabriel Henrique
| `print_board()` | Função | Desenha o tabuleiro, incluindo destaques e verificações. | Ambos
| `print_usage()` | Função | Exibe as instruções de utilização do programa. | Leandro Antony
| `print_error()` | Função | Apresenta mensagens de erro no terminal. | Gabriel Henrique
| `help_mode()` | Função | Exibe informações sobre as regras e o funcionamento do Sudoku. | Leandro Antony
| `print_action()` | Função | Exibe a interface da partida, incluindo tabuleiro, informações e comandos disponíveis. | Gabriel Henrique


## Utilização de Inteligência Artificial

Gabriel: Utilizei o Claude Code explicação de conceitos, sugestões de estratégias e auxilio nos comentarios doxygen.
Leandro: Foi utilizado ferramentas de IA para consulta e direcionamento de pesquisas para que se pudesse implementar algumas das funcionalidades necessitadas, principalmente relacionadas à serialização.
