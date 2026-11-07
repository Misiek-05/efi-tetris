#include "efi.h"

// global variables
UINTN colums; // x
UINTN rows; // y

// board
INT8 left_border;
INT8 height = 22;
INT8 width = 12;

typedef struct {
    INT8 x;
    INT8 y;
} Point;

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

    unsigned char sign = 'X';

    for (int k = 0; k < 4; k++) {
        board[cells[k].x][cells[k].y].sign = ' ';
        board[cells[k].x][cells[k].y].is_block = false;
        board[cells[k].x][cells[k].y].in_play = false;
    }

    for (int k = 0; k < 4; k++) {
        Grid *c = &board[cells[k].x + delta.x][cells[k].y + delta.y];
        c->sign = sign;
        c->is_block = true;
        c->in_play = true;
    }
}

void spawn_block() {
    Grid tmp1 = {{left_border + 7, 2}, false, true, true, 'X'};
    board[7][2] = tmp1;
    Grid tmp2 = {{left_border + 6, 1}, false, true, true, 'X'};
    board[6][1] = tmp2;
    Grid tmp3 = {{left_border + 7, 0}, false, true, true, 'X'};
    board[7][0] = tmp3;
    Grid tmp4 = {{left_border + 7, 1}, false, true, true, 'X'};
    board[7][1] = tmp4;
}

void can_go_down() {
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

    if (!can_move_block(cells, (Point){0, 1})) {
        for (int i = 0; i< 4; i++) {
            Grid *c = &board[cells[i].x][cells[i].y];
            c->in_play = false;
        }
        spawn_block();
    }
}

BOOLEAN delete_row() {
    int found = 0;
    for (int i = 1; i<width - 1; i++) {
        if (board[i][height - 2].sign == 'X') {
            found++;
        }
    }

    if (found == 10) {
        for (int i = 1; i < width - 1; i++) {
            for (int j = height - 3; j >= 0; j--) {
                unsigned char sign = board[i][j].sign;
                BOOLEAN is_block = board[i][j].is_block;
                BOOLEAN in_play = board[i][j].in_play;

                board[i][j].sign = ' ';
                board[i][j].is_block = false;
                board[i][j].in_play = false; 
            
                Grid *c = &board[i][j + 1];
                c->sign = sign;
                c->is_block = is_block;
                c->in_play = in_play;
            }
        }
        return true;
    }
    return false;
}

EFI_STATUS efi_main(EFI_HANDLE ImageHandle,  EFI_SYSTEM_TABLE *SystemTable) {
    (void)ImageHandle;
    // Reset Console Output
    SystemTable->ConOut->Reset(SystemTable->ConOut, false);
    
    // Clear console output
    SystemTable->ConOut->ClearScreen(SystemTable->ConOut);

    SystemTable->ConOut->QueryMode(SystemTable->ConOut, 0, &colums, &rows);
    set_board_border();
    set_board();

    spawn_block();    
    draw_board(SystemTable);

    while (1) {
        EFI_INPUT_KEY key;
        EFI_STATUS key_status = SystemTable->ConIn->ReadKeyStroke(SystemTable->ConIn, &key);
    
        if (key_status == EFI_SUCCESS) {
            if(key.ScanCode == SCAN_ESC) { return EFI_SUCCESS; }
            else if (key.ScanCode == SCAN_LEFT) { move_block((Point){-1, 0}); }
            else if (key.ScanCode == SCAN_RIGHT) { move_block((Point){1, 0}); }
            else if (key.ScanCode == SCAN_DOWN) { move_block((Point){0, 1}); }
            else {
                CHAR16 str[2] = {key.UnicodeChar, 0};

                SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, 0, 0);                
                SystemTable->ConOut->OutputString(SystemTable->ConOut, str);
            } 
            draw_board(SystemTable);
        }

        can_go_down();        
        while (delete_row());
    }


}