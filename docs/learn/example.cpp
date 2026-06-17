#include <SFML/Graphics.hpp>
#include "imgui/imgui.h"
#include "imgui/imgui-SFML.h"
#include <string>
#include <stdexcept>

int main() {
    sf::RenderWindow window(sf::VideoMode({480, 320}), "Calculatrice ImGui");
    window.setFramerateLimit(60);
    ImGui::SFML::Init(window);

    // --- State ---
    char inputA[64] = "";   // Like a JTextField
    char inputB[64] = "";   // Like a JTextField
    std::string result = "Resultat: ?";
    std::string errorMsg = "";

    sf::Clock deltaClock;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        ImGui::SFML::Update(window, deltaClock.restart());

        // --- Main Window ---
        ImGui::SetNextWindowPos({0, 0});
        ImGui::SetNextWindowSize({480, 320});
        ImGui::Begin("Calculatrice", nullptr,
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoCollapse
        );

        ImGui::Text("Entrez deux nombres:");
        ImGui::Spacing();

        // --- JTextField equivalent ---
        // InputText = JTextField
        ImGui::Text("Nombre A:");
        ImGui::SetNextItemWidth(200);
        ImGui::InputText("##a", inputA, sizeof(inputA));  // ## hides the label

        ImGui::Text("Nombre B:");
        ImGui::SetNextItemWidth(200);
        ImGui::InputText("##b", inputB, sizeof(inputB));

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        // --- Buttons (like JButton) ---
        // SameLine() = puts next widget on same row (like FlowLayout in Swing)
        if (ImGui::Button("+", {60, 30})) {
            try {
                float a = std::stof(inputA);
                float b = std::stof(inputB);
                result = "Resultat: " + std::to_string(a + b);
                errorMsg = "";
            } catch (...) { errorMsg = "Erreur: entrez des nombres valides!"; }
        }
        ImGui::SameLine();
        if (ImGui::Button("-", {60, 30})) {
            try {
                float a = std::stof(inputA);
                float b = std::stof(inputB);
                result = "Resultat: " + std::to_string(a - b);
                errorMsg = "";
            } catch (...) { errorMsg = "Erreur: entrez des nombres valides!"; }
        }
        ImGui::SameLine();
        if (ImGui::Button("x", {60, 30})) {
            try {
                float a = std::stof(inputA);
                float b = std::stof(inputB);
                result = "Resultat: " + std::to_string(a * b);
                errorMsg = "";
            } catch (...) { errorMsg = "Erreur: entrez des nombres valides!"; }
        }
        ImGui::SameLine();
        if (ImGui::Button("/", {60, 30})) {
            try {
                float a = std::stof(inputA);
                float b = std::stof(inputB);
                if (b == 0) { errorMsg = "Erreur: division par zero!"; }
                else {
                    result = "Resultat: " + std::to_string(a / b);
                    errorMsg = "";
                }
            } catch (...) { errorMsg = "Erreur: entrez des nombres valides!"; }
        }
        ImGui::SameLine();
        if (ImGui::Button("Reset", {60, 30})) {
            inputA[0] = '\0';   // clear like setText("") in Swing
            inputB[0] = '\0';
            result = "Resultat: ?";
            errorMsg = "";
        }

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        // --- Result display (like JLabel) ---
        ImGui::TextColored({0.4f, 1.0f, 0.4f, 1.0f}, "%s", result.c_str());

        // --- Error display ---
        if (!errorMsg.empty()) {
            ImGui::TextColored({1.0f, 0.3f, 0.3f, 1.0f}, "%s", errorMsg.c_str());
        }

        ImGui::End();

        // --- Render ---
        window.clear(sf::Color(30, 30, 30));
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}