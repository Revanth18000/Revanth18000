/*
 * IR Remote Controlled Device Using 8051 - reference firmware
 * MCU: AT89S52 / Keil C51
 *
 * Assumptions: 11.0592 MHz crystal; TSOP1738 output on INT0 (P3.2);
 * relay-driver input on P1.0. Confirm wiring and timer calibration.
 *
 * The NEC receiver output is active LOW. This minimal edge/pulse decoder
 * uses INT0 falling-edge interrupts and Timer0 intervals. It is a starting
 * implementation: validate timing windows and frame format with your
 * specific remote/TSOP module using a logic analyzer or oscilloscope.
 */

#include <REGX51.H>

sbit IR_IN = P3^2;   /* INT0 */
sbit RELAY = P1^0;   /* driver input, not relay coil */

volatile unsigned int pulse_ticks = 0;
volatile unsigned char bit_count = 0;
volatile unsigned long frame_data = 0;
volatile bit frame_ready = 0;
volatile bit receiving = 0;

/* Timer0 counts at approximately 1.085 us per machine cycle
   for a classic 12T 8051 at 11.0592 MHz. */
void timer0_init(void) {
    TMOD = (TMOD & 0xF0) | 0x01; /* Timer0 mode 1 */
    TR0 = 0;
    TF0 = 0;
}

unsigned int timer0_measure(void) {
    unsigned int t;
    TH0 = 0; TL0 = 0; TF0 = 0; TR0 = 1;
    while (IR_IN == 0) {
        if (TF0) break;
    }
    TR0 = 0;
    t = ((unsigned int)TH0 << 8) | TL0;
    return t;
}

/* Falling edge begins a low pulse. The ISR measures its duration. */
void ext0_isr(void) interrupt 0 {
    unsigned int low_time;
    low_time = timer0_measure();

    /* Approximate windows in timer ticks; calibrate for clock/core. */
    if (low_time > 7000 && low_time < 11000) {
        /* NEC leader mark: start/restart frame */
        receiving = 1;
        bit_count = 0;
        frame_data = 0;
    } else if (receiving && low_time > 300 && low_time < 800) {
        /* NEC data mark; the following space distinguishes 0 and 1.
           This simple reference samples the next space duration. */
        unsigned int space_time = 0;
        unsigned int loops = 0;
        TR0 = 0; TH0 = 0; TL0 = 0; TF0 = 0; TR0 = 1;
        while (IR_IN == 1 && loops++ < 50000) {
            if (TF0) break;
        }
        TR0 = 0;
        space_time = ((unsigned int)TH0 << 8) | TL0;

        frame_data >>= 1;
        if (space_time > 1000 && space_time < 2500)
            frame_data |= 0x80000000UL;

        bit_count++;
        if (bit_count >= 32) {
            frame_ready = 1;
            receiving = 0;
        }
    }
}

void main(void) {
    unsigned char address, address_inv, command, command_inv;

    RELAY = 0; /* safe default: demo load OFF */
    timer0_init();

    IT0 = 1;   /* INT0 falling-edge triggered */
    EX0 = 1;
    EA = 1;

    while (1) {
        if (frame_ready) {
            EA = 0;
            frame_ready = 0;
            address      = (unsigned char)(frame_data & 0xFF);
            address_inv  = (unsigned char)((frame_data >> 8) & 0xFF);
            command      = (unsigned char)((frame_data >> 16) & 0xFF);
            command_inv  = (unsigned char)((frame_data >> 24) & 0xFF);
            EA = 1;

            /* NEC standard complement check */
            if ((unsigned char)(address ^ address_inv) == 0xFF &&
                (unsigned char)(command ^ command_inv) == 0xFF) {
                /* Replace 0x10 with the command captured from your remote. */
                if (command == 0x10)
                    RELAY = 1;
                /* Replace 0x11 with the OFF command captured from your remote. */
                else if (command == 0x11)
                    RELAY = 0;
            }
        }
    }
}
