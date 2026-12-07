#include "Engine.h"

//#define RTT
#define POST_PROCESS

using namespace nu;

int main()
{
    SetWorkingDirectory("Assets");

    // INITIALIZATION
    Engine::Get().Initialize();

    auto& renderer = Engine::Get().GetRenderer();

    auto colorTexture = std::make_shared<Texture>();
    colorTexture->Create(
        renderer.GetWidth(),
        renderer.GetHeight(),
        SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
        SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,
        renderer
    );

    Resources().AddResource("render_texture", colorTexture);

    auto depthTexture = std::make_shared<Texture>();
    depthTexture->Create(
        renderer.GetWidth(),
        renderer.GetHeight(),
        SDL_GPU_TEXTUREFORMAT_D32_FLOAT,
        SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,
        renderer
    );

    Scene scene;
    scene.Load("scenes/scene-skybox.json");

    //for (int i = 0; i < 5; i++)
    //{
    //    auto cow = Factory::Instance().Create<Actor>("CowPrototype");
    //    cow->SetPosition({ (rand() % 41) - 20, -0.5, (rand() % 41) - 20 });
    //    cow->SetRotation({-90, rand() % 360, 0});
    //    scene.AddActor(std::move(cow));
    //}

    //for (int i = 0; i < 5; i++)
    //{
    //    auto horse = Factory::Instance().Create<Actor>("HorsePrototype");
    //    horse->SetPosition({ (rand() % 41) - 20, -0.5, (rand() % 41) - 20 });
    //    horse->SetRotation({-90, rand() % 360, 0});
    //    scene.AddActor(std::move(horse));
    //}

    //for (int i = 0; i < 5; i++)
    //{
    //    auto bull = Factory::Instance().Create<Actor>("BullPrototype");
    //    bull->SetPosition({ (rand() % 41) - 20, -0.5, (rand() % 41) - 20 });
    //    bull->SetRotation({-90, rand() % 360, 0});
    //    scene.AddActor(std::move(bull));
    //}

    //for (int i = 0; i < 5; i++)
    //{
    //    auto donkey = Factory::Instance().Create<Actor>("DonkeyPrototype");
    //    donkey->SetPosition({ (rand() % 41) - 20, -0.5, (rand() % 41) - 20 });
    //    donkey->SetRotation({-90, rand() % 360, 0});
    //    scene.AddActor(std::move(donkey));
    //}

    // MAIN LOOP
    bool quit = false;
    while (!quit) {

        // UPDATE
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            Engine::Get().GetEditor().ProcessEvent(event);

            if (event.type == SDL_EVENT_QUIT) {
                quit = true;
            }
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE) {
                quit = true;
            }
        }

        // ENGINE
        Engine::Get().Update();
        float dt = Engine::Get().GetTime().GetDeltaTime();
        float time = Engine::Get().GetTime().GetTime();

        // SCENE
        scene.Update(dt);

        // EDITOR
        Engine::Get().GetEditor().BeginFrame();
        Engine::Get().GetEditor().Update(scene);


        // RENDER
#ifdef RTT
        if (renderer.BeginFrame())
        {
            // render to texture
            scene.GetActorByName("CameraA")->SetActive(false);
            scene.GetActorByName("CameraB")->SetActive(true);
            scene.GetActorByName("Cube")->SetActive(false);

            renderer.BeginRenderPass(*colorTexture, *depthTexture);
            scene.Draw(renderer);
            renderer.EndRenderPass();

            // render to screen
            scene.GetActorByName("CameraA")->SetActive(true);
            scene.GetActorByName("CameraB")->SetActive(false);
            scene.GetActorByName("Cube")->SetActive(true);

            renderer.BeginRenderPass();
            scene.Draw(renderer);
            renderer.EndRenderPass();

            Engine::Get().GetEditor().Draw(renderer);
            renderer.EndFrame();
        }
#elif defined(POST_PROCESS)        
        if (renderer.BeginFrame())
        {
            // render to texture
            renderer.BeginRenderPass(*colorTexture, *depthTexture);
            scene.Draw(renderer);
            renderer.EndRenderPass();

            // render to screen
            renderer.BeginRenderPass();
            scene.GetActorByName("PostProcess")->Draw(renderer);
            renderer.EndRenderPass();

            Engine::Get().GetEditor().Draw(renderer);
            renderer.EndFrame();
        }
#else
        if (renderer.BeginFrame())
        {
            renderer.BeginRenderPass();

            scene.Draw(renderer);

            renderer.EndRenderPass();
            Engine::Get().GetEditor().Draw(renderer);

            renderer.EndFrame();
        }
#endif
    }

    Engine::Get().Shutdown();

    return 0;
}