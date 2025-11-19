#ifndef GAMESTATE_H
#define GAMESTATE_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "GameObject.h"
#include <memory>
#include <vector>

class GameState{
    public:
        GameState();
        ~GameState();

        virtual void LoadAssets();
        virtual void Update(float dt);
        virtual void Render();

        virtual void Start();
        virtual void Pause();
        virtual void Resume();

        std::weak_ptr<GameObject> virtual AddObject(GameObject* object);
        std::weak_ptr<GameObject> virtual GetObjectPtr(GameObject* object);

        bool PopRequested();
        bool QuitRequested();

        protected:
            void StartArray();
            virtual void UpdateArray(float dt);
            virtual void RenderArray();
            
            bool popRequested;
            bool quitRequested;
            bool started;

            std::vector<std::shared_ptr<GameObject>> objectArray;
    };



#endif