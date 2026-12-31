#ifndef RECOMP_CODBOD_RUMBLE_H
#define RECOMP_CODBOD_RUMBLE_H

/* Higher-priority effects can interrupt shorter, quieter ones. */
typedef enum {
    CODBOD_RUMBLE_SHOT,
    CODBOD_RUMBLE_GRENADE_THROW,
    CODBOD_RUMBLE_FLASH_THROW,
    CODBOD_RUMBLE_EQUIPMENT,
    CODBOD_RUMBLE_NVG,
    CODBOD_RUMBLE_KNIFE_SWING,
    CODBOD_RUMBLE_BLAST_SOFT,
    CODBOD_RUMBLE_HIT,
    CODBOD_RUMBLE_RELOAD,
    CODBOD_RUMBLE_KNIFE_HIT,
    CODBOD_RUMBLE_FLASH_BLAST,
    CODBOD_RUMBLE_BLAST,
    CODBOD_RUMBLE_BREACH,
    CODBOD_RUMBLE_DEATH,
    CODBOD_RUMBLE_DEFEAT,
    CODBOD_RUMBLE_COUNT
} CodBodRumbleEvent;

/* The guest and audio threads publish events; only the window thread drives SDL. */
void codbod_rumble_signal(CodBodRumbleEvent event);
int codbod_rumble_listening(void);

#endif
