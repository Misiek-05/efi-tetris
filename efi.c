#include "efi.h"
#include "letter.h"

// global variables
UINTN colums; // x
UINTN rows; // y

// board
INT8 left_border;
INT8 height = 22;
INT8 width = 12;

UINT8 ticks_diff = 80; 
BOOLEAN lost = false;
UINT8 current_block;
int active_grids = 4;

// points
UINT32 best_score = 0;
UINT32 points = 0;
UINT8 lvl = 1;

// config file data
UINT16 AMOUNT_OF_BLOCKS;
UINT16 ROW_DELETE_POINTS;
UINT16 HARD_DROP_POINTS;
UINT16 MOVE_DOWN_POINTS;
UINT8 CONFIG_LINES = 4;

BOOLEAN ai = false;

EFI_FILE_PROTOCOL *root;
EFI_FILE_PROTOCOL *config_file;

typedef struct {
    INT8 x;
    INT8 y;
} Point;

#define MOVE_DOWN (Point){0, 1}
#define MOVE_LEFT (Point){-1, 0}
#define MOVE_RIGHT (Point){1, 0}


typedef struct
{
    Point point;
    UINTN color;
    BOOLEAN is_border;
    BOOLEAN is_block;
    BOOLEAN in_play;
    unsigned char sign;
} __attribute__ ((packed)) Grid;


Grid board[12][22];
char loaded_block[3][3];

UINT16 string_to_uint16(char* buffer, int idx) {
    UINT16 number = 0;
    UINT16 t = 1;
    while(buffer[idx] != ' ') {
        number += (buffer[idx] - 48) * t;
        t *= 10;
        idx--;
    }

    return number;
}

UINT32 string_to_uint32(char* buffer, int idx) {
    UINT32 number = 0;
    UINT32 t = 1;
    while(buffer[idx] != ' ') {
        number += (buffer[idx] - 48) * t;
        t *= 10;
        idx--;
    }

    return number;
}

void uint32_to_string(char* buffer, UINT32 number) {
    for (int j = 0; j< 8; j++) {
        buffer[j] = ' ';
    }

    int i = 7;
    while(number > 0) {
        int digit = number % 10;
        buffer[i] = digit + 48;
        i--;
        number /= 10;
    }
}

EFI_FILE_PROTOCOL *get_root(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    EFI_GUID image_guid = EFI_LOADED_IMAGE_PROTOCOL_GUID;
    EFI_GUID sfsp_guid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;

    EFI_LOADED_IMAGE_PROTOCOL *image = 0;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *sfsp = 0;
    EFI_FILE_PROTOCOL *root = 0;
    EFI_STATUS status;

    status = SystemTable->BootServices->HandleProtocol(
        ImageHandle,
        &image_guid,
        (VOID **)&image
    );
    if (status != EFI_SUCCESS) return 0;

    status = SystemTable->BootServices->HandleProtocol(
        image->DeviceHandle,
        &sfsp_guid,
        (VOID **)&sfsp
    );
    if (status != EFI_SUCCESS) return 0;

    status = sfsp->OpenVolume(sfsp, &root);
    if (status != EFI_SUCCESS) return 0;

    return root;
}

EFI_FILE_PROTOCOL *fopen(EFI_FILE_PROTOCOL *root, CHAR16 *filename) {
    EFI_FILE_PROTOCOL *file = 0;
    EFI_STATUS status = root->Open(root, &file, filename, EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE, 0);

    if (status != EFI_SUCCESS) 
        return 0;
    return file;
}

void fclose(EFI_FILE_PROTOCOL *file) {
    file->Close(file);
}

void draw_board(EFI_SYSTEM_TABLE *SystemTable)
{
    CHAR16 str[2] = { 0, 0 };
    for (int i = 1; i < width - 1; i++) {
        for (int j = 0; j < height - 1; j++) {
            if (board[i][j].is_block == false && board[i][j].is_border == false) 
                str[0] = '.';
            else 
                str[0] = ' ';
            SystemTable->ConOut->SetAttribute(SystemTable->ConOut, board[i][j].color);
            SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, board[i][j].point.x, board[i][j].point.y);
            SystemTable->ConOut->OutputString(SystemTable->ConOut, str);
        }
    }
    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_WHITE);
}

