#include <raylib.h>
#include <cmath>
#include "platform.h"
#include "commands.h"
#include "model.h"


void drawEye(int x, int y, bool closed);

int main() {
    InitWindow(600, 400, "VSA");
    SetTargetFPS(60);

    float timer = 0;
    bool closed = false;
    std::string input;
    std::string answer;

    while(!WindowShouldClose()) {

        timer++;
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
            if (runCommand(input) == false) {
                answer = askModel(input);
            } else {
                answer = "Done";
            }
            input.clear();
        }
        

        BeginDrawing();
        ClearBackground(BLACK);

        drawEye(GetScreenWidth() / 2 - 100, GetScreenHeight() / 2, closed);
        drawEye(GetScreenWidth() / 2 + 100, GetScreenHeight() / 2, closed);

        DrawText(input.c_str(), GetScreenWidth() / 2 - 100, GetScreenHeight() / 2 + 100, 10, WHITE);
        DrawText(answer.c_str(), GetScreenWidth() / 2 - 100, GetScreenHeight() / 2 + 150, 10, YELLOW);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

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