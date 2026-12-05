#include <raylib.h>
#include <cmath>
#include "platform.h"
#include "commands.h"
#include "model.h"
#include <iostream>
#include <sstream>
#include <future>
#include <chrono>

void drawEye(int x, int y, bool closed) {
    int eyeSize = 50;
    int colorEyePartSize = 30;
    int maxOffset = eyeSize - colorEyePartSize;
    Vector2 mouse = GetMousePosition();
    float dx = mouse.x - x;
    float dy = mouse.y - y;
    float distance = sqrt(dx*dx + dy*dy);
    if (distance > maxOffset) {
        dx = dx * maxOffset / distance;
        dy = dy * maxOffset / distance;
    }
    if (!closed) {
        DrawCircle(x, y, eyeSize, WHITE);
        DrawCircle(x + dx, y + dy, colorEyePartSize, GREEN);
        DrawCircle(x + dx, y + dy, colorEyePartSize / 2, BLACK);
    } else {
        DrawRectangle(x - 50, y, 100, 15, DARKGRAY);
    }
}

std::string wrapText(const std::string& text, int fontSize, int maxWidth) {
    std::istringstream stream(text);
    std::string word, line, result;

    while (stream >> word) {
        std::string candidate;
        if (line.empty()) {
            candidate = word;
        } else {
            candidate = line + " " + word;
        }

        if (MeasureText(candidate.c_str(), fontSize) > maxWidth && !line.empty()) {
            result += line + '\n';
            line = word;
        } else {
            line = candidate;
        }
    }
    return result + line;
}

int main() {
    InitWindow(600, 400, "VSA");
    SetTargetFPS(60);

    float timer = 0;
    bool closed = false;
    std::string input;
    std::string prevInput;
    std::string answer;
    std::string text;
    float scroll = 0;
    int fontSize = 20;
    Vector2 size = MeasureTextEx(GetFontDefault(), answer.c_str(), fontSize, fontSize / 10);
    float maxYOffset = size.y - 70;
    std::future<std::string> pending;

    while(!WindowShouldClose()) {

        timer++;
        scroll += GetMouseWheelMove() * 10;

        if (!closed && timer >= GetRandomValue(3 * 60, 5 * 60)) {
            closed = true;
            timer = 0;
        } else if (closed && timer >= 0.15 * 60) {
            closed = false;
            timer = 0;
        }
        
        int symbol = GetCharPressed();
        while(symbol != 0) {
            input  += (char)symbol;
            symbol = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE) && !input.empty()) {
            input.pop_back();
        }

        if (IsKeyPressed(KEY_ENTER) && !input.empty()) {
            if (runCommand(input)) {
                answer = "Done";
                prevInput = input;
                scroll = 0;
                input.clear();
            } else if (!pending.valid()) {
                pending = std::async(std::launch::async, askModel, input);
                answer = "Thinking...";
                prevInput = input;
                scroll = 0;
                input.clear();
            }
            size = MeasureTextEx(GetFontDefault(), answer.c_str(), fontSize, fontSize / 10);
            maxYOffset = size.y - 70 + fontSize * 2;
            std::cout << answer << std::endl;
        }
        
        if (scroll > 0) {
            scroll = 0;
        } else if (maxYOffset < 0) {
            scroll = 0;
        } else if (scroll < -maxYOffset) {
            scroll = -maxYOffset;
        }
        
        if (pending.valid() && pending.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
            answer = wrapText(pending.get(), fontSize, GetScreenWidth() - 40);
            scroll = 0;
            size = MeasureTextEx(GetFontDefault(), answer.c_str(), fontSize, fontSize / 10);
            maxYOffset = size.y - 70 + fontSize * 2;
            std::cout << answer << std::endl;
        }

        BeginDrawing();
        ClearBackground(BLACK);

        drawEye(GetScreenWidth() / 2 - 100, GetScreenHeight() / 2, closed);
        drawEye(GetScreenWidth() / 2 + 100, GetScreenHeight() / 2, closed);

        DrawText(input.c_str(), 20, GetScreenHeight() / 2 + 100, fontSize, WHITE);
        BeginScissorMode(10, GetScreenHeight() / 2 + 125, GetScreenWidth() - 20, 70);
        DrawText(answer.c_str(),  20, GetScreenHeight() / 2 + 150 + scroll, fontSize, YELLOW);
        EndScissorMode();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

