#define WINDOW_W 700
#define WINDOW_H 700

#define MAX_INPUT_CHARS 20
#define TITLE_FONT_SIZE 40
#define FIELD_FONT_SIZE 20
#define BUTTON_FONT_SIZE 30
#define INPUT_FONT_SIZE 30

#define BLOCK_SIZE 25
#define IN_GAME_FONT_SIZE 20

typedef enum {
    MENU_STATE_INPUT = 0,
    MENU_STATE_CONNECTING,
    MENU_STATE_ERROR
} MenuState;

typedef struct {
    Rectangle textBoxName;
    Rectangle textBoxServer;
    Rectangle textBoxPort;
    Rectangle textBoxButton;

    char name[MAX_INPUT_CHARS + 1];
    char server[MAX_INPUT_CHARS + 1];
    char port[MAX_INPUT_CHARS + 1];
    char error_message[64];

    bool mouseOnName;
    bool mouseOnServer;
    bool mouseOnPort;

    int letterCountName;
    int letterCountServer;
    int letterCountPort;

    int framesCounter;
    bool is_active;
    MenuState state;
} Menu;

static void
render_player_state(const PlayerState* state,
        Color color,
        int* offset_w,
        int* offset_h,
        char bag[TETROMINO_TYPE])
{
    const Tetromino *tetromino = &state->tetromino;
    const int next_piece_idx = (state->piece_idx + 1) % TETROMINO_TYPE;

    // PLAYER 1
    DrawText(state->name, *offset_w, *offset_h, IN_GAME_FONT_SIZE, BLACK);
    *offset_h += IN_GAME_FONT_SIZE;
    DrawText(TextFormat("Score: %08i", state->score), *offset_w, *offset_h, IN_GAME_FONT_SIZE, BLACK);
    *offset_h += IN_GAME_FONT_SIZE * 2;

    for (int i = 0; i < PLAYFIELD_H; i++)
    {
        for (int j = 0; j < PLAYFIELD_W; j++)
        {
            DrawRectangleLines(j * BLOCK_SIZE + *offset_w, i * BLOCK_SIZE + *offset_h, BLOCK_SIZE, BLOCK_SIZE, LIGHTGRAY);

            if (state->playfield[i][j] != 0)
            {
                DrawRectangle(j * BLOCK_SIZE + *offset_w, i * BLOCK_SIZE + *offset_h, BLOCK_SIZE, BLOCK_SIZE, DARKGRAY);
            }
        }
    }

    for (int i = 0; i < TETROMINO_H; i++)
    {
        for (int j = 0; j < TETROMINO_W; j++)
        {
            if (GET_BLOCK(tetromino, i, j))
            {
                int px = tetromino->x + j;
                int py = tetromino->y + i;

                if (py >= 0 && py < PLAYFIELD_H && px >= 0 && px < PLAYFIELD_W)
                {
                    DrawRectangle(px * BLOCK_SIZE + *offset_w, py * BLOCK_SIZE + *offset_h, BLOCK_SIZE, BLOCK_SIZE, color);
                }
            }
        }
    }

    Tetromino next_piece = *tetromino;
    next_piece.rotation = 0;
    next_piece.type = bag[next_piece_idx] - '0';

    *offset_h += IN_GAME_FONT_SIZE;
    DrawText("Next Piece", *offset_w, PLAYFIELD_H * BLOCK_SIZE + *offset_h, IN_GAME_FONT_SIZE, BLACK);
    *offset_h += IN_GAME_FONT_SIZE;
    
    for (int i = 0; i < TETROMINO_H; i++)
    {
        for (int j = 0; j < TETROMINO_W; j++)
        {
            if (GET_BLOCK(&next_piece, i, j))
            {
                DrawRectangle(j * BLOCK_SIZE + *offset_w, i * BLOCK_SIZE + PLAYFIELD_H * BLOCK_SIZE + *offset_h + IN_GAME_FONT_SIZE, BLOCK_SIZE, BLOCK_SIZE, color);
            }
        }
    }

    *offset_h = WINDOW_H/2 - (PLAYFIELD_H * BLOCK_SIZE + IN_GAME_FONT_SIZE*3 + BLOCK_SIZE * TETROMINO_H)/2;
    *offset_w += PLAYFIELD_W * BLOCK_SIZE + BLOCK_SIZE * 2;
}

