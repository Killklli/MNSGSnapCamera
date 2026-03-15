// Hook stubs for func_801D* functions - logs when each function is called
#include "modding.h"
#include "recomputils.h"
#include "types.h"
#include "common.h"
#include "ultra64.h"

typedef struct Unk593B30 {
    /* 0x00 */ u8  pad00[0x6A];
    /* 0x6A */ u16 field_6A;
    /* 0x6C */ u8  pad6C[0xAA - 0x6C];
    /* 0xAA */ u8  field_AA;
    /* 0xAB */ u8  padAB[0xB8 - 0xAB];
    /* 0xB8 */ u16 field_B8;
    /* 0xBA */ u8  padBA[0xBD - 0xBA];
    /* 0xBD */ u8  field_BD;
} Unk593B30;

extern u16 D_8020D1D6_5C90E6;
extern f32 D_8020D1D0_5C90E0;
extern Vector D_8020D1C0_5C90D0;

extern void func_801D7868_593778(Unk593B30 *arg0, void *arg1, u16 arg2, u16 arg3, u16 arg4);
extern f32  func_80003D88_4988(u16 angle, f32 *out_other_component);
extern s32  func_801D56D0_5915E0(Unk593B30 *arg0, void *arg1, Vector *arg2, s32 arg3, s32 arg4);
extern SYS_W D_8008CCC0_8D8C0;

/*
 * arg4 is passed on the caller stack in the original ABI usage.
 */
RECOMP_PATCH u8 func_801D7C20_593B30(Unk593B30 *arg0, void *arg1, u16 arg2, u16 arg3, u16 arg4) {
    u16 v1;
    u16 baseAngle;
    u16 diff;
    u16 sum;
    u8  flagsBD;
    u8  flagsAA;
    f32 tmp44;
    f32 ret_f0;
    Vector pos;
    v1 = arg0->field_6A;
    baseAngle = D_8020D1D6_5C90E6;
    diff = (u16)(v1 - baseAngle);
    sum  = (u16)(diff + arg2);

    if (sum <= (u16)(arg2 << 1)) {
        D_8020D1D6_5C90E6 = v1;
        arg0->field_B8 = 0;
        arg0->field_BD = 0;
        return 0xFF;
    }

    flagsBD = arg0->field_BD;

    /*
     * If diff has bit 15 set, test BD bit 0.
     * Otherwise, test BD bit 1.
     */
    if (diff & 0x8000) {
        if (flagsBD & 0x01) {
            if (flagsBD & 0x80) {
                goto use_current_global_angle;
            }
            arg0->field_BD = 0;
            goto after_angle_adjust;
        }
    } else {
        if (flagsBD & 0x02) {
            if (flagsBD & 0x80) {
                goto use_current_global_angle;
            }
            arg0->field_BD = 0;
            goto after_angle_adjust;
        }
    }

    /*
     * If diff has bit 15 set, test AA bit 0.
     * Otherwise, test AA bit 1.
     */
    flagsAA = arg0->field_AA;
    if (diff & 0x8000) {
        if (flagsAA & 0x01) {
            if (flagsBD & 0x80) {
                goto use_current_global_angle;
            }
            arg0->field_BD = 0;
            goto after_angle_adjust;
        }
    } else {
        if (flagsAA & 0x02) {
            if (flagsBD & 0x80) {
                goto use_current_global_angle;
            }
            arg0->field_BD = 0;
            goto after_angle_adjust;
        }
    }

    func_801D7868_593778(arg0, arg1, diff, arg3, arg4);

    D_8020D1D6_5C90E6 = (u16)(D_8020D1D6_5C90E6 + arg0->field_B8);

    /*
     * Overflow / sign-crossing style correction logic.
     */
    if (!(((arg0->field_B8 ^ diff) & 0x8000) != 0)) {
        v1 = arg0->field_6A;
        if ((((u16)(v1 - D_8020D1D6_5C90E6) ^ diff) & 0x8000) != 0) {
            D_8020D1D6_5C90E6 = v1;
        }
    }

use_current_global_angle:
    if (D_8008CCC0_8D8C0.controller[0].button_held_down & R_TRIG) {
        D_8020D1D6_5C90E6 = v1;
    }
    baseAngle = D_8020D1D6_5C90E6;

after_angle_adjust:
    ret_f0 = func_80003D88_4988(baseAngle, &tmp44);

    pos.x = (D_8020D1D0_5C90E0 * tmp44) - D_8020D1C0_5C90D0.x;
    pos.y = 0.0f;
    pos.z = (D_8020D1D0_5C90E0 * ret_f0) - D_8020D1C0_5C90D0.z;

    return (u8)func_801D56D0_5915E0(arg0, arg1, &pos, 0, 0x3F00);
}