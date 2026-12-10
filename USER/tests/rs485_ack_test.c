#include <assert.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define __LED_H
static unsigned long test_led1, test_led2, test_led3, test_led4;
#define OUT_LED1 test_led1
#define OUT_LED2 test_led2
#define OUT_LED3 test_led3
#define OUT_LED4 test_led4
#define main firmware_main
#include "../main.c"
#undef main

uint32_t Max_ACKdelay_time;
char Slave_Received_ACK_Successfully_flag, ALC3_warning_flag, DOWN_UP_LED_flag;
float Starting_voltage, measured_voltage;
char mode_SM = 2;
uint32_t DOWN_land0_31, DOWN_land32_63, DOWN_land64_95, DOWN_land96_127;
uint32_t UP_land0_31, UP_land32_63, UP_land64_95, UP_land96_127;
char USART2_change_flag;
unsigned char RS485_USART2_ReceiveData[RS485_RX_BUFF_SIZE];

static jmp_buf done;
static int step, crc_ok;
static const unsigned char floors[] = {0, 31, 32, 63, 64, 95, 96, 127, 128, 255};
static unsigned int test_index;
static uint32_t warning_epoch;
static unsigned int warning_step;
static int test_late_ack, powered_off;
static const struct {
    uint32_t elapsed;
    unsigned long led2;
} warning_samples[] = {
    {26999, 0}, {27000, 1}, {27499, 1}, {27500, 0},
    {28000, 1}, {28500, 0}, {29000, 1}, {29500, 0}, {30000, 0}
};

static uint32_t *down[] = {
    &DOWN_land0_31, &DOWN_land32_63, &DOWN_land64_95, &DOWN_land96_127
};
static uint32_t *up[] = {
    &UP_land0_31, &UP_land32_63, &UP_land64_95, &UP_land96_127
};

void all_config(void) {}
void IWDG_Init(u8 prer, u16 rlr) { (void)prer; (void)rlr; }
void RS485_init(u32 baud, uint16_t parity) { (void)baud; (void)parity; }
void CAN_INIT(u16 a, u16 b, u16 c, u16 d, u16 e)
{ (void)a; (void)b; (void)c; (void)d; (void)e; }
void Slave_Poweroff(void)
{
    if (mode_SM == 1) {
        assert(test_led2 == 0);
        powered_off = 1;
        longjmp(done, 1);
    }
}
void LED_flash_1s(void) {}
void RS485_Send(unsigned char *data, u8 len) { (void)data; (void)len; }
int check_modbus_frame(unsigned char *buffer, int length)
{ (void)buffer; (void)length; return crc_ok; }
void USART2_clear(void) { memset(RS485_USART2_ReceiveData, 0, RS485_RX_BUFF_SIZE); }

static void set_bits(void)
{
    unsigned int i;
    for (i = 0; i < 4; i++) {
        *down[i] = UINT32_MAX;
        *up[i] = UINT32_MAX;
    }
}

static void check_bits(unsigned char floor, int should_clear)
{
    unsigned int i;
    for (i = 0; i < 4; i++) {
        uint32_t expected = UINT32_MAX;
        if (should_clear && floor < 128 && floor / 32 == i)
            expected &= ~(1U << (floor % 32));
        assert(*down[i] == expected);
        assert(*up[i] == expected);
    }
}

void all_run(void)
{
    unsigned char floor;
    if (mode_SM == 1) {
        if (warning_step > 0) {
            unsigned int previous = warning_step - 1;
            if (test_late_ack)
                assert(test_led2 == 1);
            else
                assert(test_led2 == warning_samples[previous].led2);
        }
        if (test_late_ack && warning_step == 1) {
            Slave_Received_ACK_Successfully_flag = 1;
            return;
        }
        if (warning_step == sizeof(warning_samples) / sizeof(warning_samples[0]))
            longjmp(done, 1);
        count_RS485_time = warning_epoch +
            (test_late_ack ? 27000 : warning_samples[warning_step].elapsed);
        warning_step++;
        return;
    }
    if (step == 0) {
        set_bits();
        step++;
        return;
    }
    if (step == 1) {
        check_bits(0, 0);
        step++;
    }
    if (test_index == sizeof(floors) + 2)
        longjmp(done, 1);
    floor = test_index < sizeof(floors) ? floors[test_index] : 4;
    if (step == 2) {
        set_bits();
        RS485_USART2_ReceiveData[0] = 0x03;
        RS485_USART2_ReceiveData[1] = 0x41;
        RS485_USART2_ReceiveData[2] = 0x42;
        RS485_USART2_ReceiveData[3] = 0x43;
        RS485_USART2_ReceiveData[5] = floor;
        RS485_USART2_ReceiveData[6] = 0x44;
        crc_ok = test_index != sizeof(floors);
        if (test_index == sizeof(floors) + 1)
            RS485_USART2_ReceiveData[0] = 0;
        USART2_change_flag = 1;
        step = 3;
    } else if (step == 3) {
        check_bits(floor, test_index < sizeof(floors));
        set_bits();
        step = 4;
    } else {
        check_bits(floor, 0);
        test_index++;
        step = 2;
    }
}

int main(void)
{
    if (setjmp(done) == 0)
        firmware_main();
    mode_SM = 1;
    DOWN_UP_LED_flag = 1;
    warning_epoch = UINT32_MAX - 1000;
    count_RS485_time = warning_epoch;
    if (setjmp(done) == 0)
        firmware_main();
    assert(warning_step == sizeof(warning_samples) / sizeof(warning_samples[0]));
    warning_step = 0;
    test_late_ack = 1;
    test_led2 = 0;
    count_RS485_time = warning_epoch;
    if (setjmp(done) == 0)
        firmware_main();
    assert(powered_off);
    puts("RS485 ACK and slave warning reference tests passed");
    return 0;
}
