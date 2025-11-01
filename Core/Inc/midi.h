// midi.h
#ifndef MIDI_H
#define MIDI_H

#include <stdint.h>

void MIDI_ProcessByte(uint8_t byte, uint8_t desired_channel);

// Optional: You could expose these if you want to use them directly
void MIDI_HandleNoteOn(uint8_t channel, uint8_t note, uint8_t velocity);
void MIDI_HandleNoteOff(uint8_t channel, uint8_t note);
void MIDI_HandleOtherMessage(uint8_t status, uint8_t data1, uint8_t data2);

#endif // MIDI_H
