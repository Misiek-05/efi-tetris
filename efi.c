#include "efi.h"

// global variables
INT8 colums; // x
INT8 rows; // y

// board
INT8 left_border;
INT8 height = 22;
INT8 width = 12;

typedef struct
{
    INT8 x;
    INT8 y;
    BOOLEAN is_border;
    unsigned char sign;
} Block;

Block board[12][22];

void draw_board(EFI_SYSTEM_TABLE *SystemTable)
{
    CHAR16 str[2] = { 0, 0 };
    for (INT8 i = 0; i < width; i++) {
        for (INT8 j = 0; j < height; j++) {
            str[0] = board[i][j].sign;
            SystemTable->ConOut->SetCursorPosition(SystemTable->ConOut, board[i][j].x, board[i][j].y);
            SystemTable->ConOut->OutputString(SystemTable->ConOut, str);
        }
    }
}

void set_board_border() {
    left_border = colums / 2 - 5;
}

void set_board() {
    for (INT8 i = 0; i < width; i++) {
        for (INT8 j = 0; j < height; j++) {
            board[i][j].sign = ' ';
            board[i][j].x = left_border + i;
            board[i][j].y = j;
            board[i][j].is_border = false;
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

EFI_STATUS efi_main(EFI_HANDLE ImageHandle,  EFI_SYSTEM_TABLE *SystemTable) {
    (void)ImageHandle;
    // Reset Console Output
    SystemTable->ConOut->Reset(SystemTable->ConOut, false);
    
    // Clear console output
    SystemTable->ConOut->ClearScreen(SystemTable->ConOut);

    SystemTable->ConOut->QueryMode(SystemTable->ConOut, 0, &colums, &rows);
    set_board_border();
    set_board();
    draw_board(SystemTable);
    
    while(1) ;

    return EFI_SUCCESS;
}