#include "efi.h"

EFI_STATUS efi_main(EFI_HANDLE ImageHandle,  EFI_SYSTEM_TABLE *SystemTable) {
    
    // Reset Console Output
    SystemTable->ConOut->Reset(SystemTable->ConOut, false);
    
    // Clear console output
    SystemTable->ConOut->ClearScreen(SystemTable->ConOut);

    // Output String
    SystemTable->ConOut->OutputString(SystemTable->ConOut, u"Siema\r\n");
    SystemTable->ConOut->OutputString(SystemTable->ConOut, u"Jest niezle\r\n");
    
    while(1) ;

    return EFI_SUCCESS;
}