#include "efi.h"

// global variables
UINTN colums; // x
UINTN rows; // y

// board
INT8 left_border;
INT8 height = 22;
INT8 width = 12;

UINT8 ticks_diff = 50; 

// points
UINT32 points = 0;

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
    BOOLEAN is_border;
    BOOLEAN is_block;
    BOOLEAN in_play;
    unsigned char sign;
} __attribute__ ((packed)) Grid;


Grid board[12][22];

void draw_board(EFI_SYSTEM_TABLE *SystemTable)
{
    CHAR16 str[2] = { 0, 0 };
    for (int i = 1; i < width - 1; i++) {
        for (int j = 0; j < height - 1; j++) {
            str[0] = board[i][j].sign;
            SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, board[i][j].point.x, board[i][j].point.y);
            SystemTable->ConOut->OutputString(SystemTable->ConOut, str);
        }
    }
}

void start_draw_board(EFI_SYSTEM_TABLE *SystemTable)
{
    CHAR16 str[2] = { 0, 0 };
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            str[0] = board[i][j].sign;
            SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, board[i][j].point.x, board[i][j].point.y);
            SystemTable->ConOut->OutputString(SystemTable->ConOut, str);
        }
    }
}

void set_board_border() {
    left_border = colums / 2 - 5;
}

void set_board() {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            board[i][j].sign = ' ';
            board[i][j].point.x = left_border + i;
            board[i][j].point.y = j;
            board[i][j].is_border = false;
            board[i][j].is_block = false;
            board[i][j].in_play = false;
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

BOOLEAN can_move_block(Point cells[4], Point delta) {
    for (int i = 0; i < 4; i++) {
        Grid cell = board[cells[i].x + delta.x][cells[i].y + delta.y];
        if (cell.is_border || (cell.is_block && !cell.in_play)) {
            return false;   // ściana albo już leżący klocek
        }
    }
    return true;
}

void move_block(Point delta) {
    Point cells[4];
    int found = 0;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (board[i][j].in_play && found < 4) {
                cells[found].x = i;
                cells[found].y = j;
                found++;
            }
        }
    }

    if (found != 4 || !can_move_block(cells, delta)) return;

    for (int k = 0; k < 4; k++) {
        board[cells[k].x][cells[k].y].sign = ' ';
        board[cells[k].x][cells[k].y].is_block = false;
        board[cells[k].x][cells[k].y].in_play = false;
    }

    for (int k = 0; k < 4; k++) {
        Grid *c = &board[cells[k].x + delta.x][cells[k].y + delta.y];
        c->sign = block_sign;
        c->is_block = true;
        c->in_play = true;
    }
}

//  X
//  X
//  X
//  X
void spawn_block_hero() {
    Grid tmp1 = {{left_border + 6, 0}, false, true, true, block_sign};
    board[6][0] = tmp1;
    Grid tmp2 = {{left_border + 6, 1}, false, true, true, block_sign};
    board[6][1] = tmp2;
    Grid tmp3 = {{left_border + 6, 2}, false, true, true, block_sign};
    board[6][2] = tmp3;
    Grid tmp4 = {{left_border + 6, 3}, false, true, true, block_sign};
    board[6][3] = tmp4;
}

// X
// X
// XX
void spawn_block_orange_ricky() {
    Grid tmp1 = {{left_border + 6, 0}, false, true, true, block_sign};
    board[6][0] = tmp1;
    Grid tmp2 = {{left_border + 6, 1}, false, true, true, block_sign};
    board[6][1] = tmp2;
    Grid tmp3 = {{left_border + 6, 2}, false, true, true, block_sign};
    board[6][2] = tmp3;
    Grid tmp4 = {{left_border + 7, 2}, false, true, true, block_sign};
    board[7][2] = tmp4;
}

//  X
//  X
// XX
void spawn_block_blue_ricky() {
    Grid tmp1 = {{left_border + 7, 0}, false, true, true, block_sign};
    board[7][0] = tmp1;
    Grid tmp2 = {{left_border + 7, 1}, false, true, true, block_sign};
    board[7][1] = tmp2;
    Grid tmp3 = {{left_border + 7, 2}, false, true, true, block_sign};
    board[7][2] = tmp3;
    Grid tmp4 = {{left_border + 6, 2}, false, true, true, block_sign};
    board[6][2] = tmp4;
}

