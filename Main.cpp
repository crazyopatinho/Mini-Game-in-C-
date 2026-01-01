#include <SDL2/SDL.h>
#include <cmath>
#include <cstdlib>
#include <ctime>

struct Arvore {
    int x, y;
    bool ativa;
};

// Desenha o bloco verde sólido girando
void desenharBlocoSolido(SDL_Renderer* renderer, float x, float y, int tam, float angulo) {
    float rad = angulo * M_PI / 180.0f;
    float meio = tam / 2.0f;
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); 
    for (float i = -meio; i <= meio; i += 1.0f) {
        float x1_l = -meio, y1_l = i, x2_l = meio, y2_l = i;
        int x1 = (int)(x + meio + (x1_l * cos(rad) - y1_l * sin(rad)));
        int y1 = (int)(y + meio + (x1_l * sin(rad) + y1_l * cos(rad)));
        int x2 = (int)(x + meio + (x2_l * cos(rad) - y2_l * sin(rad)));
        int y2 = (int)(y + meio + (x2_l * sin(rad) + y2_l * cos(rad)));
        SDL_RenderDrawLine(renderer, x1, y1, x2, y2);
    }
}

void desenharArvore(SDL_Renderer* ren, int x, int yBase) {
    SDL_SetRenderDrawColor(ren, 101, 67, 33, 255); // Tronco
    SDL_Rect tronco = { x + 15, yBase - 40, 20, 40 };
    SDL_RenderFillRect(ren, &tronco);
    SDL_SetRenderDrawColor(ren, 0, 100, 0, 255); // Copa
    SDL_Rect copa = { x, yBase - 80, 50, 40 };
    SDL_RenderFillRect(ren, &copa);
}

// RESTAURANDO AS MARCAS BRANCAS NOS BOTÕES
void desenharMarcas(SDL_Renderer* ren, SDL_Rect bE, SDL_Rect bP, SDL_Rect bD) {
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
    // <
    SDL_RenderDrawLine(ren, bE.x + 60, bE.y + 20, bE.x + 40, bE.y + 35);
    SDL_RenderDrawLine(ren, bE.x + 40, bE.y + 35, bE.x + 60, bE.y + 50);
    // ^
    SDL_RenderDrawLine(ren, bP.x + 35, bP.y + 45, bP.x + 50, bP.y + 25);
    SDL_RenderDrawLine(ren, bP.x + 50, bP.y + 25, bP.x + 65, bP.y + 45);
    // >
    SDL_RenderDrawLine(ren, bD.x + 40, bD.y + 20, bD.x + 60, bD.y + 35);
    SDL_RenderDrawLine(ren, bD.x + 60, bD.y + 35, bD.x + 40, bD.y + 50);
}

// PONTUAÇÃO CENTRALIZADA NO TOPO (Calculada para 800px de largura)
void desenharPontuacaoNoMeio(SDL_Renderer* ren, int pontos) {
    SDL_SetRenderDrawColor(ren, 255, 215, 0, 255); // Ouro
    int espacoEntre = 20;
    int larguraTotal = pontos * espacoEntre;
    int xInicial = 400 - (larguraTotal / 2); // 400 é o meio de 800

    for (int i = 0; i < pontos; i++) {
        SDL_Rect blocoPonto = { xInicial + (i * espacoEntre), 40, 15, 15 };
        SDL_RenderFillRect(ren, &blocoPonto);
    }
}

int main(int argc, char* argv[]) {
    srand(time(NULL));
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* win = SDL_CreateWindow("RB Studio", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, 0);
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);

    float posX = 375, posY = 0, velY = 0, grav = 0.25f, bounce = -0.3f, angulo = 0;
    bool movEsq = false, movDir = false, estaNoChao = false;
    
    int contadorArvores = 0;
    int totalPontos = 0;

    SDL_Rect chao = { 0, 480, 800, 20 };
    SDL_Rect btnEsq = { 50, 510, 100, 70 };
    SDL_Rect btnPul = { 350, 510, 100, 70 };
    SDL_Rect btnDir = { 650, 510, 100, 70 };

    Arvore arvores[2] = { {150, 480, true}, {600, 480, true} };

    bool rodando = true;
    SDL_Event e;

    while (rodando) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) rodando = false;
            
            // Tratamento de entrada (Funciona para Mouse e Toque)
            if (e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEBUTTONUP) {
                int mx = e.button.x, my = e.button.y;
                bool clicado = (e.type == SDL_MOUSEBUTTONDOWN);

                if (mx >= btnEsq.x && mx <= btnEsq.x + btnEsq.w && my >= btnEsq.y && my <= btnEsq.y + btnEsq.h) movEsq = clicado;
                if (mx >= btnDir.x && mx <= btnDir.x + btnDir.w && my >= btnDir.y && my <= btnDir.y + btnDir.h) movDir = clicado;
                if (clicado && mx >= btnPul.x && mx <= btnPul.x + btnPul.w && my >= btnPul.y && my <= btnPul.y + btnPul.h && estaNoChao) {
                    velY = -8.5f; estaNoChao = false;
                }
            }
        }

        // Movimento lateral contínuo
        if (movEsq) { posX -= 5.5f; angulo -= 9; }
        if (movDir) { posX += 5.5f; angulo += 9; }

        // Física
        velY += grav; posY += velY;
        if (posY + 50 >= chao.y) { 
            posY = chao.y - 50; 
            if (velY > 1.0f) velY *= bounce; else { velY = 0; estaNoChao = true; } 
        }

        // Lógica de Pontuação ao encostar na árvore
        for (int i = 0; i < 2; i++) {
            if (posX + 50 > arvores[i].x && posX < arvores[i].x + 50 && posY + 50 > arvores[i].y - 60) {
                contadorArvores++;
                if (contadorArvores >= 10) { 
                    totalPontos++; 
                    contadorArvores = 0; 
                }
                arvores[i].x = rand() % 700 + 50; // Respawn aleatório
            }
        }

        // --- RENDERIZAÇÃO ---
        SDL_SetRenderDrawColor(ren, 15, 15, 30, 255); // Fundo azul marinho
        SDL_RenderClear(ren);

        for (int i = 0; i < 2; i++) desenharArvore(ren, arvores[i].x, arvores[i].y);
        
        SDL_SetRenderDrawColor(ren, 34, 139, 34, 255); // Grama
        SDL_RenderFillRect(ren, &chao);

        // Botões e Marcas
        SDL_SetRenderDrawColor(ren, 60, 60, 60, 255);
        SDL_RenderFillRect(ren, &btnEsq); SDL_RenderFillRect(ren, &btnPul); SDL_RenderFillRect(ren, &btnDir);
        desenharMarcas(ren, btnEsq, btnPul, btnDir);
        
        // Placar no centro do topo
        desenharPontuacaoNoMeio(ren, totalPontos);

        desenharBlocoSolido(ren, posX, posY, 50, angulo);

        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }
    SDL_Quit();
    return 0;
}