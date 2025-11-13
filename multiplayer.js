// ==========================
// multiplayer.js
// ==========================
// Multiplayer, ghost races, leaderboards, teams, tournaments

// --- Ghost Race System ---
var ghostRacers = []; // array of objects { name, times: [ { segment, lane, time } ] }

function multiplayer_loadGhosts(ghostList) {
    // Loads ghost data for this race
    ghostRacers = ghostList.slice(); // clone
}

function multiplayer_recordGhost(playerState, raceData) {
    // Save player's own ghost data for future races
    ghostRacers.push({ name: playerState.alias, times: raceData.ghost });
}

function multiplayer_compareGhosts(currentRace, callback) {
    // Compares player progress vs. each ghost racer, for HUD/splits/etc
    if (!ghostRacers || ghostRacers.length === 0) return false;
    var playerTime = currentRace.timeMs;
    var results = [];
    for (var i = 0; i < ghostRacers.length; i++) {
        var ghost = ghostRacers[i];
        if (!ghost.times || ghost.times.length === 0) continue;
        var ghostFinal = ghost.times[ghost.times.length - 1];
        results.push({
            name: ghost.name,
            time: ghostFinal.time, // assuming ghost stores timeMs
            ahead: playerTime < ghostFinal.time
        });
    }
    if (callback) callback(results);
    return results;
}

// --- Leaderboards ---
var weeklyLeaderboard = []; // array { name, bestTime, date }
var globalLeaderboards = {}; // { trackId: [ { name, time, date } ] }

function multiplayer_updateLeaderboard(trackId, playerAlias, timeMs) {
    if (!globalLeaderboards[trackId]) globalLeaderboards[trackId] = [];
    globalLeaderboards[trackId].push({ name: playerAlias, time: timeMs, date: Date.now() });
    globalLeaderboards[trackId].sort(function(a, b) { return a.time - b.time; });
    // Trim to top ten
    globalLeaderboards[trackId] = globalLeaderboards[trackId].slice(0, 10);
}

function multiplayer_getLeaderboard(trackId) {
    return (globalLeaderboards[trackId] || []).map(function(e, idx) {
        return (idx + 1) + ") " + e.name + " - " + (e.time / 1000).toFixed(2) + "s";
    }).join("\n");
}

// --- Teams and Tournaments ---
var racingTeams = {}; // { teamName: [playerName1, ...] }
var activeTournament = { name: "", bracket: [] };

function multiplayer_joinTeam(playerName, teamName) {
    if (!racingTeams[teamName]) racingTeams[teamName] = [];
    if (racingTeams[teamName].indexOf(playerName) === -1) {
        racingTeams[teamName].push(playerName);
    }
}

function multiplayer_startWeeklyTournament(players) {
    activeTournament.name = "Weekly Showdown";
    activeTournament.bracket = players.slice();
    // Bracket seeding could go here!
}

function multiplayer_getTeams() {
    var out = [];
    for (var teamName in racingTeams)
        out.push(teamName + ": " + racingTeams[teamName].join(", "));
    return out.join("\n");
}

// --- Spectator and Social Features ---
function multiplayer_enableSpectatorMode(raceId) {
    // Placeholder: In real InterBBS, would load live race stream
}

function multiplayer_sendGiftPerkPoints(fromPlayer, toPlayer, points) {
    // Placeholder: Would update player states/records with gift
}

// --- API for UI/HUD ---
function multiplayer_getHUDString(trackId) {
    var lb = multiplayer_getLeaderboard(trackId);
    return "Leaderboard:\n" + lb;
}

/*
Usage:
- At race start: multiplayer_loadGhosts(retrievedGhosts)
- On race end: multiplayer_recordGhost(player, raceData)
- When player joins team: multiplayer_joinTeam(playerName, teamName)
- To update LB: multiplayer_updateLeaderboard(trackId, playerAlias, timeMs)
- For HUD: multiplayer_getHUDString(trackId)
*/
