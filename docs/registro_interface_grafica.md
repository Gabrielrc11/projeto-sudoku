# Registro de desenvolvimento: Interface Gráfica (ponto extra)

Este documento registra **todos os prompts enviados à IA** (Claude Code, modelo Claude Opus 5.5), as respostas recebidas, as alterações feitas no código e também tudo o que foi feito **manualmente** pelo grupo.

Legenda:
- 🧑 **Prompt**: texto enviado à IA (transcrito na íntegra)
- 🤖 **Resposta da IA**: resumo do que a IA respondeu
- 📝 **Alterações pela IA**: arquivos criados ou modificados pela IA
- ✋ **Feito à mão**: alterações feitas manualmente pelo grupo

---

## Prompt 1: Início e planejamento da interface

**Data:** 2026-11-25

🧑 **Prompt:**
> O professor disse que vai dar 1 ponto extra para que fizer uma interface gáfica para o projeto. A regra é: Caso seja feito com IA anotar todos os prompts enviados e se tiver feito algo na mão anotar também, então quero que durante essa conversa você organize os meus prompts enviados e respectivas respostas e alterações em um Markdown. Vamos começar planejando como será a interface

🤖 **Resposta da IA:**
- A IA leu a estrutura do projeto (`src/model`, `src/view`, `src/controller`, `CMakeLists.txt`) e as bibliotecas gráficas instaladas no sistema (Qt5/Qt6, GTK3/GTK4, SDL2/SDL3).
- Pontos que ela levantou:
  - O **modelo** (`SudokuBoard`, `read_puzzles`, leitura e escrita binária) pode ser reaproveitado sem mudanças.
  - O **controlador** (`SudokuGame`) depende de `std::getline(std::cin, ...)`, que bloqueia a execução, então não serve direto para uma GUI, que é orientada a eventos.
- Plano proposto:
  1. Criar um **executável separado** (`sudoku_gui`), para que a versão de terminal continue funcionando como está.
  2. Usar a **raylib** (recomendação), baixada pelo CMake via `FetchContent`. O laço dela (`input → update → draw`) tem o mesmo formato do game loop que o projeto já usa.
  3. Telas: **Menu** (escolher o puzzle com uma prévia do tabuleiro), **Jogo** (grade 9x9 clicável, teclado numérico, botões Check/Undo/Save/Voltar, contador de checks e de dígitos restantes) e **Vitória**.
  4. Destaques visuais: célula selecionada; linha, coluna e bloco da seleção; cores diferentes para números originais e números do jogador; vermelho para jogada inválida; verde ou vermelho após o Check.
- A IA fez perguntas sobre a biblioteca e o escopo antes de implementar.

📝 **Alterações pela IA:**
- Criado este arquivo (`docs/registro_interface_grafica.md`).

✋ **Feito à mão:**
- (nada até aqui)

---

## Prompt 2: Mais opções de bibliotecas (incluindo web)

**Data:** 2026-11-25

🧑 **Prompt:**
> Me dê mais sugestões de bibliotecas e frameworks para utilizar alem do raylib, lembrando que pode ser uma interface web também

🤖 **Resposta da IA:**
- A IA dividiu as alternativas em três grupos:
  - **Desktop nativo**: SFML, SDL3, Dear ImGui, Qt6 (Widgets/QML), gtkmm 4, FLTK, wxWidgets, Slint.
  - **Web com backend em C++**: um servidor HTTP em C++ (cpp-httplib ou Crow) que expõe uma API JSON usando o `SudokuBoard`, com o frontend em HTML/CSS/JS. Também citou o Wt, um framework web feito inteiramente em C++.
  - **Híbridos**: C++ compilado para WebAssembly com Emscripten (raylib, SDL ou ImGui rodando no navegador) e a biblioteca `webview` (janela desktop que mostra HTML/JS e se comunica com o C++).