void start_draw_board(EFI_SYSTEM_TABLE *SystemTable)
{
    CHAR16 str[2] = { 0, 0 };
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (board[i][j].sign == block_sign) 
                str[0] = ' ';
            else if (board[i][j].is_block == false && board[i][j].is_border == false)
                str[0] = '.';
            else
                str[0] = board[i][j].sign;
            SystemTable->ConOut->SetAttribute(SystemTable->ConOut, board[i][j].color);
            SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, board[i][j].point.x, board[i][j].point.y);
            SystemTable->ConOut->OutputString(SystemTable->ConOut, str);
        }
    }
    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_WHITE);
}

void set_board_border() {
    left_border = colums / 2 - 5;
}

void set_board() {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            Grid grid = {{left_border + i, j}, 0x0F, false, false, false, ' '};
            board[i][j] = grid;
        }
    }

    for (INT8 i = 0; i < height; i++) {
        board[0][i].sign = '|';
        board[0][i].is_border = true;
        board[width - 1][i].sign = '|';
        board[width - 1][i].is_border = true;
    }

    for (INT8 i = 0; i < width; i++) {
        board[i][height - 1].sign = '_';
        board[i][height - 1].is_border = true;
    }
}

BOOLEAN can_move_block(Point cells[9], Point delta) {
    for (int i = 0; i < active_grids; i++) {
        Grid cell = board[cells[i].x + delta.x][cells[i].y + delta.y];
        if (cell.is_border || (cell.is_block && !cell.in_play)) {
            return false;  
        }
    }
    return true;
}

void move_block(Point delta) {
    Point cells[9];
    int found = 0;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (board[i][j].in_play && found < active_grids) {
                cells[found].x = i;
                cells[found].y = j;
                found++;
            }
        }
    }

    if (found != active_grids || !can_move_block(cells, delta)) return;

    UINTN color = board[cells[0].x][cells[0].y].color;
    for (int k = 0; k < active_grids; k++) {
        board[cells[k].x][cells[k].y].sign = ' ';
        board[cells[k].x][cells[k].y].is_block = false;
        board[cells[k].x][cells[k].y].in_play = false;
        board[cells[k].x][cells[k].y].color = EFI_WHITE;
    }
     
    for (int k = 0; k < active_grids; k++) {
        Grid *c = &board[cells[k].x + delta.x][cells[k].y + delta.y];
        c->sign = block_sign;
        c->is_block = true;
        c->in_play = true;
        c->color = color;
    }
}

void can_put(Point cells[9]) {
    for(int i=0; i<active_grids; i++) {
        if(board[cells[i].x][cells[i].y].is_block)
            lost = true;
    }
}

void spawn_block(Point cells[9], UINTN color) {
    can_put(cells);
    for (int i = 0; i < active_grids; i++) {
        Grid cell = {{left_border + cells[i].x, cells[i].y}, color ,false, true, true, block_sign};
        board[cells[i].x][cells[i].y] = cell;
    }
}

UINT32 seed = 123456789;

UINT32 rand() {
    seed = seed * 1103515245 + 12345;
    return (seed / 65536) % 32768;
}

