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