- Para cada opção a IA comparou a dificuldade, o quanto do código existente dá para reaproveitar e o resultado visual.
- Recomendações:
  - **raylib**, para a opção mais simples e mais próxima do código atual.
  - **cpp-httplib + HTML/JS**, para uma interface web bonita sem reescrever a lógica.
  - **webview**, para ter HTML/JS bonito e um executável desktop ao mesmo tempo.

📝 **Alterações pela IA:**
- Nenhuma no código; só foi atualizado este registro.

✋ **Feito à mão:**
- (nada até aqui)

---

## Prompt 3: Escolha da raylib

**Data:** 2026-11-26

🧑 **Prompt:**
> Vamos fazer com raylib mesmo

🤖 **Resposta da IA:**
- A IA verificou que a raylib **não está instalada** no sistema e que o CMake é a versão 4.5.1.
- Para a dependência, propôs baixar a raylib pelo CMake (`FetchContent`). A alternativa é instalar pelo sistema com `pacman -S raylib`.
- A IA notou que `save_match`/`load_match` são membros **privados** de `SudokuGame` e que a lógica de jogada, undo e check está misturada com a leitura do `std::cin`.
- Plano detalhado proposto:
  - Estrutura de arquivos em `src/gui/` (`gui_main.cpp`, `gui_game.hpp/.cpp` e `gui_view.hpp/.cpp`).
  - Um novo alvo `sudoku_gui` no CMake.
  - Implementação em etapas: janela e grade → seleção e entrada de dígitos → validação, check e undo → menu → vitória → salvar e carregar.
- Pendências que a IA perguntou ao grupo: o escopo (incluir ou não salvar e carregar), como reaproveitar a lógica de salvar e carregar, e quem escreve o código.

📝 **Alterações pela IA:**
- Nenhuma no código; só foi atualizado este registro.

✋ **Feito à mão:**
- (nada até aqui)

---

## Prompt 4: Decisões e primeira implementação

**Data:** 2026-11-26

🧑 **Prompt:**
> 1) FetchContent
> 2) a
> 3) Você implementa e eu reviso

Decisões tomadas pelo grupo:
1. A raylib é baixada pelo CMake com `FetchContent`.
2. Salvar e carregar partidas **ficam de fora** da GUI.
3. A IA implementa e o grupo revisa.

🤖 **Resposta da IA:**
- A IA implementou as etapas 1 a 5 do plano: janela e grade, seleção e entrada, regras, menu e vitória.
- Ela compilou o projeto num diretório temporário para conferir que não havia erros nem warnings. O programa **não foi executado**; o teste é manual, feito pelo grupo.
- Como a GUI está organizada:
  - `GuiGame` segue o mesmo game loop da versão de terminal: `process_events()` → `update()` → `render()`.
  - O desenho fica separado da lógica, em `gui_view`.
  - As posições dos botões vêm de funções de layout (`button_rect`, `digit_button_rect`, `cell_at`), que são usadas tanto para desenhar quanto para detectar cliques.
  - O modelo (`SudokuBoard` e `read_puzzles`) é reaproveitado **sem nenhuma alteração**.
- Funcionalidades:
  - **Menu:** prévia do puzzle, navegação com ◀ ▶ ou com as setas, `Enter`/Play para jogar e Quit para sair.
  - **Jogo:** clique ou setas para selecionar a célula, `1` a `9` (teclado ou botões) para colocar um dígito, `Del`/`Backspace`/Erase para apagar e `Ctrl+Z`/Undo para desfazer.
  - **Destaques:** linha, coluna e bloco da célula selecionada; células com o mesmo dígito da selecionada; dígitos originais em preto e os do jogador em azul.
  - **Regras:** dígito que viola as regras aparece em **vermelho**, com aviso.
  - **Check:** pinta os dígitos do jogador de verde (certo) ou vermelho (errado) até a próxima jogada e gasta um check. O botão fica cinza quando os checks acabam.
  - **Painel:** os botões de dígitos já completos (que aparecem 9 vezes) ficam cinza (`digits_left`).
  - **Vitória:** quando `is_solved()` é verdadeiro, aparece uma tela de parabéns sobre o tabuleiro resolvido.
  - **Uso:** `./build/sudoku_gui [arquivo_puzzles] [max_checks]`, rodando a partir da raiz do projeto. O arquivo padrão é `data/puzzles.txt` e o padrão de checks é 3.

