;------------------------------------------------------------------------------
; config.inc - SHARED DEFINITIONS
;------------------------------------------------------------------------------

; NOTE: keep comments on their own lines. A ";" comment after a #define
; becomes part of the macro and breaks the build.

; Treat Special Function Registers as standard memory addresses
#define __SFR_OFFSET 0
; Standard AVR I/O definitions (PORTB, DDRC, etc.)
#include <avr/io.h>

; --- GLOBAL REGISTER ALLOCATIONS ---
; General-purpose working register used for immediate math/logic
#define temp r16
; Stores the current ASCII character read from the keypad
#define key_val r17
; Tracks consecutive wrong code entries (triggers deadlock at 2)
#define fail_count r23
; Accumulates random timing data for the LFSR seed
#define entropy r19
; Low byte of the current rolling code seed
#define seed_L r24
; High byte of the current rolling code seed
#define seed_H r25
