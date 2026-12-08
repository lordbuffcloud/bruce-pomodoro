/* ⬡ CK42X · ck42x.com
 * pomodoro.h: pomodoro work/break interval timer declarations
 * gold on black. sting once.
 */

// WHY: header defining Pomodoro timer class and state structures
// INVARIANT: private methods encapsulate all timer graphics and logic
// SAFETY: prevents unsafe memory access by keeping state encapsulated
// TRAP: timer relies on global Bruce config and tft globals
// SEE: Bruce module conventions

#ifndef __POMODORO_H__
#define __POMODORO_H__

#include <globals.h>

class Pomodoro {
private:
    enum Phase {
        PHASE_WORK = 0,
        PHASE_SHORT_BREAK = 1,
        PHASE_LONG_BREAK = 2,
    };

    enum SetupField {
        FIELD_WORK = 0,
        FIELD_SHORT = 1,
        FIELD_LONG = 2,
        FIELD_ROUNDS = 3,
        FIELD_SOUND = 4,
        FIELD_START = 5,
    };

    int workMin = 25;
    int shortMin = 5;
    int longMin = 15;
    int roundsBeforeLong = 4;
    bool playSoundOnPhaseEnd = true;

    int round = 1;
    Phase phase = PHASE_WORK;

    int centerX = tftWidth / 2;
    int centerY = tftHeight / 2;

    bool configure();
    void runSession();
    bool runPhase(Phase p, int durationSec);
    void drawSetup(SetupField field);
    void drawRunFrame(Phase p, int remainingSec, int phaseDurationSec);
    bool playPhaseEndAlarm(Phase justEnded);
    const char *phaseName(Phase p);
    uint16_t phaseColor(Phase p);
    bool responsiveDelay(unsigned long ms);

    void ledBegin();
    void ledEnd();
    void ledSetPhase(Phase p, bool dim);
    void ledBreathTick(Phase p, unsigned long t, bool paused);
    void drawRoundDots(Phase p);
    void playStartupChime();
    void playLongBreakFanfare();

public:
    Pomodoro();
    ~Pomodoro();
};

#endif
