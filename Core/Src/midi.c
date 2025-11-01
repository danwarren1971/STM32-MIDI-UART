/*
 * midi.c
 *
 *  Created on: Apr 6, 2025
 *      Author: dan
 */


// midi.c
#include "midi.h"
#include "main.h"        // For huart2
#include <string.h>
#include <stdio.h>
extern UART_HandleTypeDef huart2;

static uint8_t midi_status = 0;
static uint8_t midi_data[2];
static uint8_t data_index = 0;


void MIDI_ProcessByte(uint8_t byte, uint8_t desired_channel) {
    if (byte & 0x80) {
        // Status byte
        midi_status = byte;
        data_index = 0;
    } else if (midi_status) {
        // Data byte
        midi_data[data_index++] = byte;

        if (data_index == 2) {
            uint8_t channel = midi_status & 0x0F;
            uint8_t type = midi_status & 0xF0;

            if (channel == desired_channel) {
                if (type == 0x90 && midi_data[1] > 0) {
                    MIDI_HandleNoteOn(channel + 1, midi_data[0], midi_data[1]);
                } else if (type == 0x80 || (type == 0x90 && midi_data[1] == 0)) {
                    MIDI_HandleNoteOff(channel + 1, midi_data[0]);
                } else {
                    MIDI_HandleOtherMessage(midi_status, midi_data[0], midi_data[1]);
                }
            }

            data_index = 0;
        }
    }
}

void MIDI_HandleNoteOn(uint8_t channel, uint8_t note, uint8_t velocity) {
    char msg[64];
    snprintf(msg, sizeof(msg), "Note On - Ch %d: Note %d, Vel %d\r\n", channel, note, velocity);
    SendString(&huart2, msg);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
}

void MIDI_HandleNoteOff(uint8_t channel, uint8_t note) {
    char msg[64];
    snprintf(msg, sizeof(msg), "Note Off - Ch %d: Note %d\r\n", channel, note);
    SendString(&huart2, msg);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
}

void MIDI_HandleOtherMessage(uint8_t status, uint8_t data1, uint8_t data2) {
    char msg[64];
    snprintf(msg, sizeof(msg), "Other MIDI: 0x%02X 0x%02X 0x%02X\r\n", status, data1, data2);
    SendString(&huart2, msg);
}
