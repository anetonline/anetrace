// ==========================
// ai.js
// ==========================
// AI profiles, boss races, learning AI, tuning opponents

// --- AI Profiles ---
var aiProfiles = [
    { id: "aggressive", label: "Aggressive", speedMod: 1.15, blockChance: 0.10, risk: 1 },
    { id: "defensive", label: "Defensive", speedMod: 0.98, blockChance: 0.30, risk: 0 },
    { id: "random",    label: "Random",    speedMod: 1.0,  blockChance: 0.18, risk: 0.5 },
    { id: "learning",  label: "Learning",  speedMod: 1.1,  blockChance: 0.20, risk: 0.7 }
];

// --- Per-race AI State ---
var activeOpponentAI = null; // { profile, state }
var bossRaceActive = false;
var bossOpponent = null;

// --- Setup/Selection ---
function ai_setupProfile(profileIdOrObj) {
    if (typeof profileIdOrObj === "string") {
        var found = null;
        for (var i = 0; i < aiProfiles.length; i++) {
            if (aiProfiles[i].id === profileIdOrObj) {
                found = aiProfiles[i];
                break;
            }
        }
        if (!found) found = aiProfiles[0];
        activeOpponentAI = { profile: found, state: {} };
    } else {
        // If passing custom profile or tuning object
        activeOpponentAI = { profile: profileIdOrObj, state: {} };
    }
}

// Learning stub: record player move history and "learn"
function ai_train(playerMoves) {
    // playerMoves: array of { segment, lane, speed, action }
    // Real implementation would update the "learning" model for adaptive opponent
    // Example: higher block chance if player lane-switches frequently
    // (Stub for future ML implementation)
    // e.g. Update activeOpponentAI.state with top player maneuvers, steering, etc.
    if (activeOpponentAI && activeOpponentAI.profile.id === "learning") {
        activeOpponentAI.state.playerPatterns = playerMoves.slice(-10); // Last 10 moves
    }
}

function ai_getOpponentBehavior(currentSegment) {
    // Returns behavior for opponent at this moment
    if (!activeOpponentAI) ai_setupProfile("random");
    var ai = activeOpponentAI.profile;
    // Example: block, bump, boost, risk-take, based on profile and segment
    return {
        speedMod: ai.speedMod,
        block: Math.random() < ai.blockChance,
        risk: ai.risk,
        maneuver: ai.label + " behavior at seg " + currentSegment
    };
}

// --- Boss Race Logic ---
function ai_spawnBossRace(opponentName) {
    bossRaceActive = true;
    bossOpponent = {
        name: opponentName || "BOSS RACER",
        traits: {
            speedMod: 1.3,
            special: "superBlock",
            uniqueMoves: ["shockwave", "doubleBoost"]
        }
    };
    // Announce boss race
    // If using console: console.print("\nBOSS RACE: " + bossOpponent.name + " has arrived!\n");
}

function ai_getBossStatus() {
    return bossRaceActive ? "Boss: " + bossOpponent.name + " (" + bossOpponent.traits.special + ")" : "";
}

// --- Tuning/Performance ---
function ai_tuneOpponent(params) {
    // Accept param overrides: e.g. { speedMod: 1.2, blockChance: 0.15 }
    if (activeOpponentAI) {
        for (var k in params) activeOpponentAI.profile[k] = params[k];
    }
}

// --- For HUD/UI ---
function ai_getHUDString() {
    if (bossRaceActive) return "BOSS: " + bossOpponent.name;
    if (activeOpponentAI) return "AI: " + activeOpponentAI.profile.label;
    return "AI: Random";
}

/*
Usage:
- Before race: ai_setupProfile("aggressive") or ai_setupProfile({ id: "custom", ... })
- On player moves: ai_train(playerMoves)
- Each frame: ai_getOpponentBehavior(segment)
- For boss event: ai_spawnBossRace("RIVAL 9000")
- Boss HUD: ai_getBossStatus()
- For HUD: ai_getHUDString()
*/