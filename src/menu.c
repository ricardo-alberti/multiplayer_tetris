#define MAX_INPUT_CHARS 20

typedef enum {
    MENU_STATE_INPUT = 0,
    MENU_STATE_CONNECTING,
    MENU_STATE_ERROR
} MenuState;

typedef struct
{
    const Rectangle textBox;
    const Rectangle textBox2;
    const Rectangle textBox3;

    char server[MAX_INPUT_CHARS + 1];
    char port[MAX_INPUT_CHARS + 1];
    char error_message[64];
    bool mouseOnText;
    bool mouseOnText2;
    int letterCount;
    int letterCount2;
    int framesCounter;
    bool is_active;
    MenuState state;
} Menu;

void
update_menu(Menu *menu)
{
    if (menu->state == MENU_STATE_CONNECTING) return;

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
    int framesCounter = menu.framesCounter;
    int letterCount = menu.letterCount;
    int letterCount2 = menu.letterCount2;

    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawText("Multiplayer Tetris", 200, 0, 40, GRAY);

    DrawText("Server", 240, 75, 20, GRAY);
    DrawRectangleRec(textBox, LIGHTGRAY);
    if (mouseOnText)
    {
        DrawRectangleLines((int)textBox.x, (int)textBox.y, (int)textBox.width, (int)textBox.height, RED);

        if (letterCount < MAX_INPUT_CHARS)
        {
            if (((framesCounter/20)%2) == 0) 
            {
                DrawText("_", (int)textBox.x + 8 + MeasureText(server, 35), (int)textBox.y + 12, 35, MAROON);
            }
        }
    }
    else DrawRectangleLines((int)textBox.x, (int)textBox.y, (int)textBox.width, (int)textBox.height, DARKGRAY);
    DrawText(server, (int)textBox.x + 5, (int)textBox.y + 8, 35, MAROON);

    DrawText("Port", 240, 175, 20, GRAY);
    DrawRectangleRec(textBox2, LIGHTGRAY);
    if (mouseOnText2)
    {
        DrawRectangleLines((int)textBox2.x, (int)textBox2.y, (int)textBox2.width, (int)textBox2.height, RED);
        if (letterCount2 < MAX_INPUT_CHARS)
        {
            if (((framesCounter/20)%2) == 0)
            {
                DrawText("_", (int)textBox2.x + MeasureText(port, 35), (int)textBox2.y + 12, 35, MAROON);
            }
        }
    }
    else DrawRectangleLines((int)textBox2.x, (int)textBox2.y, (int)textBox2.width, (int)textBox2.height, DARKGRAY);
    DrawText(port, (int)textBox2.x + 5, (int)textBox2.y + 8, 35, MAROON);

    DrawRectangleRec(textBox3, RED);
    DrawText("Find match", (int)textBox3.x + 15, (int)textBox3.y + 8, 35, RAYWHITE);

    if (menu.state == MENU_STATE_CONNECTING)
    {
        DrawText("Connecting to server...", (int)textBox3.x, (int)textBox3.y + 60, 20, DARKBLUE);
    }
    else if (menu.state == MENU_STATE_ERROR)
    {
        DrawText(menu.error_message, (int)textBox3.x, (int)textBox3.y + 60, 20, RED);
    }

    EndDrawing();
}
