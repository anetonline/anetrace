// ==========================
// qol.js
// ==========================
// Pause menu, replay, analytics, accessibility, favorite tracks

// --- Pause Menu ---
function qol_pauseMenu(state, consoleObj) {
    // Accepts game state and console object for UI redraws
    var lines = [
        "===== GAME PAUSED =====",
        "",
        "Track: " + (state.trackName || "Unknown"),
        "Segment: " + (state.segment || 0),
        "Laps: " + (state.laps || 1) + "/" + (state.lapsPerRace || 1),
        "Score: " + (state.score || 0),
        "Tire Damage: " + (state.tireDamage || 0) + "/" + (state.maxDamage || 50),
        "",
        "A/D = Steer | W/F = Shoot | SPACE = Boost",
        "P = Resume | Q = Quit"
    ];
    for (var i = 0; i < lines.length; i++) {
        if (consoleObj && consoleObj.putmsg) consoleObj.putmsg(lines[i] + "\n");
    }
}

function qol_displayPauseMenu(state, consoleObj) {
    qol_pauseMenu(state, consoleObj);
    // Wait for user input: resume/quit
    var paused = true;
    var key = null;
    while (paused) {
        key = consoleObj.getkey();
        if (key && (key.toUpperCase() === "P" || key.toUpperCase() === "Q")) {
            paused = false;
            return key.toUpperCase();
        }
    }
}

// --- Instant Replay ---
function qol_showInstantReplay(trackId, ghostData, consoleObj) {
    // Play back ghost car on this trackId
    if (!ghostData || ghostData.length === 0) return;
    for (var i = 0; i < ghostData.length; i++) {
        var frame = ghostData[i];
        // Redraw console/car here, optionally with HUD or controls
        if (consoleObj && consoleObj.putmsg) consoleObj.putmsg("Ghost: Seg " + frame.segment + " Lane " + frame.lane + "\n");
    }
}

// --- Analytics ---
function qol_showAnalytics(stats, consoleObj) {
    if (!stats) return;
    var lines = [
        "=== PERFORMANCE ===",
        "Avg Speed: " + (stats.avgSpeed || 0).toFixed(2),
        "Max Combo: " + (stats.maxCombo || 0),
        "Hit Rate: " + (stats.hitRate || 0).toFixed(2),
        "Favorite Track: " + (stats.favoriteTrack || "Unknown"),
        ""
    ];
    for (var i = 0; i < lines.length; i++) {
        if (consoleObj && consoleObj.putmsg) consoleObj.putmsg(lines[i] + "\n");
    }
}

function qol_showPerformanceGraph(statList, consoleObj) {
    // Simple ASCII chart for speed, score, etc.
    if (!statList || statList.length === 0) return;
    var graph = "Speed Graph:\n";
    for (var i = 0; i < statList.length; i++) {
        graph += "[" + repeatChar("#", Math.floor(statList[i].speed * 10)) + "]\n";
    }
    if (consoleObj && consoleObj.putmsg) consoleObj.putmsg(graph);
}

// --- Accessibility ---
var qolSettings = {
    colorblindMode: false,
    difficulty: "Normal"
};

function qol_setColorblindMode(enabled) {
    qolSettings.colorblindMode = !!enabled;
    // Could apply alternate ANSI palette here
}

function qol_setDifficulty(level) {
    qolSettings.difficulty = level;
}

function qol_enablePracticeMode() {}
function qol_enableTutorialMode() {}

function qol_favoriteTrack(trackId) {
    // Track favorite status for player
    if (!qolSettings.favorites) qolSettings.favorites = [];
    if (qolSettings.favorites.indexOf(trackId) === -1)
        qolSettings.favorites.push(trackId);
}

function qol_getHUDString() {
    return "QOL: Colorblind " + (qolSettings.colorblindMode ? "[ON]" : "[OFF]")
        + ", Difficulty: " + qolSettings.difficulty
        + (qolSettings.favorites && qolSettings.favorites.length ? " | Favorites: " + qolSettings.favorites.join(", ") : "");
}

/* Usage:
- Pause menu: qol_displayPauseMenu(state, consoleObj)
- Instant replay: qol_showInstantReplay(trackId, ghostData, consoleObj)
- Analytics: qol_showAnalytics(stats, consoleObj)
- Performance graph: qol_showPerformanceGraph(statList, consoleObj)
- Accessibility mode: qol_setColorblindMode(true/false), qol_setDifficulty(level)
- Practice/tutorial: qol_enablePracticeMode(), qol_enableTutorialMode()
- Favorites: qol_favoriteTrack(trackId)
- HUD: qol_getHUDString()
*/