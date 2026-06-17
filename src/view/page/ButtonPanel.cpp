#include "view/page/ButtonPanel.h"
#include "config/Config.h"

ButtonPanel::ButtonPanel()
    : upPressed(false), downPressed(false), leftPressed(false), rightPressed(false)
{
}

void ButtonPanel::render() {
    float windowWidth = Config::WINDOW_WIDTH;
    
    // Position it in the top middle between HUD and Timer
    ImGui::SetNextWindowPos({windowWidth / 2.0f - 85.0f, 10.0f}, ImGuiCond_Always);
    ImGui::SetNextWindowSize({170.0f, 110.0f}, ImGuiCond_Always);
    
    ImGui::Begin("Controls", nullptr, 
        ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);

    // By enabling PushButtonRepeat, ImGui::Button will natively return true
    // exactly like an OS keyboard (fires once -> delays -> fires repeatedly).
    // Our Controller's KeyRepeatTimer will elegantly treat each pulse as a fresh 1-tick press!
    // We use ImGui::IsItemActive() to track if the ui button is currently being held down.
    // This provides a continuous 'true' state, which feeds perfectly into our Controller's KeyRepeatTimer.
    
    // Up button (centered)
    ImGui::SetCursorPosX(65.0f);
    ImGui::Button("UP", ImVec2(40, 30));
    upPressed = ImGui::IsItemActive();

    // Second row: Left, Down, Right
    ImGui::Button("LEFT", ImVec2(40, 30));
    leftPressed = ImGui::IsItemActive();
    
    ImGui::SameLine();
    ImGui::Button("DOWN", ImVec2(40, 30));
    downPressed = ImGui::IsItemActive();

    ImGui::SameLine();
    ImGui::Button("RIGHT", ImVec2(40, 30));
    rightPressed = ImGui::IsItemActive();

    ImGui::End();
}
