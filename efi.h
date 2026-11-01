#include <stdint.h>

#define EFIAPI __attribute__((ms_abi)) // x86_64 Microsofrtcalling convention

#define IN
#define OUT
#define OPTIONAL
#define CONST const

// Data types: section 2.3
typedef int64_t INTN;
typedef uint64_t UINTN;

typedef int8_t INT8;
typedef int16_t INT16;
typedef int32_t INT32;
typedef int64_t INT64;
typedef uint8_t UINT8;
typedef uint16_t UINT16;
typedef uint32_t UINT32;
typedef uint64_t UINT64;

typedef char CHAR8;
typedef void VOID;

typedef struct  {
    UINT32 TimeLow;
    UINT16 TimeMid;
    UINT16 TimeHighAndVersion;
    UINT8 ClockSeqHighAndReserved;
    UINT8 ClockSeqLow;
    UINT8 Node[6];
} __attribute__ ((packed)) EFI_GUID; 

typedef UINTN EFI_STATUS;
typedef VOID *EFI_HANDLE;
typedef VOID *EFI_EVENT;
typedef UINT64 EFI_LBA;
typedef UINTN EFI_TPL; 