📝 **Alterações pela IA:**
- **Criado** `src/gui/gui_main.cpp`: ponto de entrada, leitura dos argumentos e laço principal da raylib.
- **Criado** `src/gui/gui_game.hpp` e `src/gui/gui_game.cpp`: classe `GuiGame` (telas, estado da partida, histórico para o undo, checks e tratamento de mouse e teclado).
- **Criado** `src/gui/gui_view.hpp` e `src/gui/gui_view.cpp`: layout, cores e funções de desenho (tabuleiro, menu, tela de jogo e vitória).
- **Modificado** `src/CMakeLists.txt`: adicionados o `FetchContent` da raylib 5.5 e o alvo `sudoku_gui`. O alvo `sudoku`, do terminal, não mudou.

✋ **Feito à mão:**
- O grupo criou a branch `interface` (a partir da `main`, já com o merge da `doxygen`) e fez o commit `gui` com os arquivos acima.

---

## Prompt 5: Adicionar salvar e carregar na GUI

**Data:** 2026-11-26

🧑 **Prompt:**
> Está bom, mas está faltando a opção de salvar e carregar via GUI

🤖 **Resposta da IA:**
- A IA leu `save_match`/`load_match` em `src/controller/sudoku_gm.cpp` para manter **o mesmo formato `.skm`**. O formato tem o tabuleiro, `max_checks`, `checks_left`, o número de jogadas e, para cada jogada, `tipo`, `linha`, `coluna` e `valor_anterior`.
- Ela observou que o `Move` da GUI não guarda o tipo da jogada (PLACE/REMOVE), que é necessário para o arquivo ser compatível com a versão de terminal.
- Proposta de interface:
  - **Save** (botão na tela de jogo): abre uma caixa de texto com o nome do arquivo. O padrão é o arquivo atual ou `untitled_NNN.skm`. Se o arquivo já existir, pede confirmação para sobrescrever.
  - **Load** (botão no menu): mostra a lista de arquivos `.skm` da pasta atual para escolher com um clique, além de um campo para digitar outro caminho.
  - Confirmação ao sair da partida ou fechar o jogo com alterações não salvas.
- A IA perguntou ao grupo como reaproveitar a leitura e a escrita do `.skm`: **(b)** duplicar o código na GUI ou **(c)** extrair um módulo compartilhado (`model/match_io`), o que mexe na versão de terminal.

📝 **Alterações pela IA:**
- Nenhuma no código; só foi atualizado este registro.

✋ **Feito à mão:**
- (nada até aqui)

---

## Prompt 6: Implementar salvar e carregar (opção c)

**Data:** 2026-11-26

🧑 **Prompt:**
> C

Decisão do grupo: **extrair** a leitura e a escrita do `.skm` para um módulo compartilhado entre o terminal e a GUI.

🤖 **Resposta da IA:**
- A IA criou o módulo `model/match_io` com `write_match_file`, `read_match_file` e `next_untitled_match_name`.
  - O código veio de `SudokuGame::save_match`/`load_match`, com **o mesmo formato e as mesmas validações**.
  - Na validação, a comparação `row < 0` com `uint8_t` foi removida, porque nunca era verdadeira. O comportamento não muda.
- A versão de terminal (`sudoku_gm.cpp`) passou a usar o módulo.
  - `save_match` e `load_match` agora só convertem entre o `Move` do terminal e o `MatchMove` do módulo, e continuam atualizando `saved_state`, `save_file` e `has_save_file` como antes.
  - `next_untitled_name()` agora só chama `next_untitled_match_name()`.
