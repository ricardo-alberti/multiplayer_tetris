#include "raylib.h"

#define MAX_INPUT_CHARS 9

typedef struct
{
    const Rectangle textBox;
    const Rectangle textBox2;
    const Rectangle textBox3;

    char server[MAX_INPUT_CHARS + 1];
    char port[MAX_INPUT_CHARS + 1];
    bool mouseOnText;
    bool mouseOnText2;
    int letterCount;
    int letterCount2;
    int framesCounter;
    bool is_active;
} Menu;

void
update_menu(Menu *menu)
{
    const Rectangle textBox = menu->textBox;
    const Rectangle textBox2 = menu->textBox2;

    int *letterCount = &menu->letterCount;
    int *letterCount2 = &menu->letterCount2;
    int *framesCounter = &menu->framesCounter;
    bool *mouseOnText = &menu->mouseOnText;
    bool *mouseOnText2 = &menu->mouseOnText2;
    char *server = menu->server;
    char *port = menu->port;

    if (CheckCollisionPointRec(GetMousePosition(), textBox)) *mouseOnText = true;
    else *mouseOnText = false;

    if (CheckCollisionPointRec(GetMousePosition(), textBox2)) *mouseOnText2 = true;
    else *mouseOnText2 = false;

    if (*mouseOnText)
    {
        SetMouseCursor(MOUSE_CURSOR_IBEAM);

        int key = GetCharPressed();
        while (key > 0)
        {
            if ((key >= 32) && (key <= 125) && (*letterCount < MAX_INPUT_CHARS))
            {
                server[*letterCount] = (char)key;
                server[*letterCount+1] = '\0';
                (*letterCount)++;
            }

            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE))
        {
            (*letterCount)--;
            if (*letterCount < 0) *letterCount = 0;
            server[*letterCount] = '\0';
        }
    }
    else if (*mouseOnText2)
    {
        SetMouseCursor(MOUSE_CURSOR_IBEAM);

        int key = GetCharPressed();
        while (key > 0)
        {
            if ((key >= 32) && (key <= 125) && (*letterCount2 < MAX_INPUT_CHARS))
            {
                port[*letterCount2] = (char)key;
                port[*letterCount2+1] = '\0';
                (*letterCount2)++;
            }

            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE))
        {
            (*letterCount2)--;
            if (*letterCount2 < 0) *letterCount2 = 0;
            port[*letterCount2] = '\0';
        }
    }
    else SetMouseCursor(MOUSE_CURSOR_DEFAULT);

    if (*mouseOnText || *mouseOnText2) (*framesCounter)++;
    else *framesCounter = 0;
}

void
render_menu(Menu menu)
{
        Rectangle textBox = menu.textBox;
        Rectangle textBox2 = menu.textBox2;
        Rectangle textBox3 = menu.textBox3;

        char *server = menu.server;
        char *port = menu.port;
        bool mouseOnText = menu.mouseOnText;
        bool mouseOnText2 = menu.mouseOnText2;
        int letterCount = menu.letterCount;
        int letterCount2 = menu.letterCount2;
        int framesCounter = menu.framesCounter;

        DrawText("Multiplayer Tetris", 200, 0, 40, GRAY);

        DrawText("Server", 240, 75, 20, GRAY);
        DrawRectangleRec(textBox, LIGHTGRAY);
        if (mouseOnText) DrawRectangleLines((int)textBox.x, (int)textBox.y, (int)textBox.width, (int)textBox.height, RED);
        else DrawRectangleLines((int)textBox.x, (int)textBox.y, (int)textBox.width, (int)textBox.height, DARKGRAY);
        DrawText(server, (int)textBox.x + 5, (int)textBox.y + 8, 35, MAROON);

        DrawText("Port", 240, 175, 20, GRAY);
        DrawRectangleRec(textBox2, LIGHTGRAY);
        if (mouseOnText2) DrawRectangleLines((int)textBox2.x, (int)textBox2.y, (int)textBox2.width, (int)textBox2.height, RED);
        else DrawRectangleLines((int)textBox2.x, (int)textBox2.y, (int)textBox2.width, (int)textBox2.height, DARKGRAY);
        DrawText(port, (int)textBox2.x + 5, (int)textBox2.y + 8, 35, MAROON);

        DrawRectangleRec(textBox3, RED);
        DrawText("Find match", (int)textBox3.x + 15, (int)textBox3.y + 8, 35, RAYWHITE);

        //DrawText(TextFormat("INPUT CHARS: %i/%i", letterCount, MAX_INPUT_CHARS), 315, 250, 20, DARKGRAY);

        if (mouseOnText)
        {
            if (letterCount < MAX_INPUT_CHARS)
            {
                if (((framesCounter/20)%2) == 0) DrawText("_", (int)textBox.x + 8 + MeasureText(server, 40), (int)textBox.y + 12, 40, MAROON);
            }
            //else DrawText("Press BACKSPACE to delete chars...", 230, 300, 20, GRAY);
        }

        else if (mouseOnText2)
        {
            if (letterCount2 < MAX_INPUT_CHARS)
            {
                if (((framesCounter/20)%2) == 0) DrawText("_", (int)textBox2.x + 8 + MeasureText(port, 40), (int)textBox2.y + 12, 40, MAROON);
            }
            //else DrawText("Press BACKSPACE to delete chars...", 230, 300, 20, GRAY);
        }
}

bool IsAnyKeyPressed()
{
    bool keyPressed = false;
    int key = GetKeyPressed();

    if ((key >= 32) && (key <= 126)) keyPressed = true;

    return keyPressed;
}

int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib [text] example - input box");

    Menu menu = { 
        .textBox = (Rectangle){ screenWidth/2.0f - 100, 100, 225, 50 },
        .textBox2 = (Rectangle){ screenWidth/2.0f - 100, 200, 225, 50 },
        .textBox3 = (Rectangle){ screenWidth/2.0f - 100, 300, 225, 50 },
        .is_active = true,
        .letterCount = 0,
        .letterCount2 = 0,
        .mouseOnText = false,
        .mouseOnText2 = false,
        .framesCounter = 0
    };

    menu.server[0] = '\0';

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        if (menu.is_active)
        {
            update_menu(&menu);

            BeginDrawing();
                ClearBackground(RAYWHITE);
                render_menu(menu);
            EndDrawing();
        }
    }

    CloseWindow();

    return 0;
}
