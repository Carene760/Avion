#pragma once

#include "imgui/imgui.h"

// VIEW: ButtonPanel displays on-screen directional buttons.
// It tracks if they are actively being held down so the controller can process them.
class ButtonPanel {
private:
    bool upPressed;
    bool downPressed;
    bool leftPressed;
    bool rightPressed;

public:
    ButtonPanel();
    
    void render();

    bool isUpPressed() const { return upPressed; }
    bool isDownPressed() const { return downPressed; }
    bool isLeftPressed() const { return leftPressed; }
    bool isRightPressed() const { return rightPressed; }
};