- Na GUI, a partida passou a ser guardada num `MatchData` (tabuleiro, checks e histórico com o tipo PLACE/REMOVE). Assim o arquivo salvo é **compatível com o terminal**.
- Funcionalidades novas na GUI:
  - **Save** (botão ou `Ctrl+S`): abre uma janela com uma caixa de texto. O nome sugerido é o arquivo atual ou `untitled_NNN.skm`, e `.skm` é acrescentado se faltar. Se o arquivo existir, pergunta se deve sobrescrever (Yes/No).
  - **Load** (botão no menu): tela com a lista dos `.skm` da pasta atual (clique para abrir, roda do mouse para rolar) e um campo para digitar outro caminho. Arquivos inválidos mostram uma mensagem de erro.
  - **Alterações não salvas:** "Back to menu" e fechar a janela pedem confirmação ("Discard changes?"). Fechar a janela de novo durante a pergunta encerra o jogo.
  - **Painel:** mostra o nome do arquivo da partida, com `*` quando há alterações não salvas.
  - **Linha de comando:** `sudoku_gui [-c <checks>] [-m <match.skm>] [puzzle_file]`, no mesmo formato do terminal. O número de checks antes era um argumento posicional e passou a ser `-c`.
- A IA compilou os dois executáveis (`sudoku` e `sudoku_gui`) sem erros nem warnings. Nada foi executado; os testes são manuais.

📝 **Alterações pela IA:**
- **Criado** `src/model/match_io.hpp` e `src/model/match_io.cpp`: leitura, escrita e validação do `.skm`, e geração do nome `untitled_NNN.skm`.
- **Modificado** `src/controller/sudoku_gm.cpp`: `save_match`, `load_match` e `next_untitled_name` passaram a usar o `match_io`, e foi adicionado o `#include` correspondente.
- **Modificado** `src/CMakeLists.txt`: `model/match_io.cpp` foi adicionado aos alvos `sudoku` e `sudoku_gui`.
- **Modificado** `src/gui/gui_game.hpp` e `src/gui/gui_game.cpp`: novas telas (LOADING, SAVING, CONFIRMING_OVERWRITE, CONFIRMING_DISCARD), partida guardada em `MatchData`, controle de alterações não salvas e interceptação do fechamento da janela.
- **Modificado** `src/gui/gui_view.hpp` e `src/gui/gui_view.cpp`: botões Load e Save, caixa de texto com cursor piscando, janelas de diálogo, tela de carregamento com a lista de arquivos e nome do arquivo no painel.
- **Modificado** `src/gui/gui_main.cpp`: argumentos `-c`, `-m` e `-h`, e fechamento da janela tratado pelo `GuiGame`.

✋ **Feito à mão:**
- (a preencher pelo grupo após a revisão e os testes)

---

## Prompt 7: Instruções de como rodar com a GUI

**Data:** 2026-11-26

🧑 **Prompt:**
> Agora atualize as instruções de como rodar o projeto com a GUI

🤖 **Resposta da IA:**
- A IA atualizou o `README.md`, mantendo o inglês que o arquivo já usava:
  - **Building:** requisitos (C++17, CMake ≥ 3.40), comandos de build, os dois executáveis gerados, o download automático da raylib e as dependências de X11/OpenGL no Arch e no Ubuntu, caso faltem.
  - **Graphical interface (GUI):** como rodar a partir da raiz do projeto, a saída do `-h`, exemplos (`-c`, `-m` e outro arquivo de puzzles), a descrição das telas, uma tabela de controles (mouse e teclado) e o significado das cores.
  - Uma linha na introdução e na lista de features citando a interface gráfica.
- A IA notou que a seção *Usage* do README (versão de terminal) menciona `.sdm`, mas a extensão usada pelo código é `.skm`. Ela **não alterou** esse trecho, porque não fazia parte do pedido, e avisou o grupo.

📝 **Alterações pela IA:**
- **Modificado** `README.md`: novas seções *Building* e *Graphical interface (GUI)* (com *Screens*, *Controls* e *Colors*), e as atualizações da introdução e das *Features*.

✋ **Feito à mão:**
- (nada até aqui)

---
