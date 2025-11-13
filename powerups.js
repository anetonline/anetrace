// ==========================
// powerups.js
// Implements power-up logic: spawning, activation, effects, inventory, cooldowns.
// ==========================

var availablePowerUps = [
    { type: "oilSlick", key: "O", label: "Oil Slick", cooldown: 5000 },
    { type: "shield", key: "E", label: "Shield", cooldown: 15000, duration: 5000 },
    { type: "magnet", key: "M", label: "Magnet", cooldown: 20000, duration: 7000 },
    { type: "repairKit", key: "R", label: "Repair Kit", cooldown: 0 },
    { type: "speedBoostPad", key: "B", label: "Speed Boost", cooldown: 500 }
];

// State for *this* race/player
var playerPowerUpInventory = {
    oilSlick: 0,
    shield: 0,
    magnet: 0,
    repairKit: 0,
    speedBoostPad: 0
};

var powerUpStatus = {
    shieldActive: false,
    shieldUntil: 0,
    magnetActive: false,
    magnetUntil: 0,
    lastActivated: {} // {type: timestamp}
};

// Track-placed power-ups (pads/items)
var trackPowerUps = []; // { type, seg, lane, collected }

function powerups_spawnAll(trackLen, lanes) {
    // Place random pads/items on track
    trackPowerUps = [];
    var types = ["oilSlick", "shield", "magnet", "repairKit", "speedBoostPad"];
    for (var i = 0; i < Math.max(6, Math.floor(trackLen / 12)); i++) {
        var seg = Math.floor(Math.random() * trackLen);
        var lane = Math.floor(Math.random() * lanes);
        var type = types[Math.floor(Math.random() * types.length)];
        trackPowerUps.push({
            type: type,
            seg: seg,
            lane: lane,
            collected: false
        });
    }
}

// Collect a power-up at player's current position
function powerups_collect(segment, lane) {
    for (var i = 0; i < trackPowerUps.length; i++) {
        var pu = trackPowerUps[i];
        if (!pu.collected && Math.abs(pu.seg - segment) < 1 && lane === pu.lane) {
            pu.collected = true;
            if (playerPowerUpInventory[pu.type] !== undefined) {
                playerPowerUpInventory[pu.type]++;
            }
            // Optionally auto-activate on pickup
        }
    }
}

function powerups_canActivate(type) {
    var now = Date.now();
    var entry = null;
    for (var i = 0; i < availablePowerUps.length; i++) {
        if (availablePowerUps[i].type === type) {
            entry = availablePowerUps[i];
            break;
        }
    }
    if (!entry) return false;
    if (playerPowerUpInventory[type] <= 0) return false;
    if (powerUpStatus.lastActivated[type] && (now - powerUpStatus.lastActivated[type]) < entry.cooldown)
        return false;
    return true;
}

// Activate a power-up if available/not cooling down
function powerups_activate(type, segment, lane) {
    if (!powerups_canActivate(type)) return false;
    var entry = null;
    for (var i = 0; i < availablePowerUps.length; i++) {
        if (availablePowerUps[i].type === type) {
            entry = availablePowerUps[i];
            break;
        }
    }
    var now = Date.now();
    playerPowerUpInventory[type]--;
    powerUpStatus.lastActivated[type] = now;

    if (type === "oilSlick") {
        // Return hazard to be placed on track behind player
        return { type: "oilSlick", seg: segment - 1, lane: lane };
    }
    if (type === "shield") {
        powerUpStatus.shieldActive = true;
        powerUpStatus.shieldUntil = now + entry.duration;
    }
    if (type === "magnet") {
        powerUpStatus.magnetActive = true;
        powerUpStatus.magnetUntil = now + entry.duration;
    }
    if (type === "repairKit") {
        // Heal 20 damage (game loop must handle)
        return { repair: 20 };
    }
    if (type === "speedBoostPad") {
        // Immediate boost
        return { boost: true };
    }
    return true;
}

// Call every frame/update to disable magnet/shield as needed
function powerups_update() {
    var now = Date.now();
    if (powerUpStatus.shieldActive && now > powerUpStatus.shieldUntil)
        powerUpStatus.shieldActive = false;
    if (powerUpStatus.magnetActive && now > powerUpStatus.magnetUntil)
        powerUpStatus.magnetActive = false;
}

// Magnet logic: auto-collect any pickups within 2 segments/1 lane
function powerups_magnetCollect(segment, lane) {
    if (!powerUpStatus.magnetActive) return;
    for (var i = 0; i < trackPowerUps.length; i++) {
        var pu = trackPowerUps[i];
        if (!pu.collected && Math.abs(pu.seg - segment) < 2 && Math.abs(pu.lane - lane) < 1) {
            pu.collected = true;
            if (playerPowerUpInventory[pu.type] !== undefined) {
                playerPowerUpInventory[pu.type]++;
            }
        }
    }
}

// Get current inventory and status for HUD display
function powerups_getHUDStatus() {
    var inv = {};
    for (var k in playerPowerUpInventory) {
        if (playerPowerUpInventory.hasOwnProperty(k)) {
            inv[k] = playerPowerUpInventory[k];
        }
    }
    return {
        inventory: inv,
        shield: powerUpStatus.shieldActive,
        magnet: powerUpStatus.magnetActive
    };
}

/*
Usage in your game loop:
- call powerups_spawnAll(track.length, lanes) at race start
- call powerups_collect(segment, lane) every movement update for pickups
- call powerups_activate('shield', segment, lane) when player presses "E"
- call powerups_update() every tick (frame) for cooldown/state
- call powerups_magnetCollect(segment, lane) for magnet effect
- display inventory and status via powerups_getHUDStatus()
*/