#include "nitro/spi/ARM7/pm.h"

PMLEDStatus PMi_LEDStatus = PM_LED_ON;

u16 PMi_SwitchUtilityProc(u32 number, u16 parameter)
{
    switch (number) {
    case PM_UTIL_LED_ON:
        PM_SetLEDPattern(PM_LED_PATTERN_ON);
        PMi_SetLED(PM_LED_ON);
        break;
    case PM_UTIL_LED_BLINK_HIGH_SPEED:
        PM_SetLEDPattern(PM_LED_PATTERN_BLINK_HIGH);
        PMi_SetLED(PM_LED_BLINK_HIGH);
        break;
    case PM_UTIL_LED_BLINK_LOW_SPEED:
        PM_SetLEDPattern(PM_LED_PATTERN_BLINK_LOW);
        PMi_SetLED(PM_LED_BLINK_LOW);
        break;

    case PM_UTIL_LCD1_BACKLIGHT_ON:
        PMi_SetControl(PMIC_CTL_BKLT1);
        break;
    case PM_UTIL_LCD1_BACKLIGHT_OFF:
        PMi_ResetControl(PMIC_CTL_BKLT1);
        break;
    case PM_UTIL_LCD2_BACKLIGHT_ON:
        PMi_SetControl(PMIC_CTL_BKLT2);
        break;
    case PM_UTIL_LCD2_BACKLIGHT_OFF:
        PMi_ResetControl(PMIC_CTL_BKLT2);
        break;
    case PM_UTIL_LCD12_BACKLIGHT_ON:
        PMi_SetControl(PMIC_CTL_BKLT1 | PMIC_CTL_BKLT2);
        break;
    case PM_UTIL_LCD12_BACKLIGHT_OFF:
        PMi_ResetControl(PMIC_CTL_BKLT1 | PMIC_CTL_BKLT2);
        break;

    case PM_UTIL_SOUND_POWER_ON:
        PMi_SetControl(PMIC_CTL_SND_PWR);
        break;
    case PM_UTIL_SOUND_POWER_OFF:
        PMi_ResetControl(PMIC_CTL_SND_PWR);
        break;
    case PM_UTIL_SOUND_VOL_CTRL_ON:
        PMi_ResetControl(PMIC_CTL_SND_VOLCTRL);
        break;
    case PM_UTIL_SOUND_VOL_CTRL_OFF:
        PMi_SetControl(PMIC_CTL_SND_VOLCTRL);
        break;

    case PM_UTIL_FORCE_POWER_OFF:
        SND_BeginSleep();
        PMi_SetControl(PMIC_CTL_PWR_OFF);
        break;

    case PM_UTIL_GET_STATUS:
        switch (parameter) {
        case PM_UTIL_PARAM_BATTERY:
            return PMi_GetRegister(REG_PMIC_STAT_ADDR) & PMIC_STAT_VDET;
        case PM_UTIL_PARAM_BACKLIGHT:
            return PMi_GetRegister(REG_PMIC_CTL_ADDR) & (PMIC_CTL_BKLT1 | PMIC_CTL_BKLT2);
        case PM_UTIL_PARAM_SOUND_POWER:
            return PMi_GetRegister(REG_PMIC_CTL_ADDR) & PMIC_CTL_SND_PWR;
        case PM_UTIL_PARAM_SOUND_VOLUME:
            return 0;
        case PM_UTIL_PARAM_AMP:
            return PMi_GetRegister(REG_PMIC_OP_CTL_ADDR) & PMIC_OP_CTL;
        case PM_UTIL_PARAM_AMP_GAIN:
            return PMi_GetRegister(REG_PMIC_PGA_GAIN_ADDR) & PMIC_PGA_GAIN_MASK;
        case PM_UTIL_PARAM_BLINK:
            return PM_GetLEDPattern();
        default:
            return PM_RESULT_ERROR;
        }

    case PM_UTIL_SET_AMP:
        PMi_SetRegister(REG_PMIC_OP_CTL_ADDR, parameter & PMIC_OP_CTL);
        break;
    case PM_UTIL_SET_AMP_GAIN:
        PMi_SetRegister(REG_PMIC_PGA_GAIN_ADDR, parameter & PMIC_PGA_GAIN_MASK);
        break;
    case PM_UTIL_SET_BLINK:
        PM_SetLEDPattern(parameter);
        break;

    case PM_UTIL_GET_REGISTER:
        return PMi_GetRegister(parameter);
    case PM_UTIL_SET_REGISTER:
        PMi_SetRegister((parameter >> 8) & 0xFF, parameter & 0xFF);
        break;
    }

    return PM_RESULT_SUCCESS;
}

void PMi_SetLED(PMLEDStatus status)
{
    switch (status) {
    case PM_LED_ON:
        PMi_ResetControl(PMIC_CTL_LED_SW);
        break;
    case PM_LED_BLINK_HIGH:
        PMi_SetControl(PMIC_CTL_LED_SP | PMIC_CTL_LED_SW);
        break;
    case PM_LED_BLINK_LOW:
        PMi_ResetControl(PMIC_CTL_LED_SP);
        PMi_SetControl(PMIC_CTL_LED_SW);
        break;
    default:
        OS_Panic("Bad LED status");
        break;
    }

    PMi_LEDStatus = status;
}
