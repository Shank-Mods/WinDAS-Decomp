// ============================================================================================
// PRC HOOK (procedure engine -> SimMonitor). ACTIVE since session 5 wave 2.
// ============================================================================================
// RunProcedureOnSim runs a real .prc file with prc::CProcedureRunner against the session's
// CEcsMonitor (so every register access goes over the wire to SimMonitor and lands in the
// session's WinDAS byte log), with:
//   - SimPrcHost: IPrcHost over SimSession (register names/limits and ClearCache from the bus file,
//     SetGroupModeIndex on the bus GRP table, RunStdSequenceA/B from the .std block, SG plumbing
//     logged only),
//   - ScriptedPrcUI: a deterministic IProcedureUI that records every call, keeps slider and
//     product-edit state, and never sleeps (Sleep advances a virtual clock),
//   - RecordingRegs: an IRegisterIO proxy that records every ReadReg/WriteReg with the step it
//     came from and the last operator action before it (for the safety analysis),
//   - a LoggingPatternGenerator (src/core/sg).
// The operator is simulated by a fixed policy (see PrcRunOptions and docs/rebuild_integ.md):
// ADJUST-type screens get one slider step up and one down on slider 0, then a button is pressed
// in the preference order OK, NEXT, CONTINUE, VERIFY, ... (CANCEL last); revisiting a screen
// rotates to the next button; a screen seen more than maxVisits times ends the run with CANCEL
// (or Esc if no CANCEL button). Runaway automatic loops are stopped after maxSteps step
// executions. Nothing here is an original function (no `// Original:` tags).
// ============================================================================================
#pragma once
#include "integ/sim_session.h"
#include <string>
#include <vector>

namespace windas {

constexpr bool kIntegHasPrc = true;

struct PrcRunOptions {
    int sgType = 8;                    // CSgCtrl::GetSgType: 8 = MANUAL (no generator attached)
    std::vector<int> buttons;          // scripted presses (slot 1..5) used before the policy
    int maxVisits = 3;                 // per screen step, before giving up with CANCEL/Esc
    int maxPresses = 400;              // operator actions in total
    int maxSteps = 20000;              // step executions in total (runaway auto loops)
    bool adjustSliders = true;         // one +1 / -1 slider step on every screen with sliders
    std::string productText[3] = {"2002", "10", "123456"};   // year, week, serial edits
    bool cancelFirstScreen = false;    // press CANCEL (or Esc) on the first operator screen
    // Path given to the window title (the original uses g_strPrcPath, an absolute path built by
    // CProcSelDlg::RunSelectedProcedure). Empty = the prcFile argument. Goldens use a fixed path
    // so they don't depend on where the originals are.
    std::string titlePath;
};

// One register access made by the procedure (through the runner's IRegisterIO).
struct PrcRegAccess {
    char kind = 'R';                   // 'R' or 'W'
    WORD handle = 0;
    int value = 0;                     // written value, or the value read
    int flags = 0;
    int rc = 0;
    int step = 0;                      // procedure step number executing
    int code = 0;                      // its step code
    std::string cause;                 // "init" (no operator action yet), "slider", or the label
                                       // of the last button pressed ("OK", "CANCEL", ...), "esc"
    bool missing = false;              // handle not in the loaded command file
};

enum PrcRunStatus {
    PRC_RUN_COMPLETED = 0,             // the procedure closed itself (END / button CANCEL id 2 / Esc)
    PRC_RUN_LOOP_GUARD = 1,            // the policy ran out of new answers and pressed CANCEL/Esc
    PRC_RUN_STEP_LIMIT = 2,            // automatic steps kept running (no screen reached)
    PRC_RUN_PRESS_LIMIT = 3,
    PRC_RUN_LOAD_FAILED = 4,
};

struct PrcSimResult {
    int status = PRC_RUN_LOAD_FAILED;
    std::string stopReason;
    std::string title;
    std::vector<std::string> messages; // message boxes shown by the procedure, in order
    std::vector<std::string> events;   // UI calls, operator actions and register accesses, in order
    std::vector<PrcRegAccess> regs;
    int presses = 0;
    int stepsRun = 0;
    long long virtualMs = 0;
    bool writesCdcd = false;           // any access to handle 0xCDCD
};

// Runs one procedure file through CProcedureRunner with registers on the session's SimMonitor.
PrcSimResult RunProcedureOnSim(SimSession& session, const std::string& prcFile,
                               const PrcRunOptions& options = PrcRunOptions());
// Old declaration kept: `buttons` = scripted presses, then the default policy.
PrcSimResult RunProcedureOnSim(SimSession& session, const std::string& prcFile, const std::vector<int>& buttons);

// Text form of a run for a golden file: header lines, the event list, then the WinDAS byte log.
std::string PrcGoldenText(const std::string& prcName, const std::string& model, const PrcRunOptions& options,
                          const PrcSimResult& r, const std::string& winLog);

} // namespace windas
