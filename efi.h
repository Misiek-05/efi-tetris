#pragma once

#include <stdint.h>
#include <uchar.h>

#define EFIAPI __attribute__((ms_abi)) // x86_64 Microsofrtcalling convention

#define IN
#define OUT
#define OPTIONAL
#define CONST const

#define EFI_SUCCESS 0

// Game Sates
#define GAME_ENDED 0
#define GAME_EXIT 1

#define false 0
#define true 1

// EFI Scan Codes 
#define SCAN_UP 0x01
#define SCAN_DOWN 0x02
#define SCAN_RIGHT 0x03
#define SCAN_LEFT 0x04
#define SCAN_ESC 0x17
#define CHAR_CARRIAGE_RETURN 0x000D
#define ENTER 0x0D // '\r'

// UEFI Colors
#define EFI_BLACK 0x00
#define EFI_BLUE 0x01
#define EFI_GREEN 0x02
#define EFI_CYAN 0x03
#define EFI_RED 0x04
#define EFI_MAGENTA 0x05
#define EFI_BROWN 0x06
#define EFI_LIGHTGRAY 0x07
#define EFI_BRIGHT 0x08
#define EFI_DARKGRAY 0x08
#define EFI_LIGHTBLUE 0x09
#define EFI_LIGHTGREEN 0x0A
#define EFI_LIGHTCYAN 0x0B
#define EFI_LIGHTRED 0x0C
#define EFI_LIGHTMAGENTA 0x0D
#define EFI_YELLOW 0x0E
#define EFI_WHITE 0x0F

#define EFI_BACKGROUND_BLACK 0x00
#define EFI_BACKGROUND_BLUE 0x10
#define EFI_BACKGROUND_GREEN 0x20
#define EFI_BACKGROUND_CYAN 0x30
#define EFI_BACKGROUND_RED 0x40
#define EFI_BACKGROUND_MAGENTA 0x50
#define EFI_BACKGROUND_BROWN 0x60
#define EFI_BACKGROUND_LIGHTGRAY 0x70

#define SMASHBOY_COLOR 0x60
#define TEEWEE_COLOR 0x50
#define HERO_COLOR 0x30
#define ORANGE_RICKY_COLOR 0x70
#define BLUE_RICKY_COLOR 0x10
#define RHODE_ISLAND_COLOR 0x20
#define CLEVELAND_COLOR 0x40

#define SMASHBOY 0
#define TEEWEE 1
#define HERO 2
#define ORANGE_RICKY 3
#define BLUE_RICKY 4
#define RHODE_ISLAND 5
#define CLEVELAND 6
#define OWN_BLOCK_1 7
#define OWN_BLOCK_2 8
#define OWN_BLOCK_3 9
 
unsigned char block_sign = 'X';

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

typedef struct {
    UINT16 Year; // 1900 – 9999
    UINT8 Month; // 1 – 12
    UINT8 Day; // 1 – 31
    UINT8 Hour; // 0 – 23
    UINT8 Minute; // 0 – 59
    UINT8 Second; // 0 – 59
    UINT8 Pad1;
    UINT32 Nanosecond; // 0 – 999,999,999
    INT16 TimeZone; // -1440 to 1440 or 2047
    UINT8 Daylight;
    UINT8 Pad2;
} EFI_TIME;

typedef struct {
    UINT32  Resolution; // w Hz, np. 1 = rozdzielczość 1 s
    UINT32  Accuracy;   // w częściach na milion
    BOOLEAN SetsToZero;
} EFI_TIME_CAPABILITIES;

// EFI_SIMPLE_TEXT_INPUT_PROTOCOL: UEFI Specification, Version 2.8 section: 8.3 GetTime
typedef EFI_STATUS (EFIAPI *EFI_GET_TIME) (
    OUT EFI_TIME *Time,
    OUT EFI_TIME_CAPABILITIES *Capabilities OPTIONAL
);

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
typedef struct {
    EFI_TABLE_HEADER Hdr;
    EFI_GET_TIME GetTime;
    void *SetTime;
    void *GetWakeupTime;
    void *SetWakeupTime;
    void *SetVirtualAddressMap;
    void *ConvertPointer;
    void *GetVariable;
    void *GetNextVariableName;
    void *SetVariable;
    void *GetNextHighMonotonicCount;
    void *ResetSystem;
    void *UpdateCapsule;
    void *QueryCapsuleCapabilities;
    void *QueryVariableInfo;
} EFI_RUNTIME_SERVICES;

