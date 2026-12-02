/*
  MCU tables for STM32H5
 */

#if defined(STM32H5)

#define STM32_UNKNOWN 0
#define STM32_H56x    0x484

mcu_des_t mcu_descriptions[] = {
    { STM32_UNKNOWN,     "STM32H5???"},
    { STM32_H56x,        "STM32H56x/57x"},
};

const mcu_rev_t silicon_revs[] = {
};

#endif // STM32H5
