// ==========================
// progression.js
// ==========================
// XP, levels, achievements, perks, unlocks

// ---- State ----
var achievementsData = [
    { id: "firstWin", name: "First Victory", desc: "Complete your first race!", reward: 50 },
    { id: "perfectRun", name: "Perfect Drive", desc: "Win with 0 damage", reward: 100 },
    { id: "speedDemon", name: "Speed Demon", desc: "Finish a track fast!", reward: 150 },
    { id: "sharpshooter", name: "Sharpshooter", desc: "Fire 50 shots", reward: 75 },
    { id: "survivor", name: "Survivor", desc: "Complete a race with critical damage", reward: 100 },
    { id: "levelTen", name: "Veteran Racer", desc: "Reach level 10", reward: 200 },
    { id: "allTracksUnlocked", name: "Track Master", desc: "Unlock all tracks", reward: 250 }
];

var tier1Perks = [
    { id: "reinforcedTires", name: "Reinforced Tires", max: 3, desc: "+10 max damage per level" },
    { id: "turboBoost", name: "Turbo Boost", max: 3, desc: "+15% boost per level" },
    { id: "quickRepair", name: "Quick Repair", max: 3, desc: "Heals damage during race" },
    { id: "luckyPass", name: "Lucky Pass", max: 3, desc: "+5 pts per car passed" },
    { id: "steadyHands", name: "Steady Hands", max: 3, desc: "Smoother steering control" },
    { id: "weaponUpgrade", name: "Weapon Upgrade", max: 3, desc: "+5 ammo per level" }
];

var tier2Perks = [
    { id: "nitroX", name: "NitroX", desc: "Super boost (unlocked at high level)" },
    { id: "bulletShield", name: "Bullet Shield", desc: "Blocks damage" },
    { id: "ultraMagnet", name: "Ultra Magnet", desc: "Extended magnet effect" }
];

var unlockablesData = {
    paintJobs: ["Default", "Flames", "Chrome", "Tiger", "Rainbow"],
    hornSounds: ["Beep", "Honk", "Synth", "Truck", "Laser"],
    trailEffects: ["None", "Sparks", "Flames", "Ghost", "Rainbow"],
    decals: ["None", "Tiger", "Skull", "Lightning", "Badge"],
    cars: ["Blue Racer", "Red Fury", "Green Machine", "ASCII Classic"]
};

// ---- Progression and Perks ----
function progression_getXPForLevel(level) {
    return Math.floor(100 * Math.pow(1.5, level - 1));
}

function progression_awardXP(player, xp) {
    player.xp += xp;
    var levelups = 0;
    while (player.xp >= progression_getXPForLevel(player.level)) {
        player.xp -= progression_getXPForLevel(player.level);
        player.level++;
        player.perkPoints = (player.perkPoints || 0) + 1;
        levelups++;
    }
    return levelups;
}

// ---- Achievements ----
function progression_checkAchievements(player, result, track) {
    var newlyEarned = [];
    for (var i = 0; i < achievementsData.length; i++) {
        var ach = achievementsData[i];
        if (player.achievements && player.achievements[ach.id]) continue;
        var earned = false;

        // Achievement logic
        if (ach.id === "firstWin" && result.completed) earned = true;
        if (ach.id === "perfectRun" && result.completed && result.tireDamage === 0) earned = true;
        if (ach.id === "speedDemon" && result.completed && result.timeMs < (track.length * 800)) earned = true;
        if (ach.id === "sharpshooter" && player.totalShotsFired >= 50) earned = true;
        if (ach.id === "survivor" && result.completed && result.tireDamage >= (50 + (player.perks.reinforcedTires || 0)*10 - 5)) earned = true;
        if (ach.id === "levelTen" && player.level >= 10) earned = true;
        if (ach.id === "allTracksUnlocked" && player.unlockedTracks && player.unlockedTracks.length >= (track.allTracksCount || 4)) earned = true;

        if (earned) {
            player.achievements[ach.id] = true;
            newlyEarned.push({ name: ach.name, desc: ach.desc, reward: ach.reward });
            player.xp += ach.reward;
        }
    }
    return newlyEarned;
}

// ---- Unlockables ----
function progression_unlockItem(player, type, itemIndex) {
    var list = unlockablesData[type];
    if (!list) return false;
    var value = list[itemIndex];
    if (!value) return false;
    if (!player.unlocks) player.unlocks = {};
    if (!player.unlocks[type]) player.unlocks[type] = [];
    if (player.unlocks[type].indexOf(value) === -1) {
        player.unlocks[type].push(value);
        return true;
    }
    return false;
}

// ---- Perks ----
function progression_upgradePerk(player, perkId) {
    for (var i = 0; i < tier1Perks.length; i++) {
        if (tier1Perks[i].id === perkId) {
            var cur = player.perks[perkId] || 0;
            if (cur < tier1Perks[i].max) {
                player.perks[perkId] = cur + 1;
                player.perkPoints = Math.max(0, player.perkPoints - 1);
                return true;
            }
        }
    }
    return false;
}

// ---- HUD/Display ----
function progression_getHUDString(player) {
    return "Lvl: " + player.level + " XP: " + player.xp + "/" + progression_getXPForLevel(player.level)
        + " | Perk pts: " + (player.perkPoints || 0);
}

// ---- Exported API ----
/*
Usage:
- On race finish: progression_awardXP(player, xpAmount)
- To check for new achievements: progression_checkAchievements(player, raceResult, track)
- To display: progression_getHUDString(player)
- To upgrade perks: progression_upgradePerk(player, perkId)
- To unlock items: progression_unlockItem(player, "paintJobs", 2)
*/