// EFI_BOOT_SERVICES: section 4.4.1
typedef EFI_STATUS (EFIAPI *EFI_STALL) (
    IN UINTN Microseconds
);

typedef EFI_STATUS (EFIAPI *EFI_HANDLE_PROTOCOL) (
    IN EFI_HANDLE Handle,
    IN EFI_GUID *Protocol,
    OUT VOID **Interface
);

// EFI_BOOT_SERVICES: section 4.4.1
typedef struct {
    EFI_TABLE_HEADER Hdr;
    //
    // Task Priority Services
    //
    void* RaiseTPL; // EFI 1.0+
    void* RestoreTPL; // EFI 1.0+
    //
    // Memory Services
    //
    void* AllocatePages; // EFI 1.0+
    void* FreePages; // EFI 1.0+
    void* GetMemoryMap; // EFI 1.0+
    void* AllocatePool; // EFI 1.0+
    void* FreePool; // EFI 1.0+
    //
    // Event & Timer Services
    //
    void* CreateEvent; // EFI 1.0+
    void* SetTimer; // EFI 1.0+
    void* WaitForEvent; // EFI 1.0+
    void* SignalEvent; // EFI 1.0+
    void* CloseEvent; // EFI 1.0+
    void* CheckEvent; // EFI 1.0+
    //
    // Protocol Handler Services
    //
    void* InstallProtocolInterface; // EFI 1.0+
    void* ReinstallProtocolInterface; // EFI 1.0+
    void* UninstallProtocolInterface; // EFI 1.0+
    EFI_HANDLE_PROTOCOL HandleProtocol; // EFI 1.0+
    VOID* Reserved; // EFI 1.0+
    void* RegisterProtocolNotify; // EFI 1.0+
    void* LocateHandle; // EFI 1.0+
    void* LocateDevicePath; // EFI 1.0+
    void* InstallConfigurationTable; // EFI 1.0+
    //
    // Image Services
    //
    void* LoadImage; // EFI 1.0+
    void* StartImage; // EFI 1.0+
    void* Exit; // EFI 1.0+
    void* UnloadImage; // EFI 1.0+
    void* ExitBootServices; // EFI 1.0+
    //
    // Miscellaneous Services
    //
    void* GetNextMonotonicCount; // EFI 1.0+
    EFI_STALL Stall; // EFI 1.0+
    void* SetWatchdogTimer; // EFI 1.0+
    //
    // DriverSupport Services
    //
    void* ConnectController; // EFI 1.1
    void* DisconnectController;// EFI 1.1+
    //
    // Open and Close Protocol Services
    //
    void* OpenProtocol; // EFI 1.1+
    void* CloseProtocol; // EFI 1.1+
    void* OpenProtocolInformation; // EFI 1.1+
    //
    // Library Services
    //
    void* ProtocolsPerHandle; // EFI 1.1+
    void* LocateHandleBuffer; // EFI 1.1+
    void* LocateProtocol; // EFI 1.1+
    void* InstallMultipleProtocolInterfaces; // EFI 1.1+
    void* UninstallMultipleProtocolInterfaces; // EFI 1.1+
    //
    // 32-bit CRC Services
    //
    void* CalculateCrc32; // EFI 1.1+
    //
    // Miscellaneous Services
    //
    void* CopyMem; // EFI 1.1+
    void* SetMem; // EFI 1.1+
} EFI_BOOT_SERVICES;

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