void spawn_random_block(EFI_SYSTEM_TABLE *SystemTable) {
    EFI_TIME efi_time;
    EFI_STATUS efi_time_st = SystemTable->RuntimeServices->GetTime(&efi_time, 0);
    UINT8 block = 0;

    if(efi_time_st == EFI_SUCCESS) {
        block = (rand() + efi_time.Second) % AMOUNT_OF_BLOCKS;
    }   
    
    Point cells[9];
    active_grids = 4;
    UINTN color;

    current_block = block;
    switch (block) {
    case SMASHBOY:
        cells[0] = (Point){6, 0}; cells[1] = (Point){6, 1};
        cells[2] = (Point){7, 0}; cells[3] = (Point){7, 1};
        color = SMASHBOY_COLOR;
        break;
    case TEEWEE:
        cells[0] = (Point){6, 1}; cells[1] = (Point){7, 0};
        cells[2] = (Point){7, 1}; cells[3] = (Point){7, 2};
        color = TEEWEE_COLOR;
        break;
    case HERO:
        cells[0] = (Point){6, 0}; cells[1] = (Point){6, 1};
        cells[2] = (Point){6, 2}; cells[3] = (Point){6, 3};
        color = HERO_COLOR;
        break;
    case ORANGE_RICKY:
        cells[0] = (Point){6, 0}; cells[1] = (Point){6, 1};
        cells[2] = (Point){6, 2}; cells[3] = (Point){7, 2};
        color = ORANGE_RICKY_COLOR;
        break;
    case BLUE_RICKY:
        cells[0] = (Point){7, 0}; cells[1] = (Point){7, 1};
        cells[2] = (Point){7, 2}; cells[3] = (Point){6, 2};
        color = BLUE_RICKY_COLOR;
        break;
    case RHODE_ISLAND:
        cells[0] = (Point){6, 0}; cells[1] = (Point){7, 0};
        cells[2] = (Point){5, 1}; cells[3] = (Point){6, 1};
        color = RHODE_ISLAND_COLOR;
        break;
    case CLEVELAND:
        cells[0] = (Point){5, 0}; cells[1] = (Point){6, 0};
        cells[2] = (Point){6, 1}; cells[3] = (Point){7, 1};
        color = CLEVELAND_COLOR;
        break;
    case OWN_BLOCK:
        active_grids = 0;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if(loaded_block[i][j] == block_sign) {
                    cells[active_grids] = (Point){i + 5, j};
                    active_grids++;
                }
            }
        }
        color = OWN_BLOCK_COLOR;
        break;
    }

    spawn_block(cells, color);
}

void can_go_down(EFI_SYSTEM_TABLE *SystemTable) {
    Point cells[9];
    int found = 0;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (board[i][j].in_play && found < active_grids) {
                cells[found].x = i;
                cells[found].y = j;
                found++;
            }
        }
    }

    if (found != active_grids || !can_move_block(cells, MOVE_DOWN)) {
        for (int i = 0; i < active_grids; i++) {
            Grid *c = &board[cells[i].x][cells[i].y];
            c->in_play = false;
        }
        spawn_random_block(SystemTable);
    }
}

void give_points(UINT16 amount) {
    points = points + amount * lvl;
}

BOOLEAN delete_row() {
    BOOLEAN removed = false;
    int combo = 1;

    for (int z = height - 2; z >= 0; z--) {
        int found = 0;
        for (int i = 1; i < width - 1; i++) {
            if (board[i][z].is_block && !board[i][z].in_play) found++;
        }
        if (found != width - 2) continue;   

        for (int r = z; r > 0; r--) {
            for (int i = 1; i < width - 1; i++) {
                board[i][r].sign     = board[i][r - 1].sign;
                board[i][r].is_block = board[i][r - 1].is_block;
                board[i][r].in_play  = board[i][r - 1].in_play;
                board[i][r].color    = board[i][r - 1].color;
            }
        }

        for (int i = 1; i < width - 1; i++) {
            board[i][0].sign = ' ';
            board[i][0].is_block = false;
            board[i][0].in_play = false;
            board[i][0].color = EFI_WHITE;
        }

        removed = true;
        z++; 
        give_points(ROW_DELETE_POINTS * combo);
        combo *= 2;  
    }
    return removed;
}

