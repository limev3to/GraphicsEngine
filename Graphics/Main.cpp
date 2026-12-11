#include "Engine.h"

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

    // Normal Spots
    for (int i = 0; i < 110; i++)
    {
        auto cow = Factory::Instance().Create<Actor>("NormalSpot");
        cow->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        cow->SetRotation({ 0, rand() % 360, 0 });
        scene.AddActor(std::move(cow));
    }

    // Reflection Spots
    for (int i = 0; i < 110; i++)
    {
        auto cow = Factory::Instance().Create<Actor>("ReflectSpot");
        cow->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        cow->SetRotation({ 0, rand() % 360, 0 });
        scene.AddActor(std::move(cow));
    }

    // Refraction Spots
    for (int i = 0; i < 110; i++)
    {
        auto cow = Factory::Instance().Create<Actor>("RefractSpot");
        cow->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        cow->SetRotation({ 0, rand() % 360, 0 });
        scene.AddActor(std::move(cow));
    }

    // Lava Spots
    for (int i = 0; i < 110; i++)
    {
        auto cow = Factory::Instance().Create<Actor>("LavaSpot");
        cow->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        cow->SetRotation({ 0, rand() % 360, 0 });
        scene.AddActor(std::move(cow));
    }

    // Normal Cow2's
    for (int i = 0; i < 110; i++)
    {
        auto cow = Factory::Instance().Create<Actor>("NormalCow2");
        cow->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        cow->SetRotation({ -90, rand() % 360, 0 });
        scene.AddActor(std::move(cow));
    }

    // Reflection Cow2's
    for (int i = 0; i < 110; i++)
    {
        auto cow = Factory::Instance().Create<Actor>("ReflectCow2");
        cow->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        cow->SetRotation({-90, rand() % 360, 0});
        scene.AddActor(std::move(cow));
    }

    // Refraction Cow2's
    for (int i = 0; i < 110; i++)
    {
        auto cow = Factory::Instance().Create<Actor>("RefractCow2");
        cow->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        cow->SetRotation({ -90, rand() % 360, 0 });
        scene.AddActor(std::move(cow));
    }

    // Normal Bulls
    for (int i = 0; i < 110; i++)
    {
        auto bull = Factory::Instance().Create<Actor>("NormalBull");
        bull->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        bull->SetRotation({ -90, rand() % 360, 0 });
        scene.AddActor(std::move(bull));
    }

    // Reflection Bulls
    for (int i = 0; i < 110; i++)
    {
        auto bull = Factory::Instance().Create<Actor>("ReflectBull");
        bull->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        bull->SetRotation({ -90, rand() % 360, 0 });
        scene.AddActor(std::move(bull));
    }

    // Refraction Bulls
    for (int i = 0; i < 110; i++)
    {
        auto bull = Factory::Instance().Create<Actor>("RefractBull");
        bull->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        bull->SetRotation({ -90, rand() % 360, 0 });
        scene.AddActor(std::move(bull));
    }

    // Normal Horses
    for (int i = 0; i < 110; i++)
    {
        auto horse = Factory::Instance().Create<Actor>("NormalHorse");
        horse->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        horse->SetRotation({-90, rand() % 360, 0});
        scene.AddActor(std::move(horse));
    }

    // Reflection Horses
    for (int i = 0; i < 110; i++)
    {
        auto horse = Factory::Instance().Create<Actor>("ReflectHorse");
        horse->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        horse->SetRotation({ -90, rand() % 360, 0 });
        scene.AddActor(std::move(horse));
    }    
    
    // Refraction Horses
    for (int i = 0; i < 110; i++)
    {
        auto horse = Factory::Instance().Create<Actor>("RefractHorse");
        horse->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        horse->SetRotation({ -90, rand() % 360, 0 });
        scene.AddActor(std::move(horse));
    }

    // Normal Donkeys
    for (int i = 0; i < 110; i++)
    {
        auto donkey = Factory::Instance().Create<Actor>("NormalDonkey");
        donkey->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        donkey->SetRotation({ -90, rand() % 360, 0 });
        scene.AddActor(std::move(donkey));
    }

    // Reflection Donkeys
    for (int i = 0; i < 110; i++)
    {
        auto donkey = Factory::Instance().Create<Actor>("ReflectDonkey");
        donkey->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        donkey->SetRotation({ -90, rand() % 360, 0 });
        scene.AddActor(std::move(donkey));
    }

    // Refraction Donkeys
    for (int i = 0; i < 110; i++)
    {
        auto donkey = Factory::Instance().Create<Actor>("RefractDonkey");
        donkey->SetPosition({ (rand() % 501) - 250, -0.5, (rand() % 121) - 60 });
        donkey->SetRotation({-90, rand() % 360, 0});
        scene.AddActor(std::move(donkey));
    }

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