typedef EFI_STATUS (EFIAPI *EFI_TEXT_SET_ATTRIBUTE) (
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN UINTN Attribute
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
    EFI_TEXT_SET_ATTRIBUTE SetAttribute;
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

#define EFI_LOADED_IMAGE_PROTOCOL_GUID \
    { 0x5B1B31A1, 0x9562, 0x11d2, 0x8E, 0x3F, { 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B } }

#define EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID \
    { 0x964e5b22, 0x6459, 0x11d2, 0x8e, 0x39, { 0x00, 0xa0, 0xc9, 0x69, 0x72, 0x3b } }

#define EFI_FILE_MODE_READ   0x0000000000000001ULL
#define EFI_FILE_MODE_WRITE  0x0000000000000002ULL
#define EFI_FILE_MODE_CREATE 0x8000000000000000ULL

#define EFI_FILE_READ_ONLY   0x0000000000000001ULL
#define EFI_FILE_HIDDEN      0x0000000000000002ULL
#define EFI_FILE_SYSTEM      0x0000000000000004ULL
#define EFI_FILE_DIRECTORY   0x0000000000000010ULL
#define EFI_FILE_ARCHIVE     0x0000000000000020ULL

// EFI_LOADED_IMAGE_PROTOCOL
typedef struct {
    UINT32            Revision;
    EFI_HANDLE        ParentHandle;
    EFI_SYSTEM_TABLE  *SystemTable;
    EFI_HANDLE        DeviceHandle;
    VOID              *FilePath;
    VOID              *Reserved;
    UINT32            LoadOptionsSize;
    VOID              *LoadOptions;
    VOID              *ImageBase;
    UINT64            ImageSize;
    UINT32            ImageCodeType;
    UINT32            ImageDataType;
    VOID              *Unload;
} EFI_LOADED_IMAGE_PROTOCOL;

// EFI_FILE_PROTOCOL
typedef struct _EFI_FILE_PROTOCOL EFI_FILE_PROTOCOL;

typedef EFI_STATUS (EFIAPI *EFI_FILE_OPEN) (
    IN EFI_FILE_PROTOCOL  *This,
    OUT EFI_FILE_PROTOCOL **NewHandle,
    IN CHAR16             *FileName,
    IN UINT64             OpenMode,
    IN UINT64             Attributes
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_CLOSE) (
    IN EFI_FILE_PROTOCOL *This
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_DELETE) (
    IN EFI_FILE_PROTOCOL *This
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_READ) (
    IN EFI_FILE_PROTOCOL *This,
    IN OUT UINTN         *BufferSize,
    OUT VOID             *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_WRITE) (
    IN EFI_FILE_PROTOCOL *This,
    IN OUT UINTN         *BufferSize,
    IN VOID              *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_GET_POSITION) (
    IN EFI_FILE_PROTOCOL *This,
    OUT UINT64           *Position
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_SET_POSITION) (
    IN EFI_FILE_PROTOCOL *This,
    IN UINT64            Position
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_FLUSH) (
    IN EFI_FILE_PROTOCOL *This
);

typedef struct _EFI_FILE_PROTOCOL {
    UINT64                Revision;
    EFI_FILE_OPEN         Open;
    EFI_FILE_CLOSE        Close;
    EFI_FILE_DELETE       Delete;
    EFI_FILE_READ         Read;
    EFI_FILE_WRITE        Write;
    EFI_FILE_GET_POSITION GetPosition;
    EFI_FILE_SET_POSITION SetPosition;
    VOID                  *GetInfo;
    VOID                  *SetInfo;
    EFI_FILE_FLUSH        Flush;
} EFI_FILE_PROTOCOL;

// EFI_SIMPLE_FILE_SYSTEM_PROTOCOL
typedef struct _EFI_SIMPLE_FILE_SYSTEM_PROTOCOL EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;

typedef EFI_STATUS (EFIAPI *EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_OPEN_VOLUME) (
    IN EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *This,
    OUT EFI_FILE_PROTOCOL              **Root
);

typedef struct _EFI_SIMPLE_FILE_SYSTEM_PROTOCOL {
    UINT64                                      Revision;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_OPEN_VOLUME OpenVolume;
} EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;