void rotate() {
    Point cells[9];
    Point rotated[9];
    int found = 0;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (board[i][j].in_play && found < active_grids) {
                cells[found].x = i;
                cells[found].y = j;
                found++;
            }
        }
    }

    if (found != active_grids) return;

    UINTN color = board[cells[0].x][cells[0].y].color;
    int min_x = cells[0].x, max_x = cells[0].x;
    int min_y = cells[0].y, max_y = cells[0].y;
    for (int i = 1; i < active_grids; i++) {
        if (cells[i].x < min_x) min_x = cells[i].x;
        if (cells[i].x > max_x) max_x = cells[i].x;
        if (cells[i].y < min_y) min_y = cells[i].y;
        if (cells[i].y > max_y) max_y = cells[i].y;
    }

    for (int i = 0; i < active_grids; i++) {
        rotated[i].x = min_x + (max_y - min_y) - (cells[i].y - min_y);
        rotated[i].y = min_y + (cells[i].x - min_x);

        if (rotated[i].x < 0 || rotated[i].x >= width ||
            rotated[i].y < 0 || rotated[i].y >= height) return;
        Grid target = board[rotated[i].x][rotated[i].y];
        if (target.is_border || (target.is_block && !target.in_play)) return;
    }

    for (int i = 0; i < active_grids; i++) {
        board[cells[i].x][cells[i].y].sign = ' ';
        board[cells[i].x][cells[i].y].is_block = false;
        board[cells[i].x][cells[i].y].in_play = false;
        board[cells[i].x][cells[i].y].color = 0x0F;
    }
    for (int i = 0; i < active_grids; i++) {
        Grid *cell = &board[rotated[i].x][rotated[i].y];
        cell->sign = block_sign;
        cell->is_block = true;
        cell->in_play = true;
        cell->color = color;
    }

}

void hard_drop() {
    while (1) {
        Point cells[9];
        int found = 0;

        for (int i = 0; i < width && found < active_grids; i++) {
            for (int j = 0; j < height && found < active_grids; j++) {
                if (board[i][j].in_play) {
                    cells[found].x = i;
                    cells[found].y = j;
                    found++;
                }
            }
        }

        if (!can_move_block(cells, MOVE_DOWN)) break;
        move_block(MOVE_DOWN);
        give_points(HARD_DROP_POINTS); 
    }
}

void print_lvl(EFI_SYSTEM_TABLE *SystemTable, UINT8 x, UINT8 y) {
    CHAR16 str[9] = { 'l', 'e', 'v', 'e', 'l', ':', ' ', ' ', 0};
    str[7] = lvl + 48;
    
    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, 0x0F);
    SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, x, y);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, str);
}

void change_level() {
    if ((float)lvl * 5000.0 < (float)points && lvl < 9) {
        lvl += 1;
        ticks_diff -= 7;
    }
}

void print_points(EFI_SYSTEM_TABLE *SystemTable, UINT8 x, UINT8 y) {
    CHAR16 str_to_print[21] = {'P','o','i','n','t','s',':',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ', 0};
    CHAR16 points_in_str[12] = {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '};

    int tmp_points = points;
    int idx = 11;

    if(tmp_points == 0) {
        points_in_str[11] = '0';
    }

    while (tmp_points > 0) {
        int sign = tmp_points % 10;
        points_in_str[idx] = sign + 48;
        
        idx --;
        tmp_points /= 10;
    }

    for (int i = 8; idx<12; i++, idx++) {
        str_to_print[i] = points_in_str[idx];
    }

    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, 0x0F);
    SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, x, y);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, str_to_print);
}


