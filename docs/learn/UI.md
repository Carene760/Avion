## IMGUI + SFML

```cpp
buttons:
ImGui::Button("Click"){}

JTextField:
static char buffer[128] = "";
ImGui::InputText("Name", buffer, 128);

ComboBox:
const char* items[] = { "Add", "Sub", "Mul", "Div" };
static int current = 0;

ImGui::Combo("Operation", &current, items, 4);

CheckBox:
static bool enabled = false;
ImGui::Checkbox("Enable", &enabled);

Slider:
static float v = 0.5f;
ImGui::SliderFloat("Value", &v, 0.0f, 1.0f);


Events:
static char text[128] = "Hello";

if (ImGui::Button("Change text"))
{
    strcpy(text, "New value");
}

equivalenet to Button clicked


Pressing a key:
if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
{
    std::cout << input << std::endl;
}

Pressing a key once only:
static bool lastS = false;

bool currentS = sf::Keyboard::isKeyPressed(sf::Keyboard::S);

if (currentS && !lastS)
{
    std::cout << input << std::endl;
}

lastS = currentS;


```

## Windows

```cpp

Creating a window:
sf::RenderWindow window(sf::VideoMode({480, 320}), "Calculatrice ImGui");
window.setFramerateLimit(60);

window.clear(sf::Color(30, 30, 30));
window.display();


Connection IMGUI to SFML: ImGui::SFML::Init(window);

MUST PUT THIS TO MAKE EVENTS POSSIBLE:
while (const std::optional event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        ImGui::SFML::Update(window, deltaClock.restart()); \\ wihtout this everything IMGUI is frozen

Creating a ImgUI windwo:
ImGui::SetNextWindowPos({0, 0});
ImGui::SetNextWindowSize({480, 320});


```

### IMGUI Layout

```cpp

ImGui::Text("First Line");
ImGui::Spacing();  // Adds ~8 pixels of vertical space
ImGui::Text("Second Line");

-----=

ImGui::Text("Section 1");
ImGui::Separator();  // Draws a line across the panel
ImGui::Text("Section 2");


----=

ImGui::Text("Name:");
ImGui::SameLine();  // Next item goes right next to "Name:"
ImGui::Text("John");  // Appears beside "Name:" instead of below

// Example for buttons on same row:
if (ImGui::Button("OK")) {
    // Do something
}
ImGui::SameLine();
if (ImGui::Button("Cancel")) {
    // Do something else
}



```
## SFML 2 VS SFML 3
```cpp

// SFML 2 — what you'll find on Google
sf::Event event;
while (window.pollEvent(event)) {
    if (event.type == sf::Event::Closed)
        window.close();
}

// SFML 3 — what you actually write
while (const std::optional event = window.pollEvent()) {
    if (event->is<sf::Event::Closed>())
        window.close();
}



// SFML 2
sf::VideoMode(1280, 720)

// SFML 3
sf::VideoMode({1280, 720})


// SFML 2
sprite.setPosition(100.f, 200.f);

// SFML 3
sprite.setPosition({100.f, 200.f});

```

## CardLyout pages 

```cpp

#include <SFML/Graphics.hpp>
#include "imgui/imgui.h"
#include "imgui/imgui-SFML.h"
#include <string>

// Pages enum — much cleaner than raw integers
// Equivalent to your card names in CardLayout
enum class Page {
    Home,
    Settings,
    About
};

int main() {
    sf::RenderWindow window(sf::VideoMode({480, 320}), "CardLayout Demo");
    window.setFramerateLimit(60);
    ImGui::SFML::Init(window);

    Page currentPage = Page::Home;  // start on Home

    // Some state used across pages
    char playerName[64] = "";
    float volume = 50.f;

    sf::Clock deltaClock;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        ImGui::SFML::Update(window, deltaClock.restart());

        ImGui::SetNextWindowPos({0, 0});
        ImGui::SetNextWindowSize({480, 320});
        ImGui::Begin("App", nullptr,
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoTitleBar
        );

        // -----------------------------------------------
        // NAV BAR — always visible, like a JTabbedPane
        // -----------------------------------------------
        if (ImGui::Button("Home"))     currentPage = Page::Home;
        ImGui::SameLine();
        if (ImGui::Button("Settings")) currentPage = Page::Settings;
        ImGui::SameLine();
        if (ImGui::Button("About"))    currentPage = Page::About;

        ImGui::Separator();
        ImGui::Spacing();

        // -----------------------------------------------
        // PAGE CONTENT — only one renders at a time
        // Exact equivalent of CardLayout.show()
        // -----------------------------------------------
        if (currentPage == Page::Home) {
            ImGui::Text("Bienvenue sur Home!");
            ImGui::Spacing();
            ImGui::Text("Nom du joueur:");
            ImGui::SetNextItemWidth(200);
            ImGui::InputText("##name", playerName, sizeof(playerName));
            ImGui::Spacing();
            if (ImGui::Button("Aller aux settings", {150, 30}))
                currentPage = Page::Settings;  // navigate programmatically
        }

        else if (currentPage == Page::Settings) {
            ImGui::Text("Parametres");
            ImGui::Spacing();
            ImGui::Text("Volume:");
            ImGui::SetNextItemWidth(200);
            ImGui::SliderFloat("##vol", &volume, 0.f, 100.f);
            ImGui::Spacing();
            ImGui::Text("Volume actuel: %.0f%%", volume);
            ImGui::Spacing();
            if (ImGui::Button("Retour", {80, 30}))
                currentPage = Page::Home;
        }

        else if (currentPage == Page::About) {
            ImGui::Text("A propos");
            ImGui::Spacing();
            ImGui::TextColored({0.4f, 0.8f, 1.f, 1.f}, "Avion Game v1.0");
            ImGui::Text("Fait avec SFML 3 + ImGui");
            ImGui::Spacing();
            if (ImGui::Button("Retour", {80, 30}))
                currentPage = Page::Home;
        }

        ImGui::End();

        window.clear(sf::Color(30, 30, 30));
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}

```


## Drawing

```cpp

Rectangle:
sf::RectangleShape plane(sf::Vector2f(60, 30));
plane.setFillColor(sf::Color::Red);
plane.setOrigin(60, 30);  // Bottom-right corner (width, height)
// Now setPosition() refers to the BOTTOM-RIGHT corner
plane.setPosition(400, 360);  // Bottom-right corner at (400, 360)

```