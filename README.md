# 🟦 RB Studio - Motor de Física 2D

Bem-vindo ao **RB Studio**, um projeto experimental de motor de jogo desenvolvido inteiramente em **C++** utilizando a biblioteca **SDL2**. O objetivo deste projeto é criar uma experiência de plataforma fluida rodando em dispositivos móveis e desktops.

## 🚀 Funcionalidades Atuais
- **Física de Rotação:** O bloco (personagem) rotaciona de forma dinâmica baseada no movimento lateral.
- **Sistema de Gravidade & Quique:** Implementação de aceleração gravitacional e perda de energia ao colidir com o solo.
- **Mecânica de Coleta:** Lógica de colisão com árvores que geram um sistema de respawn aleatório.
- **Controles Touch:** Interface adaptada para mobile com botões de movimentação e pulo.
- **HUD Dinâmico:** Placar centralizado que rastreia o progresso do jogador através de blocos de ouro.

## 🛠️ Tecnologias Utilizadas
* **Linguagem:** C++
* **Biblioteca Gráfica:** SDL2 (Simple DirectMedia Layer)
* **Matemática:** Álgebra linear básica para rotação de vértices e matrizes de colisão AABB.

## 📸 Demonstração do Projeto
O motor renderiza um cenário com céu, grama e árvores, onde o "Bloco Verde" interage com o ambiente em 60 FPS estáveis.

> "A ideia do RB Studio é simplificar a criação de jogos, focando na lógica de física pura."

## 📥 Como Rodar
Se você estiver no **Android** (usando Cxxdroid):
1. Instale o plugin **SDL2** nas configurações do app.
2. Copie o código do arquivo `main.cpp`.
3. Clique em 'Run'.

## 📈 Próximos Passos
- [ ] Implementação de obstáculos (caixas de madeira).
- [ ] Sistema de troca de cores do personagem.
- [ ] Efeitos sonoros de colisão.

---
Desenvolvido com ❤️ por um entusiasta de desenvolvimento de jogos.