INT8 game_loop(EFI_SYSTEM_TABLE *SystemTable) {
    UINT8 tick = 0;
    BOOLEAN redraw = false;

    while (!lost) {
        EFI_INPUT_KEY key;
        EFI_STATUS key_status = SystemTable->ConIn->ReadKeyStroke(SystemTable->ConIn, &key);
        

        if (key_status == EFI_SUCCESS) {
            if(key.ScanCode == SCAN_ESC) { return GAME_EXIT; }
            else if (key.ScanCode == SCAN_LEFT || key.UnicodeChar == u'a') { move_block(MOVE_LEFT); }
            else if (key.ScanCode == SCAN_RIGHT || key.UnicodeChar == u'd') { move_block(MOVE_RIGHT); }
            else if (key.ScanCode == SCAN_DOWN || key.UnicodeChar == u's') { move_block(MOVE_DOWN); give_points(MOVE_DOWN_POINTS); }
            else if (key.UnicodeChar == u'r') rotate();
            else if (key.UnicodeChar == u' ') hard_drop();
            redraw = true;
        }

        if (++tick > ticks_diff) {
            tick = 0;
            move_block((Point){0, 1});
            redraw = true;
        }
        
        if (redraw) {
            draw_board(SystemTable);
            can_go_down(SystemTable);        
            while (delete_row());
            print_points(SystemTable, left_border + 20, 2);
            change_level();
            print_lvl(SystemTable, left_border + 20, 3);
            redraw = false;
        }

        SystemTable->BootServices->Stall(10000);
    }



    return GAME_ENDED;
}

BOOLEAN eligible_settings() {
    return ((AMOUNT_OF_BLOCKS >= 7) && (ROW_DELETE_POINTS <= 100) && (HARD_DROP_POINTS <= 10) && (MOVE_DOWN_POINTS <= 1));
}

void best_score_calculation(EFI_SYSTEM_TABLE *SystemTable, UINT8 col, UINT8 row) {
    EFI_FILE_PROTOCOL *best_score_file = fopen(root, u"best_score.txt");
    char buffer[8];
    UINTN size = 8;

    best_score_file->Read(best_score_file, &size, buffer);
    best_score = string_to_uint32(buffer, 7);

    if (eligible_settings()) {
        if (best_score < points) {
            SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, col, row);
            SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_YELLOW);
            SystemTable->ConOut->OutputString(SystemTable->ConOut, u"NEW BEST SCORE!!!");
            SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_WHITE);

            char buffer[8];
            uint32_to_string(buffer, points);
            best_score_file->SetPosition(best_score_file, 0);
            best_score_file->Write(best_score_file, &size, buffer);
            best_score_file->Flush(best_score_file);
        }
    }

    best_score_file->Close(best_score_file);
}

void game_over_screen(EFI_SYSTEM_TABLE *SystemTable) {
    SystemTable->ConOut->ClearScreen(SystemTable->ConOut);
    UINT8 col = colums / 2 - 8;
    UINT8 row = rows / 2 - 4;
    SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, col, row - 3);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, u"GAME OVER");
    
    print_points(SystemTable, col, row);
    print_lvl(SystemTable, col, row + 1);

    SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, col,  row + 3);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, u"New game? - click 'n'");

    SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, col, row + 4);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, u"Go to Menu? - click 'esc'");

    best_score_calculation(SystemTable, col, row - 1);
}


void new_game(EFI_SYSTEM_TABLE *SystemTable) {
    SystemTable->ConOut->ClearScreen(SystemTable->ConOut);

    set_board_border();
    set_board();

    spawn_random_block(SystemTable);    
    start_draw_board(SystemTable);

    lost = false;
    points = 0;
    ticks_diff = 50;
}

void game_screen(EFI_SYSTEM_TABLE * SystemTable) {
    new_game(SystemTable);

    BOOLEAN leave = false;

    while (!leave) {
        UINT8 result_of_game = game_loop(SystemTable);
        game_over_screen(SystemTable);

        switch (result_of_game)
        {
        case GAME_ENDED:
            {
                BOOLEAN succes_input = false;
                while (!succes_input) {
                    EFI_INPUT_KEY key;
                    EFI_STATUS key_status = SystemTable->ConIn->ReadKeyStroke(SystemTable->ConIn, &key);

                    if (key_status == EFI_SUCCESS) {
                        if (key.ScanCode == SCAN_ESC) { leave = true; succes_input = true; }
                        else if (key.UnicodeChar == u'n') { new_game(SystemTable); succes_input = true; }
                    }
                }
            }
            break;
        case GAME_EXIT:
            leave = true;
            break;
        }
    }
}