void
render_game(const PlayerState* curr_state,
        const PlayerState* opponent_state,
        char bag[TETROMINO_TYPE])
{
    int offset_w = WINDOW_W/2 - (PLAYFIELD_W * BLOCK_SIZE) - BLOCK_SIZE;
    int offset_h = WINDOW_H/2 - (PLAYFIELD_H * BLOCK_SIZE + IN_GAME_FONT_SIZE*3 + BLOCK_SIZE * TETROMINO_H)/2;

    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawLine(WINDOW_W / 2, 0, WINDOW_W / 2, WINDOW_H, LIGHTGRAY);

    render_player_state(curr_state, BLUE, &offset_w, &offset_h, bag);
    render_player_state(opponent_state, RED, &offset_w, &offset_h, bag);

    EndDrawing();
}

void
update_menu_layout(Menu *menu) {
    const int offset_h = (WINDOW_H - 360) / 2;

    int title_y    = offset_h;
    int name_l_y   = title_y + 50;
    int name_b_y   = name_l_y + 20;
    int server_l_y = name_b_y + 45;
    int server_b_y = server_l_y + 20;
    int port_l_y   = server_b_y + 45;
    int port_b_y   = port_l_y + 20;
    int button_y   = port_b_y + 50;

    menu->textBoxName   = (Rectangle){ WINDOW_W/2.0f - 112.5f, (float)name_b_y, 225, 40 };
    menu->textBoxServer = (Rectangle){ WINDOW_W/2.0f - 112.5f, (float)server_b_y, 225, 40 };
    menu->textBoxPort   = (Rectangle){ WINDOW_W/2.0f - 112.5f, (float)port_b_y, 225, 40 };
    menu->textBoxButton = (Rectangle){ WINDOW_W/2.0f - 112.5f, (float)button_y, 225, 40 };
}

void
update_menu(Menu *menu) {
    if (menu->state == MENU_STATE_CONNECTING) return;

    const Rectangle textBoxName = menu->textBoxName;
    const Rectangle textBoxServer = menu->textBoxServer;
    const Rectangle textBoxPort = menu->textBoxPort;

    int *letterCountName = &menu->letterCountName;
    int *letterCountServer = &menu->letterCountServer;
    int *letterCountPort = &menu->letterCountPort;
    int *framesCounter = &menu->framesCounter;

    bool *mouseOnName = &menu->mouseOnName;
    bool *mouseOnServer = &menu->mouseOnServer;
    bool *mouseOnPort = &menu->mouseOnPort;

    char *name = menu->name;
    char *server = menu->server;
    char *port = menu->port;

    Vector2 mousePos = GetMousePosition();

    *mouseOnName   = CheckCollisionPointRec(mousePos, textBoxName);
    *mouseOnServer = CheckCollisionPointRec(mousePos, textBoxServer);
    *mouseOnPort   = CheckCollisionPointRec(mousePos, textBoxPort);

    if (*mouseOnName)
    {
        SetMouseCursor(MOUSE_CURSOR_IBEAM);
        int key = GetCharPressed();
        while (key > 0)
        {
            if ((key >= 32) && (key <= 125) && (*letterCountName < MAX_INPUT_CHARS))
            {
                name[*letterCountName] = (char)key;
                name[*letterCountName+1] = '\0';
                (*letterCountName)++;
            }
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE))
        {
            (*letterCountName)--;
            if (*letterCountName < 0) *letterCountName = 0;
            name[*letterCountName] = '\0';
        }
    }
    else if (*mouseOnServer)
    {
        SetMouseCursor(MOUSE_CURSOR_IBEAM);
        int key = GetCharPressed();
        while (key > 0)
        {
            if ((key >= 32) && (key <= 125) && (*letterCountServer < MAX_INPUT_CHARS))
            {
                server[*letterCountServer] = (char)key;
                server[*letterCountServer+1] = '\0';
                (*letterCountServer)++;
            }
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE))
        {
            (*letterCountServer)--;
            if (*letterCountServer < 0) *letterCountServer = 0;
            server[*letterCountServer] = '\0';
        }
    }
    else if (*mouseOnPort)
    {
        SetMouseCursor(MOUSE_CURSOR_IBEAM);
        int key = GetCharPressed();
        while (key > 0)
        {
            if ((key >= 32) && (key <= 125) && (*letterCountPort < MAX_INPUT_CHARS))
            {
                port[*letterCountPort] = (char)key;
                port[*letterCountPort+1] = '\0';
                (*letterCountPort)++;
            }
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE))
        {
            (*letterCountPort)--;
            if (*letterCountPort < 0) *letterCountPort = 0;
            port[*letterCountPort] = '\0';
        }
    }
    else
    {
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    }

    if (*mouseOnName || *mouseOnServer || *mouseOnPort) (*framesCounter)++;
    else *framesCounter = 0;
}

