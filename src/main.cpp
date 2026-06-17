#include <SFML/Graphics.hpp>
#include "imgui/imgui.h"
#include "imgui/imgui-SFML.h"

// MVC includes
#include "model/Avion.h"
#include "model/Piste.h"
#include "model/GameState.h"
#include "model/Instruction.h"
#include "repository/AvionRepository.h"
#include "repository/PisteRepository.h"
#include "repository/InstructionRepository.h"
#include "controller/AvionController.h"
#include "view/object/AvionRender.h"
#include "view/object/PisteRender.h"
#include "view/page/VolPage.h"
#include "view/page/TimerPage.h"
#include "view/page/HomePage.h"
#include "view/page/InsertAvionPage.h"
#include "view/page/InsertPistePage.h"
#include "view/page/InsertInstructionPage.h"
#include "view/page/ButtonPanel.h"
#include "config/Config.h"

int main()
{
    // -------------------------------------------------
    // 1. Create the SFML window
    // -------------------------------------------------
    sf::RenderWindow window(sf::VideoMode({Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT}), "Avion App");
    window.setFramerateLimit(Config::FRAMERATE_LIMIT);
    ImGui::SFML::Init(window);

    // -------------------------------------------------
    // 2. Load Data and Pages
    // -------------------------------------------------
    std::vector<Avion*> avions;
    std::vector<Piste*> pistes;
    std::vector<Instruction *> listInst;


    try {
        avions = AvionRepository::loadAllFromFile("data/avion.txt");
        pistes = PisteRepository::loadAllFromFile("data/piste.txt");
        listInst = InstructionRepository::loadInstruction("data/instructions.txt");

    } catch (const std::exception& e) {
        printf("Error loading file: %s\n", e.what());
        // non-fatal, arrays will simply be empty
    }

    GameState gameState;
    Avion* selectedAvion = nullptr;
    Piste* selectedPiste = nullptr;
    
    HomePage homePage(&gameState, avions, pistes, selectedAvion, selectedPiste);
    InsertAvionPage insertAvionPage(avions);
    InsertPistePage insertPistePage(pistes);
    InsertInstructionPage InsertInstructionPage(listInst);

    AvionController* controller = nullptr;
    AvionRender* avionRender = nullptr;
    PisteRender* pisteRender = nullptr;
    VolPage* volPage = nullptr;
    TimerPage timerPage(&gameState);
    ButtonPanel buttonPanel;

    sf::Clock deltaClock;

    // -------------------------------------------------
    // 3. Main loop
    // -------------------------------------------------
    while (window.isOpen())
    {
        // --- If Game just started, initialize component ---
        if (gameState.isGameStarted() && controller == nullptr) {
            controller = new AvionController(selectedAvion, selectedPiste, &gameState);
            pisteRender = new PisteRender(window, selectedPiste);
            avionRender = new AvionRender(window, selectedAvion, pisteRender);
            volPage = new VolPage(selectedAvion);
            timerPage.setAvion(selectedAvion);
        }

        // --- Handle events ---
        sf::Event event;
        while (window.pollEvent(event))
        {
            ImGui::SFML::ProcessEvent(window, event);

            if (event.type == sf::Event::Closed)
                window.close();

            if (gameState.isGameStarted()) {
                bool canInput = !gameState.isPaused() && !selectedAvion->getEnDecrochage() && !selectedAvion->getEnCoulee();
                if (canInput && !ImGui::GetIO().WantCaptureKeyboard) {
                    controller->handleEvent(event);
                }
            }
        }
        

        float dt = deltaClock.restart().asSeconds();

        // --- Only update physics and timer when NOT paused and in game ---
        if (gameState.isGameStarted() && !gameState.isPaused())
        {
            controller->processInstructions(listInst, selectedAvion, gameState);
            controller->update(dt);
            
            // The timer should only run if the plane is still "active"
            // If it's falling (stall) or sunken (coulee), we stop the timer 
            // but we KEEP updating physics to see the animation.
            if (!selectedAvion->getEnDecrochage() && !selectedAvion->getEnCoulee()) {
                gameState.addTime(dt);
            }
        }

        // --- ImGui frame ---
        ImGui::SFML::Update(window, sf::seconds(dt));

        // --- Clear ---
        window.clear(sf::Color(20, 30, 50));

        if (gameState.isGameStarted()) {
            avionRender->render();

            ImGui::SetNextWindowPos({10, 10});
            ImGui::SetNextWindowSize({260, 230});
            ImGui::Begin("HUD", nullptr,
                ImGuiWindowFlags_NoResize   |
                ImGuiWindowFlags_NoMove     |
                ImGuiWindowFlags_NoCollapse
            );
            volPage->render();
            ImGui::End();

            ImGui::SetNextWindowPos({Config::WINDOW_WIDTH - 210.f, 10.f});
            ImGui::SetNextWindowSize({200, 240});
            ImGui::Begin("Timer", nullptr,
                ImGuiWindowFlags_NoResize   |
                ImGuiWindowFlags_NoMove     |
                ImGuiWindowFlags_NoCollapse
            );
            timerPage.render();

            if (ImGui::Button("Screenshot", ImVec2(-1, 0))) {
                AvionRepository::screenshot(*selectedAvion, gameState, "data/screenshot.txt");
            }
            
            buttonPanel.render();
            
            if (controller) {
                controller->setUIInput(buttonPanel.isUpPressed(), buttonPanel.isDownPressed(), 
                                       buttonPanel.isLeftPressed(), buttonPanel.isRightPressed());
            }

            const char* menuLabel = "Menu";
            if (ImGui::Button(menuLabel, ImVec2(-1, 0))) {
                // 1. Stop the game and reset state
                gameState = GameState(); 

                // 2. Clean up pointers (this allows re-initialization on next play)
                delete controller;    controller = nullptr;
                delete avionRender;   avionRender = nullptr;
                delete pisteRender;   pisteRender = nullptr;
                delete volPage;       volPage = nullptr;

                // 3. Reload data to reset plane positions, fuel, etc.
                for (Avion* a : avions) delete a;
                for (Piste* p : pistes) delete p;
                avions = AvionRepository::loadAllFromFile("data/avion.txt");
                pistes = PisteRepository::loadAllFromFile("data/piste.txt");
                
                // 4. Update the homePage references (though they are references, the vector content has changed)
                // Actually, the vectors themselves were modified, so we are good.
                selectedAvion = nullptr;
                selectedPiste = nullptr;
            }

            ImGui::End();
        } else {
            // Render the menu system
            ImGui::SetNextWindowPos({200, 100}, ImGuiCond_FirstUseEver);
            ImGui::SetNextWindowSize({400, 400}, ImGuiCond_FirstUseEver);
            ImGui::Begin("Menu Principal", nullptr, ImGuiWindowFlags_NoCollapse);
            if (ImGui::BeginTabBar("MenuTabs")) {
                if (ImGui::BeginTabItem("Home")) {
                    homePage.render();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Inserer Avion")) {
                    insertAvionPage.render();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Inserer Piste")) {
                    insertPistePage.render();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Inserer Instructions")) {
                    InsertInstructionPage.render();
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
            ImGui::End();
        }

        // --- Display ---
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    delete controller;
    delete avionRender;
    delete pisteRender;
    delete volPage;
    
    for (Avion* a : avions) delete a;
    for (Piste* p : pistes) delete p;
    
    return 0;
}