void draw_letter(EFI_SYSTEM_TABLE *SystemTable, UINTN x, UINTN y, const CHAR16 letter[5][5], UINTN color) {
    CHAR16 str[2] = { ' ', 0 };
    for (int i = 0; i < 5; i++) {
       for (int j = 0; j < 5; j++) {
            if (letter[i][j] == 'X') {
                SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, x + j, y + i);
                SystemTable->ConOut->SetAttribute(SystemTable->ConOut, color);
                SystemTable->ConOut->OutputString(SystemTable->ConOut, str);
            }
        } 
    }

    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_WHITE);
}


void print_menu_option(EFI_SYSTEM_TABLE *SystemTable, int current_option) {
    UINTN current_col = colums / 2 - 8;
    UINTN current_row = rows / 2 - 3;

    if (current_option == 0)
        SystemTable->ConOut->SetAttribute(SystemTable->ConOut, 0x1F);
    SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, current_col, current_row);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, u"Singleplayer game");    
    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_WHITE);

    if (current_option == 1)
        SystemTable->ConOut->SetAttribute(SystemTable->ConOut, 0x1F);
    SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, current_col, current_row + 2);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, u"AI mode");    
    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_WHITE);

    if (current_option == 2)
        SystemTable->ConOut->SetAttribute(SystemTable->ConOut, 0x1F);
    SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, current_col, current_row + 4);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, u"Config");  
    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_WHITE);
}

void print_menu_screen(EFI_SYSTEM_TABLE *SystemTable, int option) {
    SystemTable->ConOut->ClearScreen(SystemTable->ConOut);

    UINTN current_col = colums / 2 - 18;
    UINTN current_row = rows / 2 - 10;

    draw_letter(SystemTable, current_col, current_row, letter_T, EFI_BACKGROUND_RED);
    draw_letter(SystemTable, current_col + 6, current_row, letter_E, EFI_BACKGROUND_BROWN);
    draw_letter(SystemTable, current_col + 12, current_row, letter_T, EFI_BACKGROUND_CYAN);
    draw_letter(SystemTable, current_col + 18, current_row, letter_R, EFI_BACKGROUND_GREEN);
    draw_letter(SystemTable, current_col + 24, current_row, letter_I, EFI_BACKGROUND_BLUE);
    draw_letter(SystemTable, current_col + 30, current_row, letter_S, EFI_BACKGROUND_MAGENTA);

    print_menu_option(SystemTable, option);

    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_WHITE);
}

void config_string(CHAR16 *buffer, CHAR16 *label, UINT16 number) {
    for (int i = 0; i < 24; i++) {
        buffer[i] = u' ';
    }
    buffer[24] = 0;

    for (int i = 0; label[i] != 0 && i < 18; i++) {
        buffer[i] = label[i];
    }

    int idx = 23;
    if (number == 0) {
        buffer[idx] = u'0';
    }
    while (number > 0 && idx >= 0) {
        buffer[idx] = (number % 10) + u'0';
        idx--;
        number /= 10;
    }
}

void print_config_option(EFI_SYSTEM_TABLE *SystemTable, int current_option) {
    UINTN current_col = colums / 2 - 13;
    UINTN current_row = rows / 2 - 3;
    CHAR16 buffer[25];

    if (current_option == 0)
        SystemTable->ConOut->SetAttribute(SystemTable->ConOut, 0x1F);
    SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, current_col, current_row);
    config_string(buffer, u"AMOUNT_OF_BLOCKS", AMOUNT_OF_BLOCKS);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, buffer);    
    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_WHITE);

    if (current_option == 1)
        SystemTable->ConOut->SetAttribute(SystemTable->ConOut, 0x1F);
    SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, current_col, current_row + 2);
    config_string(buffer, u"ROW_DELETE_POINTS", ROW_DELETE_POINTS);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, buffer);    
    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_WHITE);

    if (current_option == 2)
        SystemTable->ConOut->SetAttribute(SystemTable->ConOut, 0x1F);
    SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, current_col, current_row + 4);
    config_string(buffer, u"HARD_DROP_POINTS", HARD_DROP_POINTS);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, buffer);    
    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_WHITE);

    if (current_option == 3)
        SystemTable->ConOut->SetAttribute(SystemTable->ConOut, 0x1F);
    SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, current_col, current_row + 6);
    config_string(buffer, u"MOVE_DOWN_POINTS", MOVE_DOWN_POINTS);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, buffer);     
    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_WHITE);
}