void
render_menu(Menu menu)
{
    char *name = menu.name;
    char *server = menu.server;
    char *port = menu.port;

    bool mouseOnName = menu.mouseOnName;
    bool mouseOnServer = menu.mouseOnServer;
    bool mouseOnPort = menu.mouseOnPort;

    int framesCounter = menu.framesCounter;
    int letterCountName = menu.letterCountName;
    int letterCountServer = menu.letterCountServer;
    int letterCountPort = menu.letterCountPort;

    const char *title_text = "Multiplayer Tetris";
    const char *player_name_text = "Player Name";
    const char *server_text = "Server";
    const char *port_text = "Port";
    const char *find_match_text = "Find match";

    const int offset_h = (WINDOW_H - 360) / 2;
    int name_l_y   = offset_h + 50;
    int server_l_y = name_l_y + 20 + 45;
    int port_l_y   = server_l_y + 20 + 45;

    Rectangle textBoxName   = menu.textBoxName;
    Rectangle textBoxServer = menu.textBoxServer;
    Rectangle textBoxPort   = menu.textBoxPort;
    Rectangle textBoxButton = menu.textBoxButton;

    BeginDrawing();
    ClearBackground(RAYWHITE);

    // title
    DrawText(title_text, WINDOW_W/2 - MeasureText(title_text, TITLE_FONT_SIZE)/2, offset_h, TITLE_FONT_SIZE, GRAY);

    // player name
    DrawText(player_name_text, (int)textBoxName.x, name_l_y, FIELD_FONT_SIZE, GRAY);
    DrawRectangleRec(textBoxName, LIGHTGRAY);
    if (mouseOnName)
    {
        DrawRectangleLines((int)textBoxName.x, (int)textBoxName.y, (int)textBoxName.width, (int)textBoxName.height, RED);
        if (letterCountName < MAX_INPUT_CHARS)
        {
            if (((framesCounter/20)%2) == 0) 
            {
                DrawText("_", (int)textBoxName.x + 8 + MeasureText(name, INPUT_FONT_SIZE), (int)textBoxName.y + 10, INPUT_FONT_SIZE, MAROON);
            }
        }
    }
    else DrawRectangleLines((int)textBoxName.x, (int)textBoxName.y, (int)textBoxName.width, (int)textBoxName.height, DARKGRAY);
    DrawText(name, (int)textBoxName.x + 8, (int)textBoxName.y + 10, INPUT_FONT_SIZE, MAROON);

    // server
    DrawText(server_text, (int)textBoxServer.x, server_l_y, FIELD_FONT_SIZE, GRAY);
    DrawRectangleRec(textBoxServer, LIGHTGRAY);
    if (mouseOnServer)
    {
        DrawRectangleLines((int)textBoxServer.x, (int)textBoxServer.y, (int)textBoxServer.width, (int)textBoxServer.height, RED);
        if (letterCountServer < MAX_INPUT_CHARS)
        {
            if (((framesCounter/20)%2) == 0) 
            {
                DrawText("_", (int)textBoxServer.x + 8 + MeasureText(server, INPUT_FONT_SIZE), (int)textBoxServer.y + 10, INPUT_FONT_SIZE, MAROON);
            }
        }
    }
    else DrawRectangleLines((int)textBoxServer.x, (int)textBoxServer.y, (int)textBoxServer.width, (int)textBoxServer.height, DARKGRAY);
    DrawText(server, (int)textBoxServer.x + 8, (int)textBoxServer.y + 10, INPUT_FONT_SIZE, MAROON);

    // port
    DrawText(port_text, (int)textBoxPort.x, port_l_y, FIELD_FONT_SIZE, GRAY);
    DrawRectangleRec(textBoxPort, LIGHTGRAY);
    if (mouseOnPort)
    {
        DrawRectangleLines((int)textBoxPort.x, (int)textBoxPort.y, (int)textBoxPort.width, (int)textBoxPort.height, RED);
        if (letterCountPort < MAX_INPUT_CHARS)
        {
            if (((framesCounter/20)%2) == 0)
            {
                DrawText("_", (int)textBoxPort.x + 8 + MeasureText(port, INPUT_FONT_SIZE), (int)textBoxPort.y + 10, INPUT_FONT_SIZE, MAROON);
            }
        }
    }
    else DrawRectangleLines((int)textBoxPort.x, (int)textBoxPort.y, (int)textBoxPort.width, (int)textBoxPort.height, DARKGRAY);
    DrawText(port, (int)textBoxPort.x + 8, (int)textBoxPort.y + 10, INPUT_FONT_SIZE, MAROON);

    // find match
    DrawRectangleRec(textBoxButton, RED);
    DrawText(find_match_text, (int)textBoxButton.x + (textBoxButton.width - MeasureText(find_match_text, BUTTON_FONT_SIZE))/2, (int)textBoxButton.y + BUTTON_FONT_SIZE/4, BUTTON_FONT_SIZE, RAYWHITE);

    if (menu.state == MENU_STATE_CONNECTING)
    {
        DrawText("Connecting to server...", (int)textBoxButton.x, (int)textBoxButton.y + 50, 20, DARKBLUE);
    }
    else if (menu.state == MENU_STATE_ERROR)
    {
        DrawText(menu.error_message, (int)textBoxButton.x, (int)textBoxButton.y + 50, 20, RED);
    }

    EndDrawing();
}

void
update_game_over_menu(bool* main_menu, GameEvent* player_event, GameEvent* opponent_event)
{
    if (IsKeyPressed(KEY_SPACE))
    {
        *player_event = NONE;
        *opponent_event = NONE;
        *main_menu = true;
    }
}

void
render_game_over_menu(GameEvent player_event, GameEvent opponent_event)
{
    BeginDrawing();
    ClearBackground(RAYWHITE);

    if (player_event == GAME_OVER)
        DrawText("YOU LOSE", WINDOW_W/2 - 100, WINDOW_H/2 - 20, 40, RED);
    else
        DrawText("YOU WIN", WINDOW_W/2 - 100, WINDOW_H/2 - 20, 40, RED);

    DrawText("Press SPACE to leave", WINDOW_W/2 - 100, WINDOW_H/2 + 20, 20, BLACK);
    EndDrawing();
}

void
fill_menu_fields_with_args(int argc, char** argv, Menu* menu)
{
    if (argc != 3)
    {
        menu->server[0] = '\0';
        menu->port[0] = '\0';
        return;
    }

    snprintf(menu->server, sizeof(menu->server), "%s", argv[1]);
    snprintf(menu->port, sizeof(menu->port), "%s", argv[2]);
}