//  XX
// XX
void spawn_block_rhode_island() {
    Grid tmp1 = {{left_border + 6, 0}, false, true, true, block_sign};
    board[6][0] = tmp1;
    Grid tmp2 = {{left_border + 7, 0}, false, true, true, block_sign};
    board[7][0] = tmp2;
    Grid tmp3 = {{left_border + 5, 1}, false, true, true, block_sign};
    board[5][1] = tmp3;
    Grid tmp4 = {{left_border + 6, 1}, false, true, true, block_sign};
    board[6][1] = tmp4;
}

// XX
//  XX
void spawn_block_cleveland() {
    Grid tmp1 = {{left_border + 5, 0}, false, true, true, block_sign};
    board[5][0] = tmp1;
    Grid tmp2 = {{left_border + 6, 0}, false, true, true, block_sign};
    board[6][0] = tmp2;
    Grid tmp3 = {{left_border + 6, 1}, false, true, true, block_sign};
    board[6][1] = tmp3;
    Grid tmp4 = {{left_border + 7, 1}, false, true, true, block_sign};
    board[7][1] = tmp4;
}


//  X
// XXX
void spawn_block_teewee() {
    Grid tmp2 = {{left_border + 6, 1}, false, true, true, block_sign};
    board[6][1] = tmp2;
    Grid tmp3 = {{left_border + 7, 0}, false, true, true, block_sign};
    board[7][0] = tmp3;
    Grid tmp4 = {{left_border + 7, 1}, false, true, true, block_sign};
    board[7][1] = tmp4;
    Grid tmp1 = {{left_border + 7, 2}, false, true, true, block_sign};
    board[7][2] = tmp1;
}

// XX
// XX 
void spawn_block_smashboy() {
    Grid tmp1 = {{left_border + 6, 0}, false, true, true, block_sign};
    board[6][0] = tmp1;
    Grid tmp2 = {{left_border + 6, 1}, false, true, true, block_sign};
    board[6][1] = tmp2;
    Grid tmp3 = {{left_border + 7, 0}, false, true, true, block_sign};
    board[7][0] = tmp3;
    Grid tmp4 = {{left_border + 7, 1}, false, true, true, block_sign};
    board[7][1] = tmp4;
}

UINT32 seed = 123456789;

UINT32 rand() {
    seed = seed * 1103515245 + 12345;
    return (seed / 65536) % 32768;
}

void spawn_block(EFI_SYSTEM_TABLE *SystemTable) {
    EFI_TIME efi_time;
    EFI_STATUS efi_time_st = SystemTable->RuntimeServices->GetTime(&efi_time, 0);
    UINT8 block = 0;

    if(efi_time_st == EFI_SUCCESS) {
        block = (rand() + efi_time.Second) % 7;
    }   
    
    switch (block) {
    case 0:
        spawn_block_smashboy(); 
        break;
    case 1:
        spawn_block_teewee(); 
        break;
    case 2:
        spawn_block_hero(); 
        break;
    case 3:
        spawn_block_orange_ricky(); 
        break;
    case 4:
        spawn_block_blue_ricky(); 
        break;
    case 5:
        spawn_block_rhode_island(); 
        break;
    case 6:
        spawn_block_cleveland(); 
        break;
    }
}

void can_go_down(EFI_SYSTEM_TABLE *SystemTable) {
    Point cells[4];
    int found = 0;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (board[i][j].in_play && found < 4) {
                cells[found].x = i;
                cells[found].y = j;
                found++;
            }
        }
    }

    if (!can_move_block(cells, MOVE_DOWN)) {
        for (int i = 0; i< 4; i++) {
            Grid *c = &board[cells[i].x][cells[i].y];
            c->in_play = false;
        }
        spawn_block(SystemTable);
    }
}