void config_screen(EFI_SYSTEM_TABLE *SystemTable) {
    SystemTable->ConOut->ClearScreen(SystemTable->ConOut);

    UINTN current_col = colums / 2 - 18;
    UINTN current_row = rows / 2 - 10;

    draw_letter(SystemTable, current_col, current_row, letter_T, EFI_BACKGROUND_RED);
    draw_letter(SystemTable, current_col + 6, current_row, letter_E, EFI_BACKGROUND_BROWN);
    draw_letter(SystemTable, current_col + 12, current_row, letter_T, EFI_BACKGROUND_CYAN);
    draw_letter(SystemTable, current_col + 18, current_row, letter_R, EFI_BACKGROUND_GREEN);
    draw_letter(SystemTable, current_col + 24, current_row, letter_I, EFI_BACKGROUND_BLUE);
    draw_letter(SystemTable, current_col + 30, current_row, letter_S, EFI_BACKGROUND_MAGENTA);

    print_config_option(SystemTable, 0);
    SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_WHITE);

    int option = 0;
    BOOLEAN leave_config = false;
    BOOLEAN update_config_file = false;
    while(!leave_config) {
        EFI_INPUT_KEY key;
        EFI_STATUS key_status = SystemTable->ConIn->ReadKeyStroke(SystemTable->ConIn, &key);
        BOOLEAN redraw = false;

        if (key_status == EFI_SUCCESS) {
            if (key.ScanCode == SCAN_ESC) { leave_config = true; }
            else if (key.ScanCode == SCAN_DOWN) { 
                if (option < 3) {option++; redraw = true;}
            }
            else if (key.ScanCode == SCAN_UP) {
                if (option > 0) {option--; redraw = true;}
            }
            else if (key.ScanCode == SCAN_LEFT) { 
                switch (option)
                {
                case 0:
                    if (AMOUNT_OF_BLOCKS > 2)
                        AMOUNT_OF_BLOCKS--;
                    break;

                case 1:
                    if (ROW_DELETE_POINTS > 10)
                        ROW_DELETE_POINTS-=10;
                    break;

                case 2:
                    if (HARD_DROP_POINTS > 1)
                        HARD_DROP_POINTS--;
                    break;
                
                case 3:
                    if (MOVE_DOWN_POINTS > 1)
                        MOVE_DOWN_POINTS--;
                    break;

                default:
                    break;
                }
                redraw = true;
                update_config_file = true;
            }
            else if (key.ScanCode == SCAN_RIGHT) { 
                switch (option)
                {
                case 0:
                    if (AMOUNT_OF_BLOCKS < 8)
                        AMOUNT_OF_BLOCKS++;
                    break;

                case 1:
                    ROW_DELETE_POINTS+=10;
                    break;

                case 2:
                    HARD_DROP_POINTS++;
                    break;
                
                case 3:
                    MOVE_DOWN_POINTS++;
                    break;
                    
                default:
                    break;
                }
                redraw = true;
                update_config_file = true;
            }
            
            if (redraw == true) {
                print_config_option(SystemTable, option);
                redraw = false;
            }

            if (update_config_file == true) {
                char buffer[99];
                CHAR16 wide_buffer[25];
                UINT16 values[4] = { AMOUNT_OF_BLOCKS, ROW_DELETE_POINTS, HARD_DROP_POINTS, MOVE_DOWN_POINTS };
                CHAR16 *labels[4] = { u"AMOUNT_OF_BLOCKS", u"ROW_DELETE_POINTS", u"HARD_DROP_POINTS", u"MOVE_DOWN_POINTS" };
                UINTN size = sizeof(buffer);

                for (int line = 0; line < 4; line++) {
                    config_string(wide_buffer, labels[line], values[line]);
                    for (int column = 0; column < 24; column++)
                        buffer[line * 25 + column] = (char)wide_buffer[column];
                    if (line < 3)
                        buffer[line * 25 + 24] = '\n';
                }
                config_file->SetPosition(config_file, 0);
                config_file->Write(config_file, &size, buffer);
                config_file->Flush(config_file);
                update_config_file = false;
            }
        }
    }
}

