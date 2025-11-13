// ==========================
// trackfeatures.js
// ==========================
// Handles track environmental features and obstacle logic.

// --- State ---
var trackEnvironments = [
    { type: "Desert Highway", hazards: ["sand", "rocks"], special: ["jump", "ramp"] },
    { type: "Mountain Pass", hazards: ["icePatch", "fallingRock"], special: ["chicane"] },
    { type: "City Streets", hazards: ["debris", "splitPath"], special: ["shortcut"] },
    { type: "Space Station", hazards: ["movingObstacle", "electricBarrier"], special: ["teleport"] },
    { type: "Underground Tunnel", hazards: ["puddle", "fallingDebris"], special: ["shortcut"] }
];

// Track state
var currentTrackType = null;
var trackHazards = []; // { type, seg, lane, effect }
var trackSpecials = []; // { type, seg, lane, effect }

// --- Environment Setup ---
function trackfeatures_loadTrack(type) {
    // Set track type/environment and clear state
    currentTrackType = type;
    trackHazards = [];
    trackSpecials = [];
    var env = null;
    for (var i = 0; i < trackEnvironments.length; i++) {
        if (trackEnvironments[i].type === type) {
            env = trackEnvironments[i];
            break;
        }
    }
    if (!env) env = trackEnvironments[0];

    // Place 5-8 hazards, 2-5 specials
    for (var i = 0; i < 6; i++) {
        trackHazards.push(spawnRandomHazard(env.hazards, i * 15 + 3, i % 3));
    }
    for (var j = 0; j < 3; j++) {
        trackSpecials.push(spawnRandomSpecial(env.special, j * 30 + 7, j % 2));
    }
}

function spawnRandomHazard(hazardList, seg, lane) {
    var type = hazardList[Math.floor(Math.random() * hazardList.length)];
    return { type: type, seg: seg, lane: lane, effect: hazardEffect(type) };
}

function spawnRandomSpecial(specialList, seg, lane) {
    var type = specialList[Math.floor(Math.random() * specialList.length)];
    return { type: type, seg: seg, lane: lane, effect: specialEffect(type) };
}

// --- Hazard Effects Logic ---
function hazardEffect(type) {
    if (type === "sand")           return { slow: 0.88, damage: 1 };
    if (type === "rocks")          return { slow: 0.8, damage: 2 };
    if (type === "icePatch")       return { slip: true, damage: 3 };
    if (type === "fallingRock")    return { damage: 4 };
    if (type === "debris")         return { damage: 2 };
    if (type === "puddle")         return { slow: 0.9 };
    if (type === "fallingDebris")  return { damage: 3 };
    if (type === "movingObstacle") return { damage: 2, block: true };
    if (type === "electricBarrier")return { damage: 2, zap: true };
    // Default
    return {};
}

function specialEffect(type) {
    if (type === "jump")      return { boost: true };
    if (type === "ramp")      return { boost: true, risk: 1 };
    if (type === "chicane")   return { combo: true };
    if (type === "splitPath") return { choice: true };
    if (type === "shortcut")  return { shortcut: true, risk: 2 };
    if (type === "teleport")  return { skip: 10 }; // skips segments
    // Default
    return {};
}

// --- Game Loop Integration ---
function trackfeatures_checkHazardCollision(segment, lane, gameState) {
    for (var i = 0; i < trackHazards.length; i++) {
        var h = trackHazards[i];
        if (Math.abs(h.seg - segment) < 1 && lane === h.lane) {
            // Apply hazard effect to gameState:
            if (h.effect.slow)         gameState.speed *= h.effect.slow;
            if (h.effect.damage)       gameState.tireDamage = (gameState.tireDamage || 0) + h.effect.damage;
            if (h.effect.slip && Math.random() < 0.11) gameState.speed *= 0.7;
            if (h.effect.block)        gameState.stopped = true;
            if (h.effect.zap)          gameState.zapped = true;
        }
    }
}

function trackfeatures_checkSpecialCollision(segment, lane, gameState) {
    for (var i = 0; i < trackSpecials.length; i++) {
        var s = trackSpecials[i];
        if (Math.abs(s.seg - segment) < 1 && lane === s.lane) {
            // Apply special effect (score, boost, shortcut, combo, etc.)
            if (s.effect.boost)        gameState.speed = Math.min(gameState.speed * 1.15, gameState.maxSpeed || 1);
            if (s.effect.risk && Math.random() < (0.18 * s.effect.risk)) gameState.tireDamage++;
            if (s.effect.combo)        gameState.comboHits = (gameState.comboHits || 0) + 1;
            if (s.effect.shortcut && Math.random() < 0.8)  gameState.segment += 4;
            if (s.effect.skip)         gameState.segment += s.effect.skip;
        }
    }
}

function trackfeatures_getHUDString() {
    var hazardsList = [];
    for (var i = 0; i < trackHazards.length; i++) {
        hazardsList.push(trackHazards[i].type);
    }
    var specialsList = [];
    for (var i = 0; i < trackSpecials.length; i++) {
        specialsList.push(trackSpecials[i].type);
    }
    return "Track: " + (currentTrackType || "Unknown") +
        " | Hazards: " + hazardsList.join(", ") +
        " | Specials: " + specialsList.join(", ");
}

/* Usage:
- At race start: trackfeatures_loadTrack(track.type)
- On movement/frame: trackfeatures_checkHazardCollision(segment, lane, gameState)
- On movement/frame: trackfeatures_checkSpecialCollision(segment, lane, gameState)
- For HUD display: trackfeatures_getHUDString()
*/