BOOLEAN delete_row() {
    BOOLEAN removed = false;

    for (int z = height - 2; z >= 0; z--) {
        int found = 0;
        for (int i = 1; i < width - 1; i++) {
            if (board[i][z].is_block && !board[i][z].in_play) found++;
        }
        if (found != width - 2) continue;   // width - 2 == 10

        for (int r = z; r > 0; r--) {
            for (int i = 1; i < width - 1; i++) {
                board[i][r].sign     = board[i][r - 1].sign;
                board[i][r].is_block = board[i][r - 1].is_block;
                board[i][r].in_play  = board[i][r - 1].in_play;
            }
        }

        for (int i = 1; i < width - 1; i++) {
            board[i][0].sign = ' ';
            board[i][0].is_block = false;
            board[i][0].in_play = false;
        }

        removed = true;
        z++;   
    }
    return removed;
}

void rotate() {
    Point cells[4];
    Point rotated[4];
    int found = 0;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (board[i][j].in_play && found < 4) {
                cells[found].x = i;
                cells[found].y = j;
                found++;
            }
        }
    }

    if (found != 4) return;

    int min_x = cells[0].x, max_x = cells[0].x;
    int min_y = cells[0].y, max_y = cells[0].y;
    for (int i = 1; i < 4; i++) {
        if (cells[i].x < min_x) min_x = cells[i].x;
        if (cells[i].x > max_x) max_x = cells[i].x;
        if (cells[i].y < min_y) min_y = cells[i].y;
        if (cells[i].y > max_y) max_y = cells[i].y;
    }

    for (int i = 0; i < 4; i++) {
        rotated[i].x = min_x + (max_y - min_y) - (cells[i].y - min_y);
        rotated[i].y = min_y + (cells[i].x - min_x);

        if (rotated[i].x < 0 || rotated[i].x >= width ||
            rotated[i].y < 0 || rotated[i].y >= height) return;
        Grid target = board[rotated[i].x][rotated[i].y];
        if (target.is_border || (target.is_block && !target.in_play)) return;
    }

    for (int i = 0; i < 4; i++) {
        board[cells[i].x][cells[i].y].sign = ' ';
        board[cells[i].x][cells[i].y].is_block = false;
        board[cells[i].x][cells[i].y].in_play = false;
    }
    for (int i = 0; i < 4; i++) {
        Grid *cell = &board[rotated[i].x][rotated[i].y];
        cell->sign = block_sign;
        cell->is_block = true;
        cell->in_play = true;
    }

}

void hard_drop() {
    while (1) {
        Point cells[4];
        int found = 0;

        for (int i = 0; i < width && found < 4; i++) {
            for (int j = 0; j < height && found < 4; j++) {
                if (board[i][j].in_play) {
                    cells[found].x = i;
                    cells[found].y = j;
                    found++;
                }
            }
        }

        if (found != 4 || !can_move_block(cells, MOVE_DOWN)) break;
        move_block(MOVE_DOWN);
    }
}

EFI_STATUS efi_main(EFI_HANDLE ImageHandle,  EFI_SYSTEM_TABLE *SystemTable) {
    (void)ImageHandle;
    SystemTable->ConOut->Reset(SystemTable->ConOut, false);
    SystemTable->ConOut->ClearScreen(SystemTable->ConOut);

    SystemTable->ConOut->QueryMode(SystemTable->ConOut, 0, &colums, &rows);
    set_board_border();
    set_board();

    spawn_block(SystemTable);    
    start_draw_board(SystemTable);

    UINT8 tick = 0;
    BOOLEAN redraw = false;

    while (1) {
        EFI_INPUT_KEY key;
        EFI_STATUS key_status = SystemTable->ConIn->ReadKeyStroke(SystemTable->ConIn, &key);
    
        if (key_status == EFI_SUCCESS) {
            if(key.ScanCode == SCAN_ESC) { return EFI_SUCCESS; }
            else if (key.ScanCode == SCAN_LEFT || key.UnicodeChar == u'a') { move_block(MOVE_LEFT); }
            else if (key.ScanCode == SCAN_RIGHT || key.UnicodeChar == u'd') { move_block(MOVE_RIGHT); }
            else if (key.ScanCode == SCAN_DOWN || key.UnicodeChar == u's') { move_block(MOVE_DOWN); }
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
            redraw = false;
        }

        SystemTable->BootServices->Stall(10000);
    }

}
