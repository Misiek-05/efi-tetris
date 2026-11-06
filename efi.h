#include <stdint.h>
#include <uchar.h>

#define EFIAPI __attribute__((ms_abi)) // x86_64 Microsofrtcalling convention

#define IN
#define OUT
#define OPTIONAL
#define CONST const

#define EFI_SUCCESS 0

#define false 0
#define true 1

// EFI Scan Codes 
#define SCAN_UP 0x01
#define SCAN_DOWN 0x02
#define SCAN_RIGHT 0x03
#define SCAN_LEFT 0x04
#define SCAN_ESC 0x17

// Data types: section 2.3
typedef uint8_t BOOLEAN;

typedef int64_t INTN;
typedef uint64_t UINTN;

typedef int8_t  INT8;
typedef int16_t INT16;
typedef int32_t INT32;
typedef int64_t INT64;
typedef uint8_t UINT8;
typedef uint16_t UINT16;
typedef uint32_t UINT32;
typedef uint64_t UINT64;

typedef char CHAR8;
typedef char16_t CHAR16;
typedef void VOID;

typedef struct  {
    UINT32  TimeLow;
    UINT16  TimeMid;
    UINT16  TimeHighAndVersion;
    UINT8   ClockSeqHighAndReserved;
    UINT8   ClockSeqLow;
    UINT8   Node[6];
} __attribute__ ((packed)) EFI_GUID; 

typedef UINTN   EFI_STATUS;
typedef VOID    *EFI_HANDLE;
typedef VOID    *EFI_EVENT;
typedef UINT64  EFI_LBA;
typedef UINTN   EFI_TPL; 

// EFI_TABLE_HEADER: section 4.2.1
typedef struct {
    UINT64 Signature;
    UINT32 Revision;
    UINT32 HeaderSize;
    UINT32 CRC32;
    UINT32 Reserved;
} EFI_TABLE_HEADER;

typedef struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL EFI_SIMPLE_TEXT_INPUT_PROTOCOL;

typedef struct {
    UINT16 ScanCode;
    CHAR16 UnicodeChar;
} EFI_INPUT_KEY;

// EFI_SIMPLE_TEXT_INPUT_PROTOCOL: UEFI Specification, Version 2.8 section: 12.3
typedef EFI_STATUS (EFIAPI *EFI_INPUT_RESET) (
    IN EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This,
    IN BOOLEAN ExtendedVerification
);

// EFI_SIMPLE_TEXT_INPUT_PROTOCOL: UEFI Specification, Version 2.8 section: 12.3
typedef EFI_STATUS (EFIAPI *EFI_INPUT_READ_KEY) (
    IN EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This,
    OUT EFI_INPUT_KEY *Key
);

// EFI_SIMPLE_TEXT_INPUT_PROTOCOL: UEFI Specification, Version 2.8 section: 12.3
typedef struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL {
    EFI_INPUT_RESET Reset;
    EFI_INPUT_READ_KEY ReadKeyStroke;
    EFI_EVENT WaitForKey;
} EFI_SIMPLE_TEXT_INPUT_PROTOCOL;

// EFI_RUNTIME_SERVICES: section 4.5.1
typedef void* EFI_RUNTIME_SERVICES;

// EFI_BOOT_SERVICES: section 4.4.1
typedef void*  EFI_BOOT_SERVICES;

// EFI_CONFIGURATION_TABLE: section 4.6.1
typedef void* EFI_CONFIGURATION_TABLE;

typedef struct  EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;


// EFI_TEXT_STRING: section 12.4.3
typedef EFI_STATUS (EFIAPI *EFI_TEXT_STRING) (
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *This,
    IN CHAR16                           *String
);

// EFI_TEXT_RESET: section 12.4.2
typedef EFI_STATUS (EFIAPI *EFI_TEXT_RESET) (
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *This,
    IN BOOLEAN                           ExtendedVerification
);

// EFI_TEXT_CLEAR_SCREEN: section 12.4.8
typedef EFI_STATUS (EFIAPI *EFI_TEXT_CLEAR_SCREEN) (
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *This
);

// EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL.QueryMode(): UEFI Specification, Version 2.8 section 12.4
typedef EFI_STATUS (EFIAPI *EFI_TEXT_QUERY_MODE) (
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN UINTN ModeNumber,
    OUT UINTN *Columns,
    OUT UINTN *Rows
);

// EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL.SetCursorPosition(): UEFI Specification, Version 2.8 section 12.4
typedef EFI_STATUS (EFIAPI *EFI_TEXT_SET_CURSOR_POSITION) (
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN UINTN Column,
    IN UINTN Row
);

// EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL: section 12.4.1
typedef struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
    EFI_TEXT_RESET Reset;
    EFI_TEXT_STRING OutputString;
    //EFI_TEXT_TEST_STRING TestString;
    void *TestString;
    EFI_TEXT_QUERY_MODE QueryMode;
    //EFI_TEXT_SET_MODE SetMode;
    void *setMode;
    //EFI_TEXT_SET_ATTRIBUTE SetAttribute;
    void *SetAttribute;
    EFI_TEXT_CLEAR_SCREEN ClearScreen;
    EFI_TEXT_SET_CURSOR_POSITION SetCursorPosition;
    //EFI_TEXT_ENABLE_CURSOR EnableCursor;
    void *EnableCursor;
    //SIMPLE_TEXT_OUTPUT_MODE *Mode    
    void *Mode;
} EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;


// EFI_SYSTEM_TABLE: section 4.3.1
typedef struct {
    EFI_TABLE_HEADER                Hdr;
    CHAR16                          *FirmwareVendor;
    UINT32                          FirmwareRevision;
    EFI_HANDLE                      ConsoleInHandle;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL  *ConIn;
    EFI_HANDLE                      ConsoleOutHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut;
    EFI_HANDLE                      StandardErrorHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *StdErr;
    EFI_RUNTIME_SERVICES            *RuntimeServices;
    EFI_BOOT_SERVICES               *BootServices;
    UINTN                           NumberOfTableEntries;
    EFI_CONFIGURATION_TABLE         *ConfigurationTable;
} EFI_SYSTEM_TABLE;

// EFI_IMAGE_ENTRY_POINT: section 4.1.1
typedef EFI_STATUS (EFIAPI *EFI_IMAGE_ENTRY_POINT) (
    IN EFI_HANDLE       ImageHangle,
    IN EFI_SYSTEM_TABLE *SystemTable
);

