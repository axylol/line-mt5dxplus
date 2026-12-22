#include "bana.h"
#include <string.h>
#include "shared/line.h"
#include "shared/input.h"
#include "shared/config.h"

#pragma push(pack, 1)
enum BngRwIdType
{
    IDTYPE_UNKNOWN = 0x00,
    IDTYPE_BNG = 0x100,
    IDTYPE_BNG_AUTH = 0x101,
    IDTYPE_BNG_OTHER = 0x102,
    IDTYPE_SEGA = 0x200,
    IDTYPE_TITO = 0x300,
    IDTYPE_MOBILE0 = 0x800
};

enum BngRwCardType
{
    CARDTYPE_UNKNOWN = 0x00,
    CARDTYPE_MIFAREUNKNOWN = 0x100,
    CARDTYPE_MIFARE1K = 0x101,
    CARDTYPE_MIFAREMINI = 0x102,
    CARDTYPE_FELICAUNKNOWN = 0x200,
    CARDTYPE_FELICALITE = 0x201,
    CARDTYPE_FELICAPLUG = 0x203,
    CARDTYPE_FELICASTD = 0x202,
    CARDTYPE_MFELICA = 0x210
};

enum BngRwMCarrier
{
    MCARRIER_UNKNOWN = 0x00,
    MCARRIER_DOCOMO = 0x100,
    MCARRIER_AU = 0x200,
    MCARRIER_SOFTBANK = 0x300,
    MCARRIER_WILLCOM = 0x400
};

struct BngRwCardHandle_t
{
    BngRwCardType cardType; // 0
    int idLen;              // 4
    int felicaOS;           // 8
    uint8_t chipId[16];     // 12
};

struct BngRwResWaitTouch_t
{
    BngRwCardHandle_t cardHandle; // 0
    uint8_t uc_chipId[16];        // 28
    char chipId[36];              // 44
    char accessCode[24];          // 80
    BngRwIdType idType;           // 104
    BngRwCardType cardType;       // 108
    BngRwMCarrier carrierType;    // 112
    int32_t felicaOS;             // 116
    char bngProductId[8];         // 120
    uint32_t bngId;               // 128
    uint16_t bngTypeCode;         // 132
    uint8_t bngRegionCode;        // 134
    uint8_t ucBlock1[16];         // 135
    uint8_t ucBlock2[16];         // 151
    char pad2[1];                 // 167
};

enum BngRwStat
{
    BNGRW_S_OK = 0x00,
    BNGRW_S_CANCEL = 0x03
};

typedef void(__cdecl *BngCommandCallback)(int deviceId, BngRwStat status, void *userData);
typedef void(__cdecl *BngWaitTouchCallback)(int deviceId, BngRwStat status, BngRwResWaitTouch_t *res, void *userData);

#pragma pop(pack)

int jmp_BngRwAttach(int deviceId, void *name, int a3, int flags, BngCommandCallback callback, void *userData)
{
    return 1;
}

int jmp_BngRwReqLed(int deviceId, int ledType, BngCommandCallback callback, void *userData)
{
    return 1;
}

int jmp_BngRwReqBeep(int deviceId, int beepType, BngCommandCallback callback, void *userData)
{
    return 1;
}

int jmp_BngRwDevReset(int deviceId, BngCommandCallback callback, void *userData)
{
    return 1;
}

int jmp_BngRwReqWaitTouch(int deviceId, int timeout, int options, BngWaitTouchCallback callback, void *userData)
{
    if (get_card())
    {
        BngRwResWaitTouch_t res;
        memset(&res, 0, sizeof(res));

        res.idType = IDTYPE_BNG;
        strcpy(res.accessCode, config.accessCode);
        strcpy(res.chipId, config.chipId);

        *(int*)((uintptr_t)userData + 8) = 0;
        memcpy((void*)((uintptr_t)userData + 16), &res, sizeof(res));
        return 1;
    }

    return -1;
}

int jmp_BngRwIsCmdExec(int deviceId)
{
    return 0;
}

int jmp_BngRwReqCancel(int deviceId)
{
    return 1;
}

int jmp_BngRwSetAction(int deviceId, int a2, BngCommandCallback callback, void *userData)
{
    return 1;
}


void bana_init()
{
    Line::Hook((void *)0xaa669b4, (void *)jmp_BngRwAttach);
    Line::Hook((void *)0xaa6625c, (void *)jmp_BngRwReqLed);
    Line::Hook((void *)0xaa6613c, (void *)jmp_BngRwReqBeep);
    Line::Hook((void *)0xaa66366, (void *)jmp_BngRwReqWaitTouch);
    Line::Hook((void *)0xaa66498, (void *)jmp_BngRwDevReset);
    Line::Hook((void *)0xaa66928, (void *)jmp_BngRwIsCmdExec);
    Line::Hook((void *)0xaa65c6a, (void *)jmp_BngRwReqCancel);
    Line::Hook((void *)0xaa66036, (void *)jmp_BngRwSetAction);
}