void menu_screen(EFI_SYSTEM_TABLE *SystemTable) {
    print_menu_screen(SystemTable, 0);
    int option = 0;

    BOOLEAN efi_exit = false;
    while (!efi_exit) {
        EFI_INPUT_KEY key;
        EFI_STATUS key_status = SystemTable->ConIn->ReadKeyStroke(SystemTable->ConIn, &key);
        BOOLEAN redraw = false;

        if (key_status == EFI_SUCCESS) {
            if (key.ScanCode == SCAN_ESC) { efi_exit = true; }
            else if (key.ScanCode == SCAN_DOWN) { 
                if (option < 2) {option++; redraw = true;}
            }
            else if (key.ScanCode == SCAN_UP) {
                if (option > 0) {option--; redraw = true;}
            }
            else if (key.UnicodeChar == ENTER) { 
                switch (option)
                {
                case 0:
                    game_screen(SystemTable); print_menu_screen(SystemTable, option);
                    break;

                case 1:
                    break;

                case 2:
                    config_screen(SystemTable); print_menu_screen(SystemTable, option);
                    break;
                    
                default:
                    break;
                }

            }
            
            if (redraw == true) {
                print_menu_option(SystemTable, option);
                redraw = false;
            }
        }

    }

}

void load_config_file() {
    config_file = fopen(root, u"config.txt");

    char buffer[25];
    UINTN size = 25;
    
    config_file->Read(config_file, &size, buffer);
    UINT16 amount_of_blocks_check = string_to_uint16(buffer, 23);
    if (amount_of_blocks_check > 8) {
        amount_of_blocks_check = 8;
    }
    AMOUNT_OF_BLOCKS = amount_of_blocks_check;

    config_file->Read(config_file, &size, buffer);
    UINT16 row_delete_points_check = string_to_uint16(buffer, 23);
    ROW_DELETE_POINTS = row_delete_points_check;

    config_file->Read(config_file, &size, buffer);
    UINT16 hard_drop_points_check = string_to_uint16(buffer, 23);
    HARD_DROP_POINTS = hard_drop_points_check;

    config_file->Read(config_file, &size, buffer);
    UINT16 move_down_points_check = string_to_uint16(buffer, 23);
    MOVE_DOWN_POINTS = move_down_points_check;

    config_file->SetPosition(config_file, 0);
}

void load_bloack() {
    EFI_FILE_PROTOCOL *new_block = fopen(root, u"new_block.txt");

    char buffer[9];
    UINTN size = 9;
    new_block->Read(new_block, &size, buffer);

    int idx = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            loaded_block[j][i] = buffer[idx] == block_sign ? block_sign : ' ';
            idx++;
        }
    }
    new_block->Close(new_block);
}

EFI_STATUS efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    (void)ImageHandle;
    SystemTable->ConOut->Reset(SystemTable->ConOut, false);
    SystemTable->ConOut->ClearScreen(SystemTable->ConOut);

    SystemTable->ConOut->QueryMode(SystemTable->ConOut, 0, &colums, &rows);

    root = get_root(ImageHandle, SystemTable);
    load_config_file(ImageHandle, SystemTable);
    load_bloack(ImageHandle, SystemTable);

    menu_screen(SystemTable);

    fclose(root);
    fclose(config_file);

    return EFI_SUCCESS;
}
