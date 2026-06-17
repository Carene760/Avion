#!/bin/bash
BUILD=build

mkdir -p "$BUILD"

if [ ! -f "$BUILD/imgui_precompiled.o" ]; then
    echo "Compiling ImGui (one time only)..."

    g++ -std=c++17 -O2 -c \
        imgui/imgui.cpp \
        imgui/imgui_draw.cpp \
        imgui/imgui_tables.cpp \
        imgui/imgui_widgets.cpp \
        imgui/imgui-SFML.cpp \
        -I./imgui \
        -w

    echo "Linking ImGui objects..."

    g++ -std=c++17 -r \
        imgui.o \
        imgui_draw.o \
        imgui_tables.o \
        imgui_widgets.o \
        imgui-SFML.o \
        -o "$BUILD/imgui_precompiled.o"

    rm imgui.o imgui_draw.o imgui_tables.o imgui_widgets.o imgui-SFML.o

    echo "ImGui ready."
else
    echo "ImGui already compiled, skipping."
fi

echo "Compiling game..."

FILES=$(find src -name "*.cpp")

g++ -std=c++17 -O2 \
    $FILES \
    "$BUILD/imgui_precompiled.o" \
    -o "$BUILD/avion" \
    -I. \
    -I./imgui \
    -Iinclude \
    -lsfml-graphics \
    -lsfml-window \
    -lsfml-system \
    -lGL \
    -w

if [ $? -ne 0 ]; then
    echo "Compilation failed!"
    exit 1
fi

echo "Running game..."
./"$BUILD"/avion