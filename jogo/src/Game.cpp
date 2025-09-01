#include "Game.h"                   // Declaração da classe Game (headers próprios do projeto)          
#include <iostream>                 // Para usar std::cerr/std::cout em mensagens de erro/log
#include <SDL2/SDL_image.h>         // SDL_image: carregar texturas (PNG/JPG/TIF)
#include <SDL2/SDL_mixer.h>         // SDL_mixer: tocar músicas/sons

using namespace std;                // Evita escrever std:: o tempo todo

// Inicializa o ponteiro estático Singleton com nullptr (ainda não existe instância)
Game* Game::instance = nullptr;

Game::Game(int w, int h) {          // Construtor: recebe largura e altura da janela
    if (instance != nullptr) {      // Garante o padrão Singleton (apenas 1 Game)
        cerr << "Erro: já existe uma instância de Game!" << endl;
        exit(1);                    // Aborta se alguém tentou criar mais de um Game
    }
    instance = this;                // Registra esta instância como a global única

    title  = "jogo zumbi";          // Título da janela (poderia vir por parâmetro)
    width  = w;                     // Largura da janela
    height = h;                     // Altura da janela

    // 1) Inicializa SDL (vídeo, áudio e timers). Retorno != 0 indica erro.
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) != 0) {
        cerr << "Erro ao inicializar SDL: " << SDL_GetError() << endl;
        exit(1);
    }

    // 2) Inicializa SDL_image pedindo loaders de JPG, PNG e TIF.
    int imgFlags = IMG_INIT_JPG | IMG_INIT_PNG | IMG_INIT_TIF;
    if ((IMG_Init(imgFlags) & imgFlags) != imgFlags) { // Confere se todos foram ativados
        cerr << "Erro ao inicializar SDL_image: " << IMG_GetError() << endl;
        exit(1);
    }

    // 3) Inicializa SDL_mixer pedindo decoders (OGG/MP3/FLAC).
    int mixFlags = MIX_INIT_OGG | MIX_INIT_MP3 | MIX_INIT_FLAC;
    if ((Mix_Init(mixFlags) & mixFlags) != mixFlags) { // Confere se todos foram ativados
        cerr << "Erro ao inicializar SDL_mixer: " << Mix_GetError() << endl;
        exit(1);
    }

    // Abre o áudio: frequência, formato, canais (estéreo) e tamanho do buffer.
    if (Mix_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT,
                      MIX_DEFAULT_CHANNELS, 1024) != 0) {
        cerr << "Erro ao abrir audio: " << Mix_GetError() << endl;
        exit(1);
    }
    Mix_AllocateChannels(32);       // Reserva até 32 canais simultâneos para efeitos/sons

    // 4) Cria a janela centralizada com o título e dimensões definidas.
    window = SDL_CreateWindow(title.c_str(),
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              width, height, 0);
    if (!window) {                  // Se falhar, pega a mensagem da SDL e aborta
        cerr << "Erro ao criar janela: " << SDL_GetError() << endl;
        exit(1);
    }

    // 5) Cria o renderer associado à janela. -1 = melhor driver disponível.
    // SDL_RENDERER_ACCELERATED pede aceleração por GPU (OpenGL/Direct3D).
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        cerr << "Erro ao criar renderer: " << SDL_GetError() << endl;
        exit(1);
    }


}

Game::~Game() {                     // Destrutor: desfaz tudo na ordem inversa da criação
    delete state;                   // Libera o State (que para música/texturas dele, etc.)

    Mix_CloseAudio();               // Fecha o dispositivo de áudio
    Mix_Quit();                     // Finaliza SDL_mixer (decoders)

    IMG_Quit();                     // Finaliza SDL_image (loaders)

    if (renderer) SDL_DestroyRenderer(renderer); // Destrói o renderer
    if (window)   SDL_DestroyWindow(window);     // Destrói a janela

    SDL_Quit();                     // Finaliza a SDL base (vídeo/áudio/timers)

    instance = nullptr;             // (Opcional) marca que não há mais instância ativa
}

// Loop principal do jogo: roda até o State pedir para sair
void Game::Run() {
    bool quit = false;
    SDL_Event e;

    while (!quit) {
        // processa eventos
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                quit = true; // sai se clicar no X
            }
        }

        // pinta tela de preto só pra ver que está "vivo"
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);

        SDL_Delay(33); // limita ~30 fps
    }
}

SDL_Renderer* Game::GetRenderer() {   // Acesso ao renderer para outras classes (Sprite)
    return renderer;
}

State* Game::GetState() {             // Acesso ao estado atual (se precisar)
    return state;
}

// Singleton: retorna a instância única; cria se ainda não existir
Game* Game::GetInstance(int w, int h) {
    if (instance == nullptr) {
        instance = new Game(w, h);    // Cria com as dimensões fornecidas
    }
    return instance;                   // Retorna o mesmo ponteiro sempre
}