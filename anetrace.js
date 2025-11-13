/*
  A-Net Racing (anetrace.js)
  Version 1.5 will use json services for scores/InterBBS play
  Version 1.0 - 2025-11-01
*/

load("sbbsdefs.js");
load("frame.js");
load("gameplay_mechanics.js");
load("powerups.js");
load("weather.js");
load("progression.js");
load("trackfeatures.js");
load("multiplayer.js");
load("economy.js");
load("qol.js");
load("ai.js");

// Force CP437 mode
try {
    if (typeof console !== "undefined") {
        if (typeof console.charset === "string") console.charset = "CP437";
    }
} catch(e) {}

/* ---------- Basic helpers ---------- */
function tryCall(fn){ try{ return fn(); }catch(e){return undefined;} }
function repeatChar(ch,n){ var s=""; for(var i=0;i<n;i++) s+=ch; return s; }
function clamp(v,a,b){ return Math.max(a,Math.min(b,v)); }
function pad(n){ return (n<10 ? "0"+n : ""+n); }

// Sound effects helper
function playSound(type) {
    try {
        switch(type) {
            case "shoot":
                console.beep(800, 50);  // High pitch, short
                break;
            case "hit":
                console.beep(400, 100); // Medium pitch, medium
                break;
            case "ammo":
                console.beep(1000, 80); // Very high, short
                console.beep(1200, 80); // Double beep
                break;
            case "crash":
                console.beep(200, 200); // Low pitch, long
                break;
            case "boost":
                console.beep(600, 30);
                console.beep(800, 30);
                console.beep(1000, 30); // Rising beeps
                break;
            case "pass":
                console.beep(900, 60); // Success sound
                break;
            case "levelup":
                console.beep(600, 100);
                console.beep(800, 100);
                console.beep(1000, 100);
                console.beep(1200, 200); // Victory fanfare
                break;
            case "achievement":
                console.beep(1200, 100);
                console.beep(1400, 100);
                console.beep(1600, 150); // Special achievement sound
                break;
        }
    } catch(e) {
        // Silently fail if beep not supported
    }
}

/* ---------- Paths ---------- */
var BASE_DIR = (typeof js !== "undefined" && js.exec_dir) ? js.exec_dir : ".\\";
if(BASE_DIR.slice(-1) !== "\\" && BASE_DIR.slice(-1) !== "/") BASE_DIR += "\\";
var DATA_DIR = BASE_DIR + "anetrace_data\\";
var PLAYERS_DIR = DATA_DIR + "players\\";
var GHOSTS_DIR = DATA_DIR + "ghosts\\";
var TRACKS_DIR = DATA_DIR + "tracks\\";
var LEADERBOARDS_DIR = DATA_DIR + "leaderboards\\";

function ensureDirs(){
    var dirs=[DATA_DIR, PLAYERS_DIR, GHOSTS_DIR, TRACKS_DIR, LEADERBOARDS_DIR];
    for(var i=0;i<dirs.length;i++){ try{ if(!file_exists(dirs[i])) mkdir(dirs[i]); }catch(e){} }
}

/* ---------- JSON helpers ---------- */
function readJsonFile(fp){ 
    try{ 
        if(!file_exists(fp)) return null; 
        var f=new File(fp); 
        if(!f.open("r")) return null; 
        var raw=f.readAll().join(""); 
        f.close(); 
        return JSON.parse(raw);
    }catch(e){return null;} 
}

function writeJsonFile(fp,obj){ 
    try{ 
        var f=new File(fp); 
        if(!f.open("w")) return false; 
        f.write(JSON.stringify(obj,null,2)); 
        f.close(); 
        return true;
    }catch(e){return false;} 
}

/* ---------- ANSI file loader (UPDATED) ---------- */
function loadAnsiLines(fp){
    try{
        if(!file_exists(fp)) return null;
        var f = new File(fp);
        if(!f.open("r")) return null;
        var lines = [];
        var line;
        while((line = f.readln()) !== null){
            // Convert to string and remove trailing newlines but keep ANSI codes
            var cleanLine = String(line);
            cleanLine = cleanLine.replace(/[\r\n]+$/, '');
            lines.push(cleanLine);
        }
        f.close();
        if(!lines.length || !lines.join("").replace(/\s/g,"")) return null;
        return lines;
    }catch(e){ return null; }
}

function getCarAnsi(filename){
    var candidates = [
        BASE_DIR + filename,
        BASE_DIR + "art\\" + filename,
        BASE_DIR + "..\\art\\" + filename
    ];
    for(var i=0;i<candidates.length;i++){
        var p = candidates[i];
        if(!file_exists(p)) continue;
        
        try{
            var f = new File(p);
            if(!f.open("r")) continue;
            
            var lines = [];
            var line;
            while((line = f.readln()) !== null){
                // Convert any CP437 extended chars properly
                var cleanLine = String(line);
                // Remove trailing whitespace but keep ANSI codes
                cleanLine = cleanLine.replace(/[\r\n]+$/, '');
                lines.push(cleanLine);
            }
            f.close();
            
            if(lines.length > 0) return lines;
        }catch(e){
            continue;
        }
    }
    return null;
}

function measureAnsiWidth(lines){
    if(!lines || !lines.length) return 0;
    var max = 0;
    for(var i=0; i<lines.length; i++){
        var line = lines[i] || "";
        var width = 0;
        for(var j=0; j<line.length; j++){
            var ch = line.charAt(j);
            if(ch === '\x1b'){
                while(j < line.length){
                    j++;
                    var code = line.charCodeAt(j);
                    if(code >= 64 && code <= 126) break;
                }
            } else if(ch !== '\x01'){
                width++;
            }
        }
        if(width > max) max = width;
    }
    return max;
}

/* ---------- Race helpers ---------- */
var service = null;
try{ service = require('./service.js'); }catch(e){ service = null; }

var race = {
    formatTime: function(ms){
        if(ms===undefined) return "";
        var s = Math.floor(ms/1000), mm=Math.floor(s/60), ss=s%60, rem=ms%1000;
        return pad(mm) + ":" + pad(ss) + "." + pad(Math.floor(rem/10));
    },
    sampleTrack: function(id,name,lenSec,lanes,obs){ 
        var segs = Math.max(20, Math.round((lenSec/60)*120)); 
        return {id:id,name:name,length:segs,lanes:lanes,obstacles:obs||[]}; 
    }
};

/* ---------- XP and Level System ---------- */
function getXPForLevel(level) {
    return Math.floor(100 * Math.pow(1.5, level - 1));
}

function calculateXPGain(result, track, pdata) {
    var xp = 0;
    
    if(result.completed) {
        xp += 50;
    } else {
        xp += 20;
    }
    
    var timeBonus = Math.max(0, Math.floor((track.length * 1000 - result.timeMs) / 1000));
    xp += timeBonus;
    
    xp += result.carsPassed * 5;
    
    var damagePenalty = result.tireDamage * 2;
    xp = Math.max(10, xp - damagePenalty);
    
    xp = Math.floor(xp * (1 + (track.difficulty || 0)));
    
    return xp;
}

function awardXP(pdata, xp) {
    pdata.xp += xp;
    var levelsGained = 0;
    
    while(pdata.xp >= getXPForLevel(pdata.level)) {
        pdata.xp -= getXPForLevel(pdata.level);
        pdata.level++;
        levelsGained++;
        pdata.perkPoints += 1;
    }
    
    return levelsGained;
}

/* ---------- Achievement System ---------- */
function checkAchievements(pdata, result, track) {
    var newAchievements = [];
    
    // First Win
    if(!pdata.achievements.firstWin && result.completed) {
        pdata.achievements.firstWin = true;
        newAchievements.push({
            name: "First Victory",
            desc: "Complete your first race!",
            reward: 50
        });
    }
    
    // Perfect Run
    if(!pdata.achievements.perfectRun && result.completed && result.tireDamage === 0) {
        pdata.achievements.perfectRun = true;
        newAchievements.push({
            name: "Perfect Drive",
            desc: "Complete a race with zero damage!",
            reward: 100
        });
    }
    
    // Speed Demon - complete any track in record time
    var targetTime = track.length * 800; // Target: 800ms per segment
    if(!pdata.achievements.speedDemon && result.completed && result.timeMs < targetTime) {
        pdata.achievements.speedDemon = true;
        newAchievements.push({
            name: "Speed Demon",
            desc: "Complete a track in record time!",
            reward: 150
        });
    }
    
    // Sharpshooter
    if(!pdata.achievements.sharpshooter && pdata.totalShotsFired >= 50) {
        pdata.achievements.sharpshooter = true;
        newAchievements.push({
            name: "Sharpshooter",
            desc: "Fire 50 shots across all races!",
            reward: 75
        });
    }
    
    // Survivor - finish with critical damage
    var maxDamage = 50 + ((pdata.perks.reinforcedTires || 0) * 10);
    if(!pdata.achievements.survivor && result.completed && result.tireDamage >= (maxDamage - 5)) {
        pdata.achievements.survivor = true;
        newAchievements.push({
            name: "Survivor",
            desc: "Complete a race barely alive!",
            reward: 100
        });
    }
    
    // Level 10
    if(!pdata.achievements.levelTen && pdata.level >= 10) {
        pdata.achievements.levelTen = true;
        newAchievements.push({
            name: "Veteran Racer",
            desc: "Reach level 10!",
            reward: 200
        });
    }
    
    // All Tracks Unlocked
    var allTracks = loadTracks();
    if(!pdata.achievements.allTracksUnlocked && pdata.unlockedTracks.length >= allTracks.length) {
        pdata.achievements.allTracksUnlocked = true;
        newAchievements.push({
            name: "Track Master",
            desc: "Unlock all tracks!",
            reward: 250
        });
    }
    
    return newAchievements;
}

function showAchievements(achievements, pdata) {
    if(achievements.length === 0) return;
    
    console.print("\r\n\x1b[1;35m");
    console.print("========================================\r\n");
    console.print("      ACHIEVEMENT UNLOCKED!             \r\n");
    console.print("========================================\x1b[0m\r\n");
    
    for(var i = 0; i < achievements.length; i++) {
        var ach = achievements[i];
        playSound("achievement");
        console.print("\r\n\x1b[1;33m*** " + ach.name + " ***\x1b[0m\r\n");
        console.print("\x1b[1;37m" + ach.desc + "\x1b[0m\r\n");
        console.print("\x1b[1;32mReward: +" + ach.reward + " XP\x1b[0m\r\n");
        
        pdata.xp += ach.reward;
        mswait(1500);
    }
    
    console.print("\r\n\x1b[1;35m========================================\x1b[0m\r\n");
}

/* ---------- Daily Challenge System ---------- */
function getDailyChallenge() {
    var today = new Date();
    var dateKey = today.getFullYear() + "-" + pad(today.getMonth() + 1) + "-" + pad(today.getDate());
    
    // Simple seed based on date
    var seed = 0;
    for(var i = 0; i < dateKey.length; i++) {
        seed += dateKey.charCodeAt(i);
    }
    
    var rng = function() {
        seed = (seed * 9301 + 49297) % 233280;
        return seed / 233280;
    };
    
    var allTracks = loadTracks();
    if(!allTracks || allTracks.length === 0) return null;
    
    var trackIdx = Math.floor(rng() * allTracks.length);
    var track = allTracks[trackIdx];
    
    var challengeTypes = [
        { id: "perfect_run", name: "Perfect Run", desc: "Complete with 0 damage", reward: 150, icon: "✓" },
        { id: "speed_run", name: "Speed Demon", desc: "Finish under target time", reward: 200, icon: "⚡" },
        { id: "no_boost", name: "No Boost", desc: "Complete without using boost", reward: 175, icon: "∅" },
        { id: "sharpshooter", name: "Sharpshooter", desc: "Hit 10+ targets", reward: 125, icon: "◎" },
        { id: "pass_master", name: "Pass Master", desc: "Pass 15+ cars", reward: 150, icon: "»" }
    ];
    
    var challengeIdx = Math.floor(rng() * challengeTypes.length);
    var challenge = challengeTypes[challengeIdx];
    
    return {
        date: dateKey,
        track: track,
        challenge: challenge,
        targetTime: track.length * 700 // For speed_run challenge
    };
}

function checkDailyChallenge(pdata, result, track, challenge) {
    if(!challenge) return false;
    
    // Check if already completed today
    if(pdata.dailyChallenge && pdata.dailyChallenge.date === challenge.date && pdata.dailyChallenge.completed) {
        return false;
    }
    
    if(track.id !== challenge.track.id) return false;
    if(!result.completed) return false;
    
    var completed = false;
    
    switch(challenge.challenge.id) {
        case "perfect_run":
            completed = (result.tireDamage === 0);
            break;
        case "speed_run":
            completed = (result.timeMs < challenge.targetTime);
            break;
        case "no_boost":
            completed = (result.boostUsed === false || result.boostUsed === 0);
            break;
        case "sharpshooter":
            completed = (result.hits >= 10);
            break;
        case "pass_master":
            completed = (result.carsPassed >= 15);
            break;
    }
    
    if(completed) {
        pdata.dailyChallenge = {
            date: challenge.date,
            completed: true
        };
        pdata.xp += challenge.challenge.reward;
        
        console.print("\r\n\x1b[1;35m╔════════════════════════════════════╗\x1b[0m\r\n");
        console.print("\x1b[1;35m║   DAILY CHALLENGE COMPLETE!        ║\x1b[0m\r\n");
        console.print("\x1b[1;35m╚════════════════════════════════════╝\x1b[0m\r\n");
        console.print("\x1b[1;33m" + challenge.challenge.icon + " " + challenge.challenge.name + "\x1b[0m\r\n");
        console.print("\x1b[1;32m+ Bonus: " + challenge.challenge.reward + " XP\x1b[0m\r\n\r\n");
        playSound("achievement");
        mswait(2000);
        
        return true;
    }
    
    return false;
}

function showDailyChallenge() {
    var challenge = getDailyChallenge();
    if(!challenge) {
        console.print("\x1b[1;31mNo daily challenge available!\x1b[0m\r\n");
        return;
    }
    
    console.clear();
    console.print("\x1b[1;35m╔════════════════════════════════════╗\x1b[0m\r\n");
    console.print("\x1b[1;35m║       DAILY CHALLENGE              ║\x1b[0m\r\n");
    console.print("\x1b[1;35m╚════════════════════════════════════╝\x1b[0m\r\n\r\n");
    
    console.print("\x1b[1;37mTrack: \x1b[1;36m" + challenge.track.name + "\x1b[0m\r\n");
    console.print("\x1b[1;37mChallenge: \x1b[1;33m" + challenge.challenge.name + "\x1b[0m\r\n");
    console.print("\x1b[1;37mObjective: \x1b[0;37m" + challenge.challenge.desc + "\x1b[0m\r\n");
    console.print("\x1b[1;37mReward: \x1b[1;32m" + challenge.challenge.reward + " XP\x1b[0m\r\n\r\n");
    
    if(challenge.challenge.id === "speed_run") {
        console.print("\x1b[1;30mTarget Time: " + race.formatTime(challenge.targetTime) + "\x1b[0m\r\n\r\n");
    }
    
    console.print("\x1b[1;36mPress any key to continue...\x1b[0m\r\n");
    console.getkey();
}

// Main Game Loop & Draw Function

function drawFrame() {
    // Render: player, AI, ghosts, HUD (weather/combo/power-ups/lap/leaderboard)
    // Render: track hazards, special effects, unlockables
}

function raceFrameUpdate(gameState) {
    // Apply weather effects
    weather_applyEffects(gameState);

    // Power-up status update (for cooldowns, shield/magnet/etc.)
    powerups_update();

    // Magnet effect will auto-collect power-ups/pickups in proximity
    powerups_magnetCollect(gameState.segment, gameState.lane);

    // Check for hazard collisions (track content, obstacles)
    trackfeatures_checkHazardCollision(gameState.segment, gameState.lane, gameState);

    // Check for special/bonus features on track
    trackfeatures_checkSpecialCollision(gameState.segment, gameState.lane, gameState);

    // Activate AI opponent behavior
    var aiBehavior = ai_getOpponentBehavior(gameState.segment);
    // Apply as needed to opponent car(s), e.g., adjust AI speed, block, risk, etc.

    // Multiplayer: compare ghosts/HUD splits (optional in race)
    // multiplayer_compareGhosts(currentRace, callback);

    // Economy: earn/spend bucks for feats, pickups, contracts, etc.
    // economy_earn(amt), economy_spend(amt), etc.

    // QOL: handle pause, replay, analytics triggers
}

// Updated control instructions for all new keys/features (not shown here)


/* ---------- Race using Synchronet Frame.js ---------- */
function startRace(track, pdata, carFileName){
    // Set up track and environmental features
    trackfeatures_loadTrack(track.type);

    // Set weather (by track.id for consistency)
    weather_setWeather(track.id);

    // Spawn all power-ups for this track
    powerups_spawnAll(track.length, track.lanes);

    // Set up AI profile for opponent(s)
    ai_setupProfile("random"); // Or "aggressive", "boss", etc.

    // Prepare multiplayer ghost racers (if any exist)
    multiplayer_loadGhosts([]); // You'd fetch ghost data from files/net, etc.

    // Reset QOL pause menu state/settings
    qol_setDifficulty("Normal");
    qol_setColorblindMode(false);

    // Economy: award daily login bonus if appropriate
    economy_awardDailyLoginBonus(pdata);
    var raceSeed = Date.now() + (pdata.userNumber * 1000) + Math.floor(Math.random() * 10000);
    var trackLayout = generateTrackLayout(track.length, raceSeed);
    
    // Generate smart obstacles based on track layout
    var obstacleCount = Math.floor(track.length / 8); // One obstacle per 8 segments
    track.obstacles = generateObstacles(trackLayout, lanes, obstacleCount);
    
    console.clear();
    console.print("\x1b[1;36m===========================================================================\r\n");
    console.print("\x1b[1;33m  RACE START: \x1b[1;37m" + track.name + "\x1b[0m\r\n");
    console.print("\x1b[1;36m===========================================================================\x1b[0m\r\n\r\n");
    
    console.print("\x1b[1;35m--- CONTROLS ---\x1b[0m\r\n");
    console.print("\x1b[1;32m  A/D\x1b[0;37m = Steer  |  \x1b[1;33mSpace\x1b[0;37m = Boost  |  \x1b[1;31mW/F\x1b[0;37m = Shoot  |  \x1b[1;36mP\x1b[0;37m = Pause  |  \x1b[1;31mQ\x1b[0;37m = Quit\x1b[0m\r\n\r\n");
    
    console.print("\x1b[1;35m--- RACE TIPS ---\x1b[0m\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Curves will push your car! Steer to stay centered!\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Avoid obstacles, traffic, and other cars!\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Pass cars for bonus points!\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Shoot obstacles and traffic to clear the way!\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Pick up \x1b[1;33m[AMMO]\x1b[0;37m boxes to refill your weapon!\r\n\r\n");
    
    // Show track preview
    console.print("\x1b[1;35m--- TRACK PREVIEW ---\x1b[0m\r\n");
    var straightCount = 0, gentleCount = 0, sharpCount = 0, chicaneCount = 0;
    for(var tli = 0; tli < trackLayout.length; tli++) {
        var sec = trackLayout[tli];
        if(sec.type === "straight") straightCount++;
        else if(sec.type === "gentle") gentleCount++;
        else if(sec.type === "sharp") sharpCount++;
        else if(sec.type.indexOf("chicane") >= 0) chicaneCount++;
    }
    console.print("\x1b[1;37m  Straights: " + straightCount + " | Gentle: " + gentleCount + " | Sharp: " + sharpCount + " | Chicanes: " + Math.floor(chicaneCount/2) + "\x1b[0m\r\n\r\n");
    
    console.print("\x1b[1;33m");
    console.print("3\r\n"); 
    mswait(1000);
    console.print("2\r\n"); 
    mswait(1000);
    console.print("1\r\n"); 
    mswait(1000);
    console.print("\x1b[1;32mGO!\x1b[0m\r\n");
    mswait(1000);
    
    // Save console state
    var attr = console.attributes;
    var sys_status = bbs.sys_status;
    bbs.sys_status|=SS_MOFF;
    
    // Get screen dimensions safely
    var screenCols = (console.screen_columns > 0) ? console.screen_columns : 80;
    var screenRows = (console.screen_rows > 0) ? console.screen_rows : 24;
    
    // For 19x12 car
    var frameWidth = Math.min(80, screenCols);
    var frameHeight = Math.min(25, screenRows);
    
    // Calculate centering
    var frameX = Math.max(1, Math.floor((screenCols - frameWidth) / 2) + 1);
    var frameY = Math.max(1, Math.floor((screenRows - frameHeight) / 2) + 1);
    
    // Create main frame
    console.clear(LIGHTGRAY);
    var mainFrame = new Frame(
        frameX,
        frameY,
        frameWidth,
        frameHeight,
        BG_BLACK|WHITE
    );
    mainFrame.open();
    
    // Create header frame
    var headFrame = new Frame(
        mainFrame.x,
        mainFrame.y,
        frameWidth,
        1,
        BG_BLUE|WHITE,
        mainFrame
    );
    headFrame.open();
    
    // Create field frame (where road goes)
    var fieldHeight = frameHeight - 2;
    var fieldFrame = new Frame(
        mainFrame.x,
        mainFrame.y + 1,
        frameWidth,
        fieldHeight,
        BG_BLACK|WHITE,
        mainFrame
    );
    fieldFrame.open();
    
    // Create footer frame
    var footFrame = new Frame(
        mainFrame.x,
        mainFrame.y + frameHeight - 1,
        frameWidth,
        1,
        BG_BLUE|WHITE,
        mainFrame
    );
    footFrame.open();
    
    var lanes = track.lanes || 3;
    var laneTarget = Math.floor(lanes/2);
    var laneFloat = laneTarget;
    var segment = 0;
    var boost = 100;
    var start = Date.now();
    var ghost = [];
    var aborted = false;
    var worldOffset = 0;
    var speed = 0.25;      // Was 0.12, now ~2x faster (not 4x!)
    var maxSpeed = 0.65;   // Was 0.35, now ~2x faster
    var speedInc = 0.012;  // Was 0.006, now 2x faster acceleration
    var tireDamage = 0;
    var carsPassed = 0;
    var score = 0;
    var pauseTime = 0;
    var lastDamageType = "none";
    
    // WEAPON SYSTEM
    var ammoCapacity = 10;
    if(pdata.perks && pdata.perks.weaponUpgrade > 0) {
        ammoCapacity += pdata.perks.weaponUpgrade * 5;
    }
    var ammo = ammoCapacity;
    var shotsThisRace = 0;
    var shotsHit = 0;
    var boostUsedCount = 0;
    var ammoPacks = [];
    var shotsFired = [];
    
    // PERKS APPLIED
    var maxDamage = 50;
    if(pdata.perks && pdata.perks.reinforcedTires > 0) {
        maxDamage += pdata.perks.reinforcedTires * 10;
    }
    
    var boostPower = 1.0;
    if(pdata.perks && pdata.perks.turboBoost > 0) {
        boostPower += pdata.perks.turboBoost * 0.15;
    }
    
    var steeringSmooth = 0.4;
    if(pdata.perks && pdata.perks.steadyHands > 0) {
        steeringSmooth += pdata.perks.steadyHands * 0.05;
    }
    
    var passBonus = 10;
    if(pdata.perks && pdata.perks.luckyPass > 0) {
        passBonus += pdata.perks.luckyPass * 5;
    }
    
    var repairRate = 0;
    if(pdata.perks && pdata.perks.quickRepair > 0) {
        repairRate = pdata.perks.quickRepair;
    }
    var lastRepairTime = Date.now();
    
    // AI Traffic System
    var trafficCars = [];
    
    // Car types with different behaviors and better ASCII art
    var carTypes = [
        { 
            name: "SLOW", 
            char: "S", 
            speed: 0.10,    // Was 0.05, now 2x
            width: 5, 
            ascii: "[SLW]",
            near: [
                " ___ ",
                "[SLW]",
                " |=| "
            ],
            mid: "[SLW]",
            far: "s"
        },
        { 
            name: "NORMAL", 
            char: "C", 
            speed: 0.16,    // Was 0.08, now 2x
            width: 5, 
            ascii: "[CAR]",
            near: [
                " _=_ ",
                "[CAR]",
                " |_| "
            ],
            mid: "[CAR]",
            far: "c"
        },
        { 
            name: "FAST", 
            char: "F", 
            speed: 0.26,    // Was 0.13, now 2x
            width: 5, 
            ascii: "[FST]",
            near: [
                " >=> ",
                "[FST]",
                " |#| "
            ],
            mid: "[FST]",
            far: "f"
        },
        { 
            name: "TRUCK", 
            char: "T", 
            speed: 0.08,    // Was 0.04, now 2x
            width: 7, 
            ascii: "[TRUCK]",
            near: [
                " _____ ",
                "[TRUCK]",
                " |===| "
            ],
            mid: "[TRUCK]",
            far: "T"
        },
        { 
            name: "SPORTS", 
            char: "R", 
            speed: 0.30,    // Was 0.15, now 2x
            width: 5, 
            ascii: "[RCR]",
            near: [
                " /=\\ ",
                "[RCR]",
                " \\#/ "
            ],
            mid: "[RCR]",
            far: "r"
        }
    ];
    
    // Spawn initial traffic
    function spawnTraffic() {
        if(Math.random() > 0.03) return;
        
        var typeIdx = Math.floor(Math.random() * carTypes.length);
        var type = carTypes[typeIdx];
        var lane = Math.floor(Math.random() * lanes);
        var spawnSeg = segment + 20 + Math.random() * 10;
        
        trafficCars.push({
            segment: spawnSeg,
            lane: lane,
            type: type,
            passed: false
        });
    }
    
    // Spawn ammo packs
    function spawnAmmoPack() {
        if(Math.random() > 0.05) return;
        
        var lane = Math.floor(Math.random() * lanes);
        var spawnSeg = segment + 15 + Math.random() * 10;
        
        ammoPacks.push({
            segment: spawnSeg,
            lane: lane,
            collected: false
        });
    }

    // Generate smart obstacle placement based on track layout
    function generateObstacles(layout, lanes, count) {
        var obstacles = [];
        var seed = Date.now();
        
        var rng = function() {
            seed = (seed * 9301 + 49297) % 233280;
            return seed / 233280;
        };
        
        for(var i = 0; i < count; i++) {
            // Pick a section
            var sectionIdx = Math.floor(rng() * layout.length);
            var section = layout[sectionIdx];
            
            // Place obstacles mostly in curves (more challenging)
            if(section.type === "straight" && rng() > 0.3) {
                continue; // 70% chance to skip straights
            }
            
            var segmentInSection = Math.floor(rng() * section.length);
            var segment = section.start + segmentInSection;
            var lane = Math.floor(rng() * lanes);
            
            // Don't place too close to other obstacles
            var tooClose = false;
            for(var j = 0; j < obstacles.length; j++) {
                if(Math.abs(obstacles[j].segment - segment) < 5 && obstacles[j].lane === lane) {
                    tooClose = true;
                    break;
                }
            }
            
            if(!tooClose) {
                obstacles.push({ segment: segment, lane: lane });
            }
        }
        
        return obstacles;
    }

    // Update ammo pack positions - VERY FORGIVING PICKUP
    function updateAmmoPacks() {
        var playerLaneInt = Math.round(laneFloat);
        var playerLaneFloat = laneFloat;
        
        for(var i = ammoPacks.length - 1; i >= 0; i--) {
            var pack = ammoPacks[i];
            
            // Remove packs that are way behind us
            if(pack.segment < segment - 10) {
                ammoPacks.splice(i, 1);
                continue;
            }
            
            if(!pack.collected) {
                var segDiff = Math.abs(pack.segment - segment);
                var laneDiff = Math.abs(pack.lane - playerLaneFloat);
                
                // ULTRA FORGIVING pickup - 6 segment range, within 0.7 lanes
                if(segDiff < 6.0 && laneDiff < 0.7) {
                    pack.collected = true;
                    var ammoGain = 5;
                    ammo = Math.min(ammoCapacity, ammo + ammoGain);
                    score += 20;
                    ammoPacks.splice(i, 1);
                    playSound("ammo");
                    
                    boost = Math.min(100, boost + 3);
                }
            }
        }
    }
    
    // Update shot visuals and check for hits - IMPROVED HIT DETECTION
    function updateShots() {
        for(var i = shotsFired.length - 1; i >= 0; i--) {
            var shot = shotsFired[i];
            shot.segment += 1.6;  // Was 0.8, now 2x (not crazy fast)
            shot.life--;
            
            // Check for hits as shot travels
            var shotHit = false;
            
            // Check traffic - WIDER HIT DETECTION
            for(var ti = 0; ti < trafficCars.length; ti++){
                var tcar = trafficCars[ti];
                var laneDiff = Math.abs(tcar.lane - shot.lane);
                var segDiff = Math.abs(tcar.segment - shot.segment);
                
                // More forgiving hit detection - 1.5 lanes, 2.5 segments
                if(laneDiff < 1.5 && segDiff < 2.5){
                    trafficCars.splice(ti, 1);
                    score += 25;
                    boost = Math.min(100, boost + 10);
                    shotHit = true;
                    shotsHit++;  // ADD THIS
                    playSound("hit");
                    break;
                }
            }
            
            // Check obstacles - WIDER HIT DETECTION
            if(!shotHit && track.obstacles && track.obstacles.length){
                for(var oi = 0; oi < track.obstacles.length; oi++){
                    var obs = track.obstacles[oi];
                    var laneDiff = Math.abs(obs.lane - shot.lane);
                    var segDiff = Math.abs(obs.segment - shot.segment);
                    
                    // More forgiving hit detection - 1.5 lanes, 2.5 segments
                    if(laneDiff < 1.5 && segDiff < 2.5){
                        track.obstacles.splice(oi, 1);
                        score += 50;
                        boost = Math.min(100, boost + 10);
                        shotHit = true;
                        shotsHit++;
                        playSound("hit");
                        break;
                    }
                }
            }
            
            if(shotHit || shot.life <= 0 || shot.segment > segment + 30) {
                shotsFired.splice(i, 1);
            }
        }
    }
    
    // Update traffic positions
    function updateTraffic() {
        for(var i = trafficCars.length - 1; i >= 0; i--) {
            var car = trafficCars[i];
            car.segment += car.type.speed;
            
            if(car.segment < segment - 5) {
                trafficCars.splice(i, 1);
                continue;
            }
            
            if(!car.passed && car.segment < segment) {
                car.passed = true;
                carsPassed++;
                score += passBonus;
                boost = Math.min(100, boost + 5);
                playSound("pass");
            }
        }
    }
    
    // Check collision with traffic
    function checkTrafficCollision() {
        var playerLaneInt = Math.round(laneFloat);
        var currentSeg = segment;
        
        for(var i = 0; i < trafficCars.length; i++) {
            var car = trafficCars[i];
            var carSeg = car.segment;
            
            if(car.lane === playerLaneInt && Math.abs(carSeg - currentSeg) < 0.3) {
                tireDamage += 2;
                lastDamageType = "crash";
                segment = Math.max(0, segment - 4);
                speed = speed * 0.4;
                score = Math.max(0, score - 20);
                trafficCars.splice(i, 1);
                playSound("crash");
                return true;
            }
        }
        return false;
    }
    
    // Pause screen
    function showPauseScreen() {
        var pauseStart = Date.now();
        
        if(carFrame){
            carFrame.close();
            carFrame.delete();
            carFrame = null;
            lastCarX = -1;
            lastCarY = -1;
        }
        
        fieldFrame.clear();
        
        var centerX = Math.floor(fieldFrame.width / 2);
        var startY = 2;
        
        var lines = [
            "              GAME PAUSED               ",
            "",
            "Track: " + track.name,
            "Segment: " + Math.floor(segment) + " / " + track.length,
            "",
            "--- CAR STATUS ---",
            "Tire Damage: " + tireDamage + " / " + maxDamage,
            "Condition: " + getCarCondition(),
            "Speed: " + Math.floor(speed * 100) + " mph",
            "Boost: " + boost + "% | Ammo: " + ammo + "/" + ammoCapacity,
            "",
            "--- PERFORMANCE ---",
            "Cars Passed: " + carsPassed,
            "Score: " + score + " pts | Shots: " + shotsThisRace,
            "Time: " + race.formatTime(Date.now() - start - pauseTime),
            "",
            "--- PERKS ---",
            "Tires:" + (pdata.perks.reinforcedTires || 0) + " Boost:" + (pdata.perks.turboBoost || 0) + " Repair:" + (pdata.perks.quickRepair || 0) + " Weapon:" + (pdata.perks.weaponUpgrade || 0),
            "",
            "--- CONTROLS ---",
            "A/D=Steer W/F=Shoot Space=Boost - Press P to resume or Q to quit"
        ];
        
        for(var i = 0; i < lines.length; i++) {
            var line = lines[i];
            var x = Math.max(1, centerX - Math.floor(line.length / 2));
            fieldFrame.gotoxy(x, startY + i);
            fieldFrame.putmsg(line);
        }
        
        if(mainFrame.cycle()) {
            console.gotoxy(console.screen_columns, console.screen_rows);
        }
        
        while(bbs.online && !js.terminated) {
            if(mainFrame.cycle()) {
                console.gotoxy(console.screen_columns, console.screen_rows);
            }
            
            var key = console.inkey(K_NONE, 50);
            if(key) {
                var k = String(key).toUpperCase();
                if(k === "P") {
                    pauseTime += (Date.now() - pauseStart);
                    return false;
                }
                if(k === "Q") {
                    return true;
                }
            }
        }
        return true;
    }
    
    function getCarCondition() {
        var pct = (tireDamage / maxDamage) * 100;
        if(pct === 0) return "PERFECT";
        if(pct < 20) return "Minor Scratches";
        if(pct < 40) return "Light Damage";
        if(pct < 60) return "Moderate Damage";
        if(pct < 80) return "Heavy Damage";
        if(pct < 100) return "CRITICAL - Near Wreck!";
        return "WRECKED";
    }
    
    // Find the car file path
    var carPath = null;
    var carWidth = 19;
    var carHeight = 12;
    
    if(carFileName){
        var candidates = [
            BASE_DIR + carFileName,
            BASE_DIR + "art\\" + carFileName,
            BASE_DIR + "..\\art\\" + carFileName
        ];
        for(var i=0; i<candidates.length; i++){
            if(file_exists(candidates[i])){
                carPath = candidates[i];
                break;
            }
        }
    }
    
    var carFrame = null;
    var lastCarX = -1;
    var lastCarY = -1;
    
    function curveAt(segIndex, layout){
        if(!layout) return 0;
        
        var seg = Math.floor(segIndex);
        var fraction = segIndex - seg;
        
        // Find which section we're in
        var currentSection = null;
        for(var i = 0; i < layout.length; i++) {
            var section = layout[i];
            if(seg >= section.start && seg < section.start + section.length) {
                currentSection = section;
                break;
            }
        }
        
        if(!currentSection) return 0;
        
        // Calculate curve based on section type
        var sectionProgress = (seg - currentSection.start + fraction) / currentSection.length;
        var curve = 0;
        
        if(currentSection.type === "straight") {
            curve = 0;
        } else if(currentSection.type === "gentle" || currentSection.type === "sharp") {
            // Smooth curve using sine wave
            curve = Math.sin(sectionProgress * Math.PI) * currentSection.intensity * currentSection.direction;
        } else if(currentSection.type === "chicane1" || currentSection.type === "chicane2") {
            // Quick transition for chicane
            curve = Math.sin(sectionProgress * Math.PI) * currentSection.intensity * currentSection.direction;
        }
        
        return clamp(curve, -1, 1);
    }

    // Generate dynamic track layout - changes each race!
    function generateTrackLayout(trackLength, seed) {
        var layout = [];
        var currentSeg = 0;
        
        // Seed random for consistent generation per race
        var rng = function() {
            seed = (seed * 9301 + 49297) % 233280;
            return seed / 233280;
        };
        
        while(currentSeg < trackLength) {
            var sectionType = rng();
            var sectionLength = 0;
            var curveIntensity = 0;
            var curveDirection = 0;
            
            if(sectionType < 0.3) {
                // STRAIGHTAWAY - 30% chance
                sectionLength = Math.floor(rng() * 15) + 10; // 10-25 segments
                curveIntensity = 0;
                curveDirection = 0;
            } else if(sectionType < 0.5) {
                // GENTLE CURVE - 20% chance
                sectionLength = Math.floor(rng() * 12) + 8; // 8-20 segments
                curveIntensity = 0.3 + rng() * 0.2; // 0.3-0.5
                curveDirection = (rng() < 0.5) ? -1 : 1;
            } else if(sectionType < 0.7) {
                // SHARP TURN - 20% chance
                sectionLength = Math.floor(rng() * 8) + 6; // 6-14 segments
                curveIntensity = 0.6 + rng() * 0.3; // 0.6-0.9
                curveDirection = (rng() < 0.5) ? -1 : 1;
            } else if(sectionType < 0.85) {
                // CHICANE (S-curve) - 15% chance
                sectionLength = Math.floor(rng() * 6) + 5; // 5-11 segments
                curveIntensity = 0.4 + rng() * 0.2; // 0.4-0.6
                curveDirection = (rng() < 0.5) ? -1 : 1;
                
                // Add first half of chicane
                layout.push({
                    start: currentSeg,
                    length: Math.floor(sectionLength / 2),
                    intensity: curveIntensity,
                    direction: curveDirection,
                    type: "chicane1"
                });
                
                currentSeg += Math.floor(sectionLength / 2);
                
                // Add second half (opposite direction)
                layout.push({
                    start: currentSeg,
                    length: Math.ceil(sectionLength / 2),
                    intensity: curveIntensity,
                    direction: -curveDirection,
                    type: "chicane2"
                });
                
                currentSeg += Math.ceil(sectionLength / 2);
                continue;
            } else {
                // HAIRPIN - 15% chance
                sectionLength = Math.floor(rng() * 5) + 4; // 4-9 segments
                curveIntensity = 0.8 + rng() * 0.2; // 0.8-1.0
                curveDirection = (rng() < 0.5) ? -1 : 1;
            }
            
            layout.push({
                start: currentSeg,
                length: sectionLength,
                intensity: curveIntensity,
                direction: curveDirection,
                type: (curveIntensity === 0) ? "straight" : (curveIntensity < 0.5 ? "gentle" : "sharp")
            });
            
            currentSeg += sectionLength;
        }
        
        return layout;
    }
    
    function perspectiveScale(depth){
        var minScale = 0.3;
        return minScale + (1 - minScale) * depth;
    }
    
    function drawFrame(){
        var elapsed = Date.now() - start - pauseTime;
        
        headFrame.clear();
        var damageIcon = tireDamage > 0 ? " [DMG:" + tireDamage + "]" : "";
        var headerText = track.name + " | T:" + race.formatTime(elapsed) + " | Seg:" + Math.floor(segment) + "/" + track.length + damageIcon + " | Pass:" + carsPassed + " | Pts:" + score;
        if(headerText.length > frameWidth) headerText = headerText.substring(0, frameWidth);
        headFrame.putmsg(headerText);
        
        footFrame.clear();
        var meterBlocks = Math.ceil((boost || 0) / 10);
        meterBlocks = clamp(meterBlocks, 0, 10);
        var meter = "[" + repeatChar("#", meterBlocks) + repeatChar("-", 10 - meterBlocks) + "]";
        var boostText = "Boost: " + meter + " | Ammo: " + ammo + "/" + ammoCapacity;
        var boostPad = Math.max(0, Math.floor((frameWidth - boostText.length) / 2));
        footFrame.gotoxy(boostPad + 1, 1);
        footFrame.putmsg(boostText);
        
        fieldFrame.clear();
        
        var cols = fieldFrame.width;
        var rows = fieldFrame.height;
        var screenCenter = Math.floor(cols / 2);
        
        var carRow = Math.floor(rows * 0.85);
        
        var fixedRoadWidth = cols - 6;
        var carRoadLeft = screenCenter - Math.floor(fixedRoadWidth / 2);
        var carRoadRight = screenCenter + Math.floor(fixedRoadWidth / 2);
        
        var laneFrac = laneFloat / Math.max(1, lanes - 1);
        var carPosInRoad = carRoadLeft + Math.floor((carRoadRight - carRoadLeft) * laneFrac);
        
        var carCurve = curveAt(segment, trackLayout);
        var curveOffset = carCurve * 8;
        
        var carCenterX = carPosInRoad + Math.floor(curveOffset);
        var carX = clamp(carCenterX - Math.floor(carWidth/2), 0, cols - carWidth);
        var carY = clamp(carRow - Math.floor(carHeight/2), 0, rows - carHeight);
        
        for(var y = 0; y < carY; y++){
            var distFromCar = carY - y;
            var z = 2.0 + distFromCar * 0.9;
            var scale = 180 / z;
            var lookAhead = distFromCar * 0.18;
            var scanSeg = segment + lookAhead + (worldOffset * 0.06);
            var segCurve = curveAt(scanSeg, trackLayout);
            
            // Smoother curve effect with less jitter
            var curveEffect = segCurve * scale * 0.08;  // Reduced from 0.12 to 0.08
            var roadCenterX = screenCenter + Math.floor(curveEffect);
            
            var roadHalfWidth = Math.floor(scale * 0.7);
            roadHalfWidth = clamp(roadHalfWidth, 30, Math.floor(cols/2) - 2);
            
            var leftEdge = roadCenterX - roadHalfWidth;
            var rightEdge = roadCenterX + roadHalfWidth;
            
            var minWidth = 60;
            leftEdge = clamp(leftEdge, 2, cols - minWidth - 2);
            rightEdge = clamp(rightEdge, leftEdge + minWidth, cols - 2);
            
            var row = [];
            for(var x = 0; x < cols; x++){
                row[x] = ' ';
            }
            
            // Smoother wall character selection based on distance
            var wallChar;
            if(z > 25){
                wallChar = '.';
            } else if(z > 18){
                wallChar = ':';
            } else if(z > 10){
                wallChar = '!';
            } else if(z > 5){
                wallChar = '|';
            } else {
                wallChar = '|';
            }
            
            // Draw edges with anti-aliasing effect for smoother look
            if(leftEdge >= 0 && leftEdge < cols){
                row[leftEdge] = wallChar;
            }
            if(rightEdge >= 0 && rightEdge < cols){
                row[rightEdge] = wallChar;
            }
            
            // Draw lane markers with better visibility
            if(z < 22){
                for(var lane = 1; lane < lanes; lane++){
                    var lf = lane / lanes;
                    var laneX = Math.floor(leftEdge + (rightEdge - leftEdge) * lf);
                    
                    if(laneX > leftEdge + 2 && laneX < rightEdge - 2){
                        // Smoother dashed lines
                        var dashPhase = Math.floor((scanSeg + worldOffset) * 3) % 6;
                        if(dashPhase < 3){
                            if(z < 6){
                                row[laneX] = '|';  // Solid close up
                            } else if(z < 12){
                                row[laneX] = '-';
                            } else {
                                row[laneX] = '.';
                            }
                        }
                    }
                }
            }
            
            // Draw traffic cars with better ASCII art
            for(var ti = 0; ti < trafficCars.length; ti++){
                var tcar = trafficCars[ti];
                var tcarSeg = tcar.segment;
                
                var segDiff = Math.abs(scanSeg - tcarSeg);
                if(segDiff < 0.25){
                    var tcarFrac = (tcar.lane + 0.5) / lanes;
                    var tcarX = Math.floor(leftEdge + (rightEdge - leftEdge) * tcarFrac);
                    
                    if(tcarX > leftEdge + 2 && tcarX < rightEdge - 2){
                        if(z < 3){
                            // VERY CLOSE - multi-line car
                            var art = tcar.type.near;
                            var halfWidth = Math.floor(art[0].length / 2);
                            for(var ci = 0; ci < art[0].length; ci++){
                                var cx = tcarX - halfWidth + ci;
                                if(cx > leftEdge && cx < rightEdge){
                                    row[cx] = art[0].charAt(ci);
                                }
                            }
                        } else if(z < 8){
                            // CLOSE - detailed ASCII
                            var ascii = tcar.type.mid;
                            var halfWidth = Math.floor(ascii.length / 2);
                            for(var ci = 0; ci < ascii.length; ci++){
                                var cx = tcarX - halfWidth + ci;
                                if(cx > leftEdge && cx < rightEdge){
                                    row[cx] = ascii.charAt(ci);
                                }
                            }
                        } else if(z < 15){
                            // MEDIUM - simple icon
                            if(tcarX - 1 > leftEdge) row[tcarX - 1] = '[';
                            row[tcarX] = tcar.type.char;
                            if(tcarX + 1 < rightEdge) row[tcarX + 1] = ']';
                        } else {
                            // FAR - single char
                            row[tcarX] = tcar.type.far;
                        }
                    }
                }
            }
            
            // Draw ammo packs with better visuals
            for(var api = 0; api < ammoPacks.length; api++){
                var pack = ammoPacks[api];
                if(pack.collected) continue;
                
                var packSeg = pack.segment;
                var segDiff = Math.abs(scanSeg - packSeg);
                
                if(segDiff < 0.3){
                    var packFrac = (pack.lane + 0.5) / lanes;
                    var packX = Math.floor(leftEdge + (rightEdge - leftEdge) * packFrac);
                    
                    if(packX > leftEdge + 3 && packX < rightEdge - 3){
                        if(z < 4){
                            // Close - large box
                            var ammoText = "[AMMO]";
                            var halfWidth = Math.floor(ammoText.length / 2);
                            for(var ai = 0; ai < ammoText.length; ai++){
                                var ax = packX - halfWidth + ai;
                                if(ax > leftEdge && ax < rightEdge){
                                    row[ax] = ammoText.charAt(ai);
                                }
                            }
                        } else if(z < 8){
                            // Medium - boxed A
                            if(packX - 1 > leftEdge) row[packX - 1] = '[';
                            row[packX] = 'A';
                            if(packX + 1 < rightEdge) row[packX + 1] = ']';
                        } else if(z < 15){
                            // Far - just A
                            row[packX] = 'A';
                        } else {
                            // Very far - small
                            row[packX] = '+';
                        }
                    }
                }
            }
            
            // Draw bullets/shots with better visuals
            for(var si = 0; si < shotsFired.length; si++){
                var shot = shotsFired[si];
                var shotSeg = shot.segment;
                var segDiff = Math.abs(scanSeg - shotSeg);
                
                if(segDiff < 0.5){
                    var shotFrac = (shot.lane + 0.5) / lanes;
                    var shotX = Math.floor(leftEdge + (rightEdge - leftEdge) * shotFrac);
                    
                    if(shotX > leftEdge + 1 && shotX < rightEdge - 1){
                        if(z < 4){
                            // Close - large bullet trail
                            if(shotX > leftEdge + 2) row[shotX - 1] = '*';
                            row[shotX] = 'O';
                            if(shotX < rightEdge - 2) row[shotX + 1] = '*';
                        } else if(z < 10){
                            // Medium - bullet
                            row[shotX] = 'o';
                        } else if(z < 18){
                            // Far - small
                            row[shotX] = '*';
                        } else {
                            // Very far - tiny
                            row[shotX] = '.';
                        }
                    }
                }
            }
            
            // Draw hazards
            var hazardSeg = Math.floor(scanSeg);
            if(hazardSeg % 15 === 3 || hazardSeg % 17 === 5 || hazardSeg % 19 === 7){
                var hazardLane = (hazardSeg * 7) % lanes;
                var hazardFrac = (hazardLane + 0.5) / lanes;
                var hazardX = Math.floor(leftEdge + (rightEdge - leftEdge) * hazardFrac);
                
                if(hazardX > leftEdge + 2 && hazardX < rightEdge - 2){
                    if(z < 4){
                        row[hazardX] = '#';
                        if(hazardX + 1 < rightEdge) row[hazardX + 1] = '#';
                    } else if(z < 8){
                        row[hazardX] = '@';
                    } else if(z < 15){
                        row[hazardX] = 'o';
                    } else {
                        row[hazardX] = '.';
                    }
                }
            }
            
            // Draw obstacles with better ASCII art
            if(track.obstacles && track.obstacles.length){
                for(var oi = 0; oi < track.obstacles.length; oi++){
                    var obs = track.obstacles[oi];
                    var obsSeg = Math.floor(scanSeg);
                    
                    if(obsSeg === obs.segment){
                        var obsFrac = (obs.lane + 0.5) / lanes;
                        var obsX = Math.floor(leftEdge + (rightEdge - leftEdge) * obsFrac);
                        
                        if(obsX > leftEdge + 2 && obsX < rightEdge - 2){
                            if(z < 4){
                                // Close up - 3 line barrel/obstacle
                                if(obsX - 2 >= leftEdge) row[obsX - 2] = '[';
                                if(obsX - 1 >= leftEdge) row[obsX - 1] = '#';
                                row[obsX] = 'X';
                                if(obsX + 1 < rightEdge) row[obsX + 1] = '#';
                                if(obsX + 2 < rightEdge) row[obsX + 2] = ']';
                            } else if(z < 8){
                                // Medium distance
                                if(obsX - 1 >= leftEdge) row[obsX - 1] = '[';
                                row[obsX] = 'X';
                                if(obsX + 1 < rightEdge) row[obsX + 1] = ']';
                            } else if(z < 15){
                                // Far
                                row[obsX] = 'X';
                            } else {
                                // Very far
                                row[obsX] = 'x';
                            }
                        }
                    }
                }
            }
            
            fieldFrame.gotoxy(1, y + 1);
            fieldFrame.putmsg(row.join(''));
        }
        
        if(carPath){
            var carMoved = (carX !== lastCarX || carY !== lastCarY);
            
            if(!carFrame){
                if(carX >= 0 && carY >= 0 && carX + carWidth <= cols && carY + carHeight <= rows){
                    carFrame = new Frame(
                        fieldFrame.x + carX,
                        fieldFrame.y + carY,
                        carWidth,
                        carHeight,
                        BG_BLACK|WHITE,
                        fieldFrame
                    );
                    carFrame.transparent = true;
                    
                    try{
                        carFrame.load(carPath, carWidth, carHeight);
                    }catch(e){
                        carFrame.gotoxy(1, 1);
                        carFrame.putmsg("  __/\\__ ");
                        carFrame.gotoxy(1, 2);
                        carFrame.putmsg("  (o--o) ");
                    }
                    
                    carFrame.open();
                    lastCarX = carX;
                    lastCarY = carY;
                }
            } else if(carMoved){
                carFrame.close();
                carFrame.delete();
                carFrame = null;
                
                if(carX >= 0 && carY >= 0 && carX + carWidth <= cols && carY + carHeight <= rows){
                    carFrame = new Frame(
                        fieldFrame.x + carX,
                        fieldFrame.y + carY,
                        carWidth,
                        carHeight,
                        BG_BLACK|WHITE,
                        fieldFrame
                    );
                    carFrame.transparent = true;
                    
                    try{
                        carFrame.load(carPath, carWidth, carHeight);
                    }catch(e){
                        carFrame.gotoxy(1, 1);
                        carFrame.putmsg("  __/\\__ ");
                        carFrame.gotoxy(1, 2);
                        carFrame.putmsg("  (o--o) ");
                    }
                    
                    carFrame.open();
                    lastCarX = carX;
                    lastCarY = carY;
                }
            }
        } else {
            var asciiX = clamp(carX + Math.floor(carWidth/2) - 4, 1, cols - 9);
            var asciiY = clamp(carY + Math.floor(carHeight/2) - 1, 1, rows - 2);
            fieldFrame.gotoxy(asciiX, asciiY);
            fieldFrame.putmsg("  __/\\__ ");
            if(asciiY + 1 <= rows){
                fieldFrame.gotoxy(asciiX, asciiY + 1);
                fieldFrame.putmsg("  (o--o) ");
            }
        }
    }
    
    // Main game loop
    while(segment < track.length && bbs.online && !js.terminated && tireDamage < maxDamage){
        
        spawnTraffic();
        updateTraffic();
        spawnAmmoPack();
        updateAmmoPacks();
        updateShots();
        
        ghost.push({ 
            t: Date.now() - start - pauseTime, 
            segment: Math.floor(segment), 
            lane: Math.round(laneFloat), 
            boost: (boost>0) 
        });
        
        drawFrame();
        
        if(mainFrame.cycle()){
            console.gotoxy(console.screen_columns, console.screen_rows);
        }
        
        var userInput = console.inkey(K_NONE, 5);
        var steeringInput = 0;
        
        if(userInput){
            var k = String(userInput);
            var kUpper = k.toUpperCase();
            
            if(kUpper === "A"){ 
                laneTarget = Math.max(0, laneTarget - 1); 
                steeringInput = -1; 
            }
            else if(kUpper === "D"){ 
                laneTarget = Math.min(lanes - 1, laneTarget + 1); 
                steeringInput = 1; 
            }
            else if(k === " "){
                if(boost > 0){
                    playSound("boost");
                    boost = Math.max(0, boost - 2);
                    speed = Math.min(maxSpeed, speed + (speedInc * 3 * boostPower));
                    boostUsedCount++;
                }
            }
            // Power-up activation
            else if(kUpper === "O") {
                var res = powerups_activate("oilSlick", segment, laneFloat);
                if(res && res.type === "oilSlick" && track.obstacles) {
                    track.obstacles.push({ segment: segment-1, lane: Math.round(laneFloat) });
                }
            }
            else if(kUpper === "E") {
                powerups_activate("shield", segment, laneFloat);
            }
            else if(kUpper === "M") {
                powerups_activate("magnet", segment, laneFloat);
            }
            else if(kUpper === "R") {
                var heal = powerups_activate("repairKit", segment, laneFloat);
                if(heal && heal.repair)
                    tireDamage = Math.max(0, tireDamage - heal.repair);
            }
            else if(kUpper === "B") {
                powerups_activate("speedBoostPad", segment, laneFloat);
            }

            // Pause menu (see section 4 below)
            else if(kUpper === "P") {
                var gameState = {
                    trackName: track.name,
                    segment: Math.floor(segment),
                    laps: 1, lapsPerRace: 1,
                    score: score, tireDamage: tireDamage, maxDamage: maxDamage
                };
                var choice = qol_displayPauseMenu(gameState, console);
                if (choice === "Q") {
                    aborted = true;
                    break;
                }
                // Otherwise resume automatically.
                continue;
            }
            // Instant replay
            else if(kUpper === "R") {
                // Only show replay at end of race!
                qol_showInstantReplay(track.id, ghost, console);
            }

            // Boss mode trigger
            else if(kUpper === "!") { // Example: Shift+1 triggers boss race
                ai_spawnBossRace("RIVAL 9000");
                console.print(ai_getBossStatus());
            }

            // Colorblind/difficulty menu triggers (example letters, adapt as needed)
            else if(kUpper === "C") {
                qol_setColorblindMode(true);
                console.print("Colorblind mode enabled.\n");
            }
            else if(kUpper === "H") {
                qol_setDifficulty("Hard");
                console.print("Difficulty now Hard.\n");
            }

            // Team join (not typical as gameplay key, FYI for menu)
            // multiplayer_joinTeam(pdata.alias, "Night Owls");
        }
            // shooting
            else if(kUpper === "W" || kUpper === "F"){
                if(ammo > 0){
                    playSound("shoot");
                    ammo--;
                    shotsThisRace++;
                    pdata.totalShotsFired++;
                    
                    var playerLaneInt = Math.round(laneFloat);
                    var playerLaneFloat = laneFloat;
                    var hit = false;
                    
                    shotsFired.push({
                        segment: segment + 1,
                        lane: playerLaneInt,
                        life: 25
                    });
                    
                    // Check traffic with better tolerance
                    for(var ti = 0; ti < trafficCars.length; ti++){
                        var tcar = trafficCars[ti];
                        var laneDiff = Math.abs(tcar.lane - playerLaneFloat);
                        var segDiff = tcar.segment - segment;
                        
                        // Hit if within 1.2 lanes and 10 segments ahead
                        if(laneDiff < 1.2 && segDiff > 0 && segDiff < 10){
                            trafficCars.splice(ti, 1);
                            score += 25;
                            hit = true;
                            break;
                        }
                    }
                    
                    // Check obstacles with better tolerance
                    if(!hit && track.obstacles && track.obstacles.length){
                        for(var oi = 0; oi < track.obstacles.length; oi++){
                            var obs = track.obstacles[oi];
                            var laneDiff = Math.abs(obs.lane - playerLaneFloat);
                            var segDiff = obs.segment - segment;
                            
                            // Hit if within 1.2 lanes and 10 segments ahead
                            if(laneDiff < 1.2 && segDiff > 0 && segDiff < 10){
                                track.obstacles.splice(oi, 1);
                                score += 50;
                                hit = true;
                                break;
                            }
                        }
                    }
                    
                    if(hit){
                        boost = Math.min(100, boost + 10);
                    }
                }
            }
            else if(kUpper === "Q"){ 
                aborted = true; 
                break; 
            }
            else if(kUpper === "P"){ 
                if(showPauseScreen()){
                    aborted = true;
                    break;
                }
                continue;
            }
            else if(ascii(k) == 27){
                aborted = true;
                break;
            }
        }
        
        var currentCurve = curveAt(segment, trackLayout);
        var curvePush = currentCurve * 0.015;  // Reduced even further from 0.035 to 0.015
        
        // Only apply curve push if not actively steering against it
        if(curvePush < -0.01 && steeringInput !== 1){
            laneTarget = Math.min(lanes - 1, laneTarget + 0.03);  // Reduced from 0.08 to 0.03
        } else if(curvePush > 0.01 && steeringInput !== -1){
            laneTarget = Math.max(0, laneTarget - 0.03);  // Reduced from 0.08 to 0.03
        }
        
        var damageSlowdown = tireDamage * 0.015;
        if(speed > 0.25) speed = Math.max(0.25, speed - speedInc * 0.5 - damageSlowdown);
        
        // Steering
        var diff = laneTarget - laneFloat;
        if(Math.abs(diff) > 0.01) {
            laneFloat += diff * (steeringSmooth * 0.6);  // Multiply by 0.6 to slow it down
        } else {
            laneFloat = laneTarget;
        }
        
        laneFloat = clamp(laneFloat, 0, lanes - 1);
        laneTarget = clamp(laneTarget, 0, lanes - 1);
        
        segment += speed;
        worldOffset += speed * 2.0;
        
        var playerLaneInt = Math.round(laneFloat);
        
        checkTrafficCollision();
        
        if(repairRate > 0) {
            var now = Date.now();
            if(now - lastRepairTime > (5000 / repairRate)) {
                if(tireDamage > 0) tireDamage--;
                lastRepairTime = now;
            }
        }
        
        var currentSeg = segment;
        if(Math.floor(currentSeg) % 15 === 3 || Math.floor(currentSeg) % 17 === 5 || Math.floor(currentSeg) % 19 === 7){
            var hazardLane = (Math.floor(currentSeg) * 7) % lanes;
            if(playerLaneInt === hazardLane && (currentSeg % 1) < 0.5){
                tireDamage++;
                lastDamageType = "tire";
                segment = Math.max(0, segment - 2);
                speed = speed * 0.6;
            }
        }
        
        if(track.obstacles && track.obstacles.length){
            for(var i=0;i<track.obstacles.length;i++){
                var o = track.obstacles[i];
                var segDiff = Math.abs(segment - o.segment);
                if(segDiff < 0.8 && o.lane === playerLaneInt){
                    tireDamage++;
                    lastDamageType = "crash";
                    segment = Math.max(0, segment - 3);
                    speed = speed * 0.5;
                    break;
                }
            }
        }
        
        if(boost < 100 && Math.floor(worldOffset) % 40 === 0) boost = Math.min(100, boost + 1);
        
        mswait(5);
    
    
    if(carFrame){
        carFrame.close();
        carFrame.delete();
        carFrame = null;
    }
    mainFrame.close();
    console.clear(attr);
    bbs.sys_status = sys_status;
    
    if(aborted){
        console.print("Run aborted.\r\n");
        return null;
    }
    
    var finish = Date.now() - start - pauseTime;
    
    if(tireDamage >= maxDamage){
        console.clear();
        
        // Determine wreck type based on last damage type
        var isFlatTires = (lastDamageType === "tire");
        
        // Try to load appropriate wreck screen
        var wreckPath = null;
        var wreckCandidates = [];
        
        if(isFlatTires) {
            wreckCandidates = [
                BASE_DIR + "flattire.ans",
                BASE_DIR + "art\\flattire.ans",
                BASE_DIR + "..\\art\\flattire.ans"
            ];
        } else {
            wreckCandidates = [
                BASE_DIR + "wreck.ans",
                BASE_DIR + "art\\wreck.ans",
                BASE_DIR + "..\\art\\wreck.ans"
            ];
        }
        
        for(var i = 0; i < wreckCandidates.length; i++){
            if(file_exists(wreckCandidates[i])){
                wreckPath = wreckCandidates[i];
                break;
            }
        }
        
        if(wreckPath){
            try{
                console.clear();
                console.home();
                console.printfile(wreckPath);
            }catch(e){
                // Fallback to text
            }
        }
        
        console.print("\r\n");
        
        if(isFlatTires){
            console.print("\x1b[1;33mYour tires are completely shredded!\r\n");
            console.print("All 4 tires are flat - you cannot continue!\x1b[0m\r\n\r\n");
        } else {
            console.print("\x1b[1;31mYour car took too much damage!\r\n");
            console.print("The vehicle is too wrecked to continue!\x1b[0m\r\n\r\n");
        }
        
        console.print("\x1b[0;37mSegment Reached: " + Math.floor(segment) + " / " + track.length + "\r\n");
        console.print("Time: " + race.formatTime(finish) + "\r\n");
        console.print("Cars Passed: " + carsPassed + "\r\n");
        console.print("Score: " + score + " points\r\n");
        console.print("Tire Damage: " + tireDamage + " / " + maxDamage + "\r\n");
        console.print("Condition: " + getCarCondition() + "\x1b[0m\r\n");
        console.print("\x1b[1;31m========================================\x1b[0m\r\n\r\n");
        console.print("\x1b[1;36mPress any key to continue...\x1b[0m\r\n");
        console.getkey();
    } else {
        // Race completed successfully - show trophy!
        console.clear();
        
        var trophyPath = null;
        var trophyCandidates = [
            BASE_DIR + "trophy.ans",
            BASE_DIR + "art\\trophy.ans",
            BASE_DIR + "..\\art\\trophy.ans"
        ];
        
        for(var i = 0; i < trophyCandidates.length; i++){
            if(file_exists(trophyCandidates[i])){
                trophyPath = trophyCandidates[i];
                break;
            }
        }
        
        if(trophyPath){
            try{
                console.clear();
                console.home();
                console.printfile(trophyPath);
            }catch(e){
                // Fallback if ANSI fails
            }
        }
        
        console.print("\r\n");
        console.print("         RACE COMPLETE!                 \r\n");
        console.print("\x1b[1;37mTime: \x1b[1;33m" + race.formatTime(finish) + "\x1b[0m\r\n");
        console.print("\x1b[1;37mCars Passed: \x1b[1;36m" + carsPassed + "\x1b[0m\r\n");
        console.print("\x1b[1;37mScore: \x1b[1;35m" + score + " points\x1b[0m\r\n");
        console.print("\x1b[1;37mTire Damage: \x1b[1;31m" + tireDamage + "\x1b[0;37m / \x1b[1;37m" + maxDamage + "\x1b[0m\r\n");
        console.print("\x1b[1;37mCondition: \x1b[1;32m" + getCarCondition() + "\x1b[0m\r\n");
        console.print("\x1b[1;32m========================================\x1b[0m\r\n\r\n");
        console.print("\x1b[1;36mPress any key to continue...\x1b[0m\r\n");
        console.getkey();
    }
    
    return { 
        timeMs: finish, 
        ghost: ghost, 
        tireDamage: tireDamage, 
        carsPassed: carsPassed, 
        score: score,
        wrecked: (tireDamage >= maxDamage),
        completed: (segment >= track.length),
        hits: shotsHit,
        boostUsed: boostUsedCount
    };
}

/* ---------- Data management ---------- */
function playerFile(userNumber){ return PLAYERS_DIR + "player-" + userNumber + ".json"; }

function loadPlayer(userNumber){ 
    var p=playerFile(userNumber); 
    var j=readJsonFile(p); 
    if(!j) return { 
        userNumber:userNumber, 
        alias:(user && user.alias)?user.alias:"Guest", 
        bestTimes:{}, 
        lastRewardTimes:{}, 
        settings:{},
        level: 1,
        xp: 0,
        totalRaces: 0,
        totalWins: 0,
        careerScore: 0,
        unlockedTracks: ["neon-1"],
        perks: {
            reinforcedTires: 0,
            turboBoost: 0,
            quickRepair: 0,
            luckyPass: 0,
            steadyHands: 0,
            weaponUpgrade: 0
        },
        perkPoints: 0,
        achievements: {
            firstWin: false,
            perfectRun: false,
            speedDemon: false,
            sharpshooter: false,
            survivor: false,
            levelTen: false,
            allTracksUnlocked: false
        },
        totalShotsFired: 0,
        unlockedCars: ["racecar1.ans"],  // Default car
        selectedCar: "racecar1.ans"
    };
    
    // Ensure new players have proper structure
    if(!j.perks) j.perks = { reinforcedTires: 0, turboBoost: 0, quickRepair: 0, luckyPass: 0, steadyHands: 0, weaponUpgrade: 0 };
    if(!j.perks.weaponUpgrade) j.perks.weaponUpgrade = 0;
    if(!j.level) j.level = 1;
    if(!j.xp) j.xp = 0;
    if(!j.unlockedTracks) j.unlockedTracks = ["neon-1"];
    if(!j.perkPoints) j.perkPoints = 0;
    if(!j.achievements) j.achievements = {
        firstWin: false,
        perfectRun: false,
        speedDemon: false,
        sharpshooter: false,
        survivor: false,
        levelTen: false,
        allTracksUnlocked: false
    };
    if(!j.totalShotsFired) j.totalShotsFired = 0;
    if(!j.unlockedCars) j.unlockedCars = ["racecar1.ans"];
    if(!j.selectedCar) j.selectedCar = "racecar1.ans";
    
    return j; 
}

function savePlayer(userNumber,obj){ 
    return writeJsonFile(playerFile(userNumber), obj); 
}

// XP and Level calculations
function getXPForLevel(level) {
    return Math.floor(100 * Math.pow(1.5, level - 1));
}

function calculateXPGain(result, track, pdata) {
    var xp = 0;
    
    // Base XP for completing
    if(result.completed) {
        xp += 50;
    } else {
        xp += 20; // Participation XP even if wrecked
    }
    
    // Bonus for time (faster = more XP)
    var timeBonus = Math.max(0, Math.floor((track.length * 1000 - result.timeMs) / 1000));
    xp += timeBonus;
    
    // Bonus for passing cars
    xp += result.carsPassed * 5;
    
    // Bonus for low damage
    var damagePenalty = result.tireDamage * 2;
    xp = Math.max(10, xp - damagePenalty);
    
    // Level multiplier for harder tracks
    xp = Math.floor(xp * (1 + track.difficulty || 0));
    
    return xp;
}

function awardXP(pdata, xp) {
    pdata.xp += xp;
    var levelsGained = 0;
    
    // Check for level ups
    while(pdata.xp >= getXPForLevel(pdata.level)) {
        pdata.xp -= getXPForLevel(pdata.level);
        pdata.level++;
        levelsGained++;
        pdata.perkPoints += 1; // Earn 1 perk point per level
    }
    
    return levelsGained;
}

function ghostFileName(userNumber, trackId){ 
    return "ghost-" + userNumber + "-" + trackId + "-" + Date.now() + ".json"; 
}

function loadTracks(){
    var tracksPath = TRACKS_DIR + "tracks.json";
    var tracks = readJsonFile(tracksPath);
    
    // If tracks.json exists and has data, return it
    if(tracks && tracks.length > 0) {
        return tracks;
    }
    
    // Otherwise return empty array
    return [];
}

function loadLeaderboard(trackId){ 
    var p = LEADERBOARDS_DIR + "leaderboard-" + trackId + ".json"; 
    var j = readJsonFile(p); 
    return j || []; 
}

function saveLeaderboard(trackId, arr){ 
    return writeJsonFile(LEADERBOARDS_DIR + "leaderboard-" + trackId + ".json", arr); 
}

function awardCredits(amount, userNumber){
    var awarded = false;
    try{ 
        if(typeof user !== "undefined" && typeof user.credit === "number"){ 
            user.credit += amount; 
            if(typeof user.save === "function") tryCall(function(){ user.save(); }); 
            awarded = true; 
        } 
    }catch(e){}
    try{ 
        if(!awarded && typeof user !== "undefined" && typeof user.add_credit === "function"){ 
            user.add_credit(amount); 
            awarded = true; 
        } 
    }catch(e){}
    try{ 
        if(!awarded && typeof bbs !== "undefined" && typeof bbs.add_credit === "function"){ 
            bbs.add_credit(userNumber || (user && user.number), amount); 
            awarded = true; 
        } 
    }catch(e){}
    return awarded;
}

function ensureSampleTracks(){
    var tracksPath = TRACKS_DIR + "tracks.json";
    if(file_exists(tracksPath)) return;
    
    var sampleTracks = [
        // Half the original length - nice and quick
        race.sampleTrack("neon-1", "Neon Loop", 25, 3, []),           // Was 50, now 25
        race.sampleTrack("neon-2", "Neon Circuit", 40, 3, []),        // Was 80, now 40
        race.sampleTrack("cyber-highway", "Cyber Highway", 60, 4, []), // Was 120, now 60
        race.sampleTrack("digital-rush", "Digital Rush", 75, 4, [])   // Was 150, now 75
    ];
    
    // Set level requirements and difficulty
    sampleTracks[0].levelRequired = 1;
    sampleTracks[0].difficulty = 0.3;
    
    sampleTracks[1].levelRequired = 3;
    sampleTracks[1].difficulty = 0.5;
    
    sampleTracks[2].levelRequired = 5;
    sampleTracks[2].difficulty = 0.7;
    
    sampleTracks[3].levelRequired = 8;
    sampleTracks[3].difficulty = 0.9;
    
    writeJsonFile(tracksPath, sampleTracks);
}

function chooseCar(pdata){
    console.clear();
    console.print("\x1b[1;36m========================================\r\n");
    console.print("\x1b[1;33m          CHOOSE YOUR CAR               \r\n");
    console.print("\x1b[1;36m========================================\x1b[0m\r\n\r\n");
    
    console.print("\x1b[1;37mYour Level: \x1b[1;33m" + pdata.level + "\x1b[0m\r\n\r\n");
    
    // Show current car
    var currentCarName = "Blue Racer";
    if(pdata.selectedCar === "racecar2.ans") currentCarName = "Red Fury";
    else if(pdata.selectedCar === "racecar3.ans") currentCarName = "Green Machine";
    else if(!pdata.selectedCar) currentCarName = "ASCII Classic";
    
    console.print("\x1b[1;35mCurrent Car: \x1b[1;33m" + currentCarName + "\x1b[0m\r\n\r\n");
    
    // Define all cars with unlock requirements
    var allCars = [
        { file: "racecar1.ans", name: "Blue Racer", levelReq: 1, color: "\x1b[1;34m" },
        { file: "racecar2.ans", name: "Red Fury", levelReq: 3, color: "\x1b[1;31m" },
        { file: "racecar3.ans", name: "Green Machine", levelReq: 5, color: "\x1b[1;32m" },
        { file: null, name: "ASCII Classic", levelReq: 1, color: "\x1b[1;37m" }
    ];
    
    var availableCars = [];
    var lockedCars = [];
    
    for(var i = 0; i < allCars.length; i++) {
        var car = allCars[i];
        if(car.levelReq <= pdata.level) {
            availableCars.push(car);
            // Auto-unlock if not already unlocked
            if(car.file && pdata.unlockedCars.indexOf(car.file) === -1) {
                pdata.unlockedCars.push(car.file);
            }
        } else {
            lockedCars.push(car);
        }
    }
    
    console.print("\x1b[1;32m--- AVAILABLE CARS ---\x1b[0m\r\n");
    for(var j = 0; j < availableCars.length; j++) {
        var car = availableCars[j];
        console.print("\x1b[1;37m" + (j+1) + ")\x1b[0m " + car.color + car.name + "\x1b[0m\r\n");
    }
    
    if(lockedCars.length > 0) {
        console.print("\r\n\x1b[1;31m--- LOCKED CARS ---\x1b[0m\r\n");
        for(var k = 0; k < lockedCars.length; k++) {
            var car = lockedCars[k];
            console.print("\x1b[0;31m  * " + car.name + " \x1b[1;30m(Requires Level " + car.levelReq + ")\x1b[0m\r\n");
        }
    }
    
    console.print("\r\n\x1b[1;36mQ)\x1b[0;37m Keep current car and continue\r\n\r\n");
    console.print("\x1b[1;33mSelect:\x1b[0m ");
    
    var s = console.getkey();
    if(!s) {
        return pdata.selectedCar || "racecar1.ans";
    }
    s = String(s).toUpperCase();
    
    if(s === "Q") {
        return pdata.selectedCar || "racecar1.ans";
    }
    
    var idx = parseInt(s,10) - 1;
    
    if(!isNaN(idx) && idx >= 0 && idx < availableCars.length) {
        var selectedCar = availableCars[idx].file;
        pdata.selectedCar = selectedCar;
        savePlayer(pdata.userNumber, pdata);
        
        console.print("\r\n\x1b[1;32m" + availableCars[idx].name + " selected!\x1b[0m\r\n");
        mswait(800);
        
        return selectedCar;
    }
    
    return pdata.selectedCar || "racecar1.ans";
}

function chooseTrackAndStart(tracks, pdata, carFileName){
    // Filter tracks by level and unlocked status
    var availableTracks = [];
    for(var i = 0; i < tracks.length; i++) {
        var t = tracks[i];
        var levelReq = t.levelRequired || 1;
        if(levelReq <= pdata.level) {
            if(!pdata.unlockedTracks || pdata.unlockedTracks.indexOf(t.id) !== -1) {
                availableTracks.push(t);
            }
        }
    }
    
    if(availableTracks.length === 0) {
        console.clear();
        console.print("\x1b[1;31mNo tracks available!\x1b[0m\r\n");
        console.print("Level up to unlock more tracks!\r\n\r\n");
        console.print("Press any key...\r\n");
        console.getkey();
        return;
    }
    
    console.clear();
    console.print("\x1b[1;36m\r\n");
    console.print("\x1b[1;33m          SELECT A TRACK                \r\n");
    console.print("\x1b[1;36m\x1b[0m\r\n\r\n");
    console.print("\x1b[1;37mYour Level: \x1b[1;33m" + pdata.level + "\x1b[0m\r\n\r\n");
    
    // Show available tracks
    console.print("\x1b[1;32m--- AVAILABLE TRACKS ---\x1b[0m\r\n");
    for(var j=0; j<availableTracks.length; j++){
        var t = availableTracks[j];
        var diff = t.difficulty ? " [Difficulty: " + Math.floor(t.difficulty * 100) + "%]" : "";
        console.print("\x1b[1;37m" + (j+1) + ")\x1b[0;37m " + t.name + " \x1b[1;30m(" + t.length + " segs, " + t.lanes + " lanes" + diff + ")\x1b[0m\r\n");
    }
    
    // Show locked tracks
    var lockedTracks = [];
    for(var i = 0; i < tracks.length; i++) {
        var t = tracks[i];
        var levelReq = t.levelRequired || 1;
        if(levelReq > pdata.level || (pdata.unlockedTracks && pdata.unlockedTracks.indexOf(t.id) === -1)) {
            lockedTracks.push({track: t, levelReq: levelReq});
        }
    }
    
    if(lockedTracks.length > 0) {
        console.print("\r\n\x1b[1;31m--- LOCKED TRACKS ---\x1b[0m\r\n");
        for(var k = 0; k < lockedTracks.length; k++) {
            var lt = lockedTracks[k];
            console.print("\x1b[0;31m  * " + lt.track.name + " \x1b[1;30m(Requires Level " + lt.levelReq + ")\x1b[0m\r\n");
        }
    }
    
    console.print("\r\n\x1b[1;36mQ)\x1b[0;37m Cancel\r\n\r\n");
    console.print("\x1b[1;33mSelect:\x1b[0m ");
    
    var s = console.getkey();
    if(!s) return;
    s = String(s).toUpperCase();
    
    if(s === "Q") return;
    var idx = parseInt(s,10) - 1;
    
    if(isNaN(idx) || idx < 0 || idx >= availableTracks.length) {
        console.print("\r\n\x1b[1;31mInvalid selection!\x1b[0m\r\n");
        console.print("Press any key...\r\n");
        console.getkey();
        return;
    }
    
    var track = availableTracks[idx];
    var res = startRace(track, pdata, carFileName);
    
    if(!res){ 
        console.print("Run aborted or cancelled.\r\nPress any key...\r\n"); 
        console.getkey(); 
        return; 
    }

    ensureDirs();
    var gf = ghostFileName(pdata.userNumber, track.id);
    var gp = GHOSTS_DIR + gf;
    writeJsonFile(gp, res.ghost);

    // Check for achievements BEFORE XP award
    var newAchievements = checkAchievements(pdata, res, track);

    // Award XP and check level up
    var xpGained = calculateXPGain(res, track, pdata);
    var levelsGained = awardXP(pdata, xpGained);

    pdata.totalRaces++;
    if(res.completed) pdata.totalWins++;
    pdata.careerScore += res.score;

    var prev = pdata.bestTimes[track.id];
    if(!prev || res.timeMs < prev.time){
        pdata.bestTimes[track.id] = { 
            time: res.timeMs, 
            ghostFile: gf, 
            date: (new Date()).toISOString() 
        };
        console.print("\r\n\x1b[1;32m*** NEW PERSONAL BEST! ***\x1b[0m\r\n");
    }

    savePlayer(pdata.userNumber, pdata);

    // Show XP gain
    console.print("\r\n\x1b[1;33m+++ XP GAINED: " + xpGained + " +++\x1b[0m\r\n");
    console.print("\x1b[1;37mProgress to next level: " + pdata.xp + " / " + getXPForLevel(pdata.level) + " XP\x1b[0m\r\n");

    if(levelsGained > 0) {
        playSound("levelup");
        console.print("\x1b[1;32m");
        console.print("========================================\r\n");
        console.print("          LEVEL UP!                     \r\n");
        console.print("  You are now level " + pdata.level + "!                 \r\n");
        console.print("  Perk Points: +" + levelsGained + "                      \r\n");
        console.print("========================================\r\n");
        console.print("\x1b[0m");
        
        // Check for track unlocks
        var allTracks = loadTracks();
        for(var ti = 0; ti < allTracks.length; ti++) {
            var trk = allTracks[ti];
            if(trk.levelRequired && trk.levelRequired <= pdata.level) {
                if(pdata.unlockedTracks.indexOf(trk.id) === -1) {
                    pdata.unlockedTracks.push(trk.id);
                    console.print("\x1b[1;36m*** NEW TRACK UNLOCKED: " + trk.name + " ***\x1b[0m\r\n");
                }
            }
        }
        
        savePlayer(pdata.userNumber, pdata);
    }

    showAchievements(newAchievements, pdata);
    savePlayer(pdata.userNumber, pdata);

    var lb = loadLeaderboard(track.id);
    lb.push({ 
        userNumber: pdata.userNumber, 
        alias: pdata.alias, 
        time: res.timeMs, 
        date: (new Date()).toISOString(), 
        ghostFile: gf 
    });
    lb.sort(function(a,b){ return a.time - b.time; });
    while(lb.length > 50) lb.pop();
    saveLeaderboard(track.id, lb);

    if(service && typeof service.postRun === "function"){
        try{ 
            service.postRun({ 
                trackId: track.id, 
                userNumber: pdata.userNumber, 
                alias: pdata.alias, 
                time: res.timeMs, 
                ghost: res.ghost 
            }, function(err,r){}); 
        } catch(e){}
    }

    try{
        var top3 = lb.slice(0,3);
        for(var pIdx=0;pIdx<top3.length;pIdx++){
            if(top3[pIdx].userNumber === pdata.userNumber){
                var place = pIdx + 1;
                var reward = (place === 1 ? 50 : (place === 2 ? 25 : (place === 3 ? 10 : 0)));
                if(reward > 0){
                    var last = (pdata.lastRewardTimes && pdata.lastRewardTimes[track.id]) ? 
                        new Date(pdata.lastRewardTimes[track.id]) : null;
                    var now = new Date();
                    if(!last || ((now - last) / (1000*60*60) >= 24)){
                        var ok = awardCredits(reward, pdata.userNumber);
                        if(ok){
                            pdata.lastRewardTimes = pdata.lastRewardTimes || {};
                            pdata.lastRewardTimes[track.id] = now.toISOString();
                            savePlayer(pdata.userNumber, pdata);
                            console.print("\r\n\x1b[1;33m*** You placed #" + place + " and earned " + reward + " credits! ***\x1b[0m\r\n");
                        } else {
                            console.print("\r\n\x1b[1;37mYou placed #" + place + " (manual award: " + reward + " credits)\x1b[0m\r\n");
                        }
                    } else {
                        console.print("\r\n\x1b[1;36mYou placed #" + place + "! (already earned credits today)\x1b[0m\r\n");
                    }
                }
                break;
            }
        }
    }catch(e){}
    
    console.print("\r\nPress any key to continue...\r\n");
    console.getkey();
}

function showLeaderboards(tracks){
    console.clear();
    
    // Build the leaderboard as ANSI with colors - SIMPLE ASCII VERSION
    var ansiLines = [];
    
    // Header with colors - using simple ASCII
    ansiLines.push("\x1b[1;36m");
    ansiLines.push("\x1b[1;33m        LOCAL LEADERBOARDS              \x1b[0m");
    ansiLines.push("\x1b[1;36m\x1b[0m");
    ansiLines.push("");
    
    // Generate current date/time
    var now = new Date();
    var dateStr = now.toISOString().slice(0, 10) + " " + now.toISOString().slice(11, 19) + " UTC";
    ansiLines.push("\x1b[0;37mLast Updated: " + dateStr + "\x1b[0m");
    ansiLines.push("");
    
    for(var i=0; i<tracks.length; i++){
        var t = tracks[i];
        
        // Track name in bright white/cyan
        ansiLines.push("\x1b[1;37m--- \x1b[1;36m" + t.name + "\x1b[1;37m ---\x1b[0m");
        
        var lb = loadLeaderboard(t.id);
        if(!lb || !lb.length){
            ansiLines.push("\x1b[0;33m  (no times recorded yet)\x1b[0m");
        } else {
            for(var j=0; j<Math.min(lb.length,10); j++){
                var e = lb[j];
                
                // Color and icon based on position
                var posColor = "\x1b[1;37m";
                var icon = "  ";
                
                if(j === 0){
                    posColor = "\x1b[1;33m"; // Gold
                    icon = "\x1b[1;33m* \x1b[0m"; // Gold star
                } else if(j === 1){
                    posColor = "\x1b[1;37m"; // Silver/White
                    icon = "\x1b[1;37m* \x1b[0m"; // Silver star
                } else if(j === 2){
                    posColor = "\x1b[1;31m"; // Bronze/Red
                    icon = "\x1b[1;31m* \x1b[0m"; // Bronze star
                } else {
                    posColor = "\x1b[0;36m"; // Cyan
                    icon = "  ";
                }
                
                var nameColor = "\x1b[1;32m"; // Green for names
                var timeColor = "\x1b[1;35m"; // Magenta for times
                
                // Pad the position number
                var posStr = (j+1 < 10) ? " " + (j+1) : "" + (j+1);
                
                // Pad the name to 20 chars
                var paddedName = e.alias;
                while(paddedName.length < 20) paddedName += " ";
                if(paddedName.length > 20) paddedName = paddedName.substring(0, 20);
                
                ansiLines.push(icon + posColor + posStr + "." + 
                               nameColor + " " + paddedName + 
                               timeColor + " " + race.formatTime(e.time) + "\x1b[0m");
            }
        }
        ansiLines.push("");
    }
    
    ansiLines.push("\x1b[1;36m\x1b[0m");
    ansiLines.push("\x1b[1;37mPress any key to continue...\x1b[0m");
    
    // Join lines with CRLF
    var ansiContent = ansiLines.join("\r\n");
    
    // Save to scores.ans file
    try{
        var scoresPath = BASE_DIR + "scores.ans";
        var f = new File(scoresPath);
        if(f.open("w")){
            f.write(ansiContent);
            f.close();
        }
    }catch(e){
        // If saving fails, just continue
    }
    
    // Display the content
    console.print(ansiContent);
    
    console.getkey();
}

function showMyBest(pdata, tracks){
    console.clear();
    console.print("\x1b[1;36m\r\n");
    console.print("\x1b[1;33m  YOUR BEST TIMES               \r\n");
    console.print("\x1b[1;36m\x1b[0m\r\n\r\n");
    
    console.print("\x1b[1;37m  Racer: \x1b[1;36m" + pdata.alias + "\x1b[0m\r\n");
    console.print("\x1b[1;37m  Level: \x1b[1;33m" + pdata.level + "\x1b[0m\r\n");
    console.print("\x1b[1;37m  Total Races: \x1b[1;32m" + (pdata.totalRaces || 0) + "\x1b[0m\r\n");
    console.print("\x1b[1;37m  Total Wins: \x1b[1;32m" + (pdata.totalWins || 0) + "\x1b[0m\r\n");
    console.print("\x1b[1;37m  Career Score: \x1b[1;35m" + (pdata.careerScore || 0) + "\x1b[0m\r\n\r\n");
    
    var hasAny = false;
    for(var i=0;i<tracks.length;i++){
        var t = tracks[i];
        var b = pdata.bestTimes[t.id];
        if(b){
            hasAny = true;
            
            // Format date nicely (just date, no time)
            var dateStr = "Unknown";
            if(b.date) {
                try {
                    var d = new Date(b.date);
                    var year = d.getFullYear();
                    var month = pad(d.getMonth() + 1);
                    var day = pad(d.getDate());
                    dateStr = year + "-" + month + "-" + day;
                } catch(e) {
                    dateStr = "Unknown";
                }
            }
            
            console.print("\x1b[1;36m  --- \x1b[1;37m" + t.name + "\x1b[1;36m ---\x1b[0m\r\n");
            console.print("\x1b[1;32m  Best Time: \x1b[1;33m" + race.formatTime(b.time) + "\x1b[0m\r\n");
            console.print("\x1b[0;37m  Date: " + dateStr + "\x1b[0m\r\n\r\n");
        }
    }
    
    if(!hasAny){
        console.print("\x1b[1;31mYou haven't completed any races yet!\x1b[0m\r\n");
        console.print("\x1b[0;37mSelect 'Start Race' from the main menu.\x1b[0m\r\n\r\n");
    }
    
    console.print("\x1b[1;36mPress any key to continue...\x1b[0m\r\n");
    console.getkey();
}

function showHelp(){
    console.clear();
    console.print("\x1b[1;36m\r\n");
    console.print("\x1b[1;33m        A-NET RACING - HELP             \r\n");
    console.print("\x1b[1;36m\x1b[0m\r\n\r\n");
    
    console.print("\x1b[1;35m--- CONTROLS ---\x1b[0m\r\n");
    console.print("\x1b[1;37m  A\x1b[0;37m                = \x1b[1;32mSteer left\x1b[0m\r\n");
    console.print("\x1b[1;37m  D\x1b[0;37m                = \x1b[1;32mSteer right\x1b[0m\r\n");
    console.print("\x1b[1;37m  W / F\x1b[0;37m            = \x1b[1;31mShoot weapon\x1b[0m\r\n");
    console.print("\x1b[1;37m  SPACE\x1b[0;37m            = \x1b[1;33mUse boost\x1b[0m\r\n");
    console.print("\x1b[1;37m  P\x1b[0;37m                = \x1b[1;36mPause race\x1b[0m\r\n");
    console.print("\x1b[1;37m  Q\x1b[0;37m or \x1b[1;37mESC\x1b[0;37m         = \x1b[1;31mQuit race\x1b[0m\r\n\r\n");
    
    console.print("\x1b[1;35m--- GAMEPLAY ---\x1b[0m\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Curves will push your car sideways!\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Counter-steer to stay in your lane\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Boost recharges slowly over time\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Avoid obstacles \x1b[1;31m(X)\x1b[0;37m or lose speed\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Pass traffic cars for \x1b[1;33m+10 points\x1b[0;37m & \x1b[1;32m+5 boost\x1b[0;37m!\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Shoot obstacles & traffic for \x1b[1;33mbonus points\x1b[0;37m!\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Pick up \x1b[1;33m[AMMO]\x1b[0;37m boxes to refill weapon (+5 shots)\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Complete the track as fast as you can\r\n\r\n");
    console.print("\x1b[1;36m  \x1b[0;37m\r\n\r\n");
    console.print("\x1b[1;36mPress any key to continue...\x1b[0m\r\n");
    console.getkey();
    console.print("\x1b[1;36m  *\x1b[0;37m\r\n\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m\r\n\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m\r\n\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m\r\n\r\n");
    console.print("\x1b[1;35m--- PROGRESSION ---\x1b[0m\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Earn \x1b[1;33mXP\x1b[0;37m for completing races\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Level up to unlock \x1b[1;32mnew tracks\x1b[0;37m & earn \x1b[1;35mperk points\x1b[0;37m!\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Upgrade \x1b[1;35m6 different perks\x1b[0;37m (max 3 levels each)\r\n");
    console.print("\x1b[1;36m  *\x1b[0;37m Faster times + less damage = more XP!\r\n\r\n");
    
    console.print("\x1b[1;35m--- PERKS ---\x1b[0m\r\n");
    console.print("\x1b[1;32m  1.\x1b[1;37m Reinforced Tires\x1b[0;37m   - Take more damage before wrecking\r\n");
    console.print("\x1b[1;32m  2.\x1b[1;37m Turbo Boost\x1b[0;37m        - Boost gives more speed\r\n");
    console.print("\x1b[1;32m  3.\x1b[1;37m Quick Repair\x1b[0;37m       - Heal damage over time during race\r\n");
    console.print("\x1b[1;32m  4.\x1b[1;37m Lucky Pass\x1b[0;37m         - Bonus points for passing cars\r\n");
    console.print("\x1b[1;32m  5.\x1b[1;37m Steady Hands\x1b[0;37m       - Smoother steering control\r\n");
    console.print("\x1b[1;32m  6.\x1b[1;37m Weapon Upgrade\x1b[0;37m     - Increased ammo capacity\r\n\r\n");
    
    console.print("\x1b[1;35m--- REWARDS ---\x1b[0m\r\n");
    console.print("\x1b[1;33m  * 1st place:\x1b[1;37m 50 credits\x1b[0;37m (once per 24 hours)\r\n");
    console.print("\x1b[1;37m  * 2nd place:\x1b[1;37m 25 credits\x1b[0;37m (once per 24 hours)\r\n");
    console.print("\x1b[1;31m  * 3rd place:\x1b[1;37m 10 credits\x1b[0;37m (once per 24 hours)\r\n\r\n");
    
    console.print("\x1b[1;36mPress any key to continue...\x1b[0m\r\n");
    console.getkey();
}

function showYourCar(pdata){
    console.clear();
    console.print("\x1b[1;36m\r\n");
    console.print("\x1b[1;33m          YOUR CAR                      \r\n");
    console.print("\x1b[1;36m\x1b[0m\r\n\r\n");
    
    console.print("\x1b[1;37m  Driver: \x1b[1;36m" + pdata.alias + "\x1b[0m\r\n");
    console.print("\x1b[1;37m  Level: \x1b[1;33m" + pdata.level + "\x1b[0m\r\n");
    console.print("\x1b[1;37m  XP: \x1b[1;32m" + pdata.xp + " / " + getXPForLevel(pdata.level) + "\x1b[0m\r\n");
    console.print("\x1b[1;37m  Perk Points Available: \x1b[1;35m" + (pdata.perkPoints || 0) + "\x1b[0m\r\n\r\n");
    
    // Show selected car
    var carName = "Blue Racer";
    if(pdata.selectedCar === "racecar2.ans") carName = "Red Fury";
    else if(pdata.selectedCar === "racecar3.ans") carName = "Green Machine";
    else if(!pdata.selectedCar) carName = "ASCII Classic";
    
    console.print("\x1b[1;35m--- CURRENT CAR ---\x1b[0m\r\n");
    console.print("\x1b[1;37m  " + carName + "\x1b[0m\r\n");
    console.print("\x1b[1;37m  Unlocked Cars: \x1b[1;33m" + (pdata.unlockedCars ? pdata.unlockedCars.length : 1) + " / 4\x1b[0m\r\n\r\n");
    
    // Career stats
    console.print("\x1b[1;35m--- CAREER STATS ---\x1b[0m\r\n");
    console.print("\x1b[1;37m  Total Races: \x1b[1;32m" + (pdata.totalRaces || 0) + "\x1b[0m\r\n");
    console.print("\x1b[1;37m  Total Wins: \x1b[1;32m" + (pdata.totalWins || 0) + "\x1b[0m\r\n");
    var winRate = (pdata.totalRaces > 0) ? Math.floor((pdata.totalWins / pdata.totalRaces) * 100) : 0;
    console.print("\x1b[1;37m  Win Rate: \x1b[1;33m" + winRate + "%\x1b[0m\r\n");
    console.print("\x1b[1;37m  Career Score: \x1b[1;35m" + (pdata.careerScore || 0) + " pts\x1b[0m\r\n");
    console.print("\x1b[1;37m  Total Shots Fired: \x1b[1;31m" + (pdata.totalShotsFired || 0) + "\x1b[0m\r\n\r\n");
    console.print("\x1b[1;37m\x1b[0m\r\n");
    console.print("\x1b[1;37mPress any key to continue\x1b[0m\r\n");
    console.getkey();    
    // Current perks
    console.print("\x1b[1;35m--- INSTALLED UPGRADES ---\x1b[0m\r\n");
    
    var perks = pdata.perks || {};
    var tires = perks.reinforcedTires || 0;
    var turbo = perks.turboBoost || 0;
    var repair = perks.quickRepair || 0;
    var lucky = perks.luckyPass || 0;
    var steady = perks.steadyHands || 0;
    var weapon = perks.weaponUpgrade || 0;
    
    // Calculate actual stats
    var maxDamage = 50 + (tires * 10);
    var boostPower = 100 + Math.floor(turbo * 15);
    var ammoCapacity = 10 + (weapon * 5);
    
    console.print("\x1b[1;36m  Reinforced Tires\x1b[0m   ");
    console.print("[" + repeatChar("\x1b[1;32m*\x1b[0m", tires) + repeatChar("-", 3 - tires) + "] ");
    console.print("\x1b[1;30m(Max Damage: " + maxDamage + ")\x1b[0m\r\n");
    
    console.print("\x1b[1;36m  Turbo Boost\x1b[0m        ");
    console.print("[" + repeatChar("\x1b[1;33m*\x1b[0m", turbo) + repeatChar("-", 3 - turbo) + "] ");
    console.print("\x1b[1;30m(Boost Power: " + boostPower + "%)\x1b[0m\r\n");
    
    console.print("\x1b[1;36m  Quick Repair\x1b[0m       ");
    console.print("[" + repeatChar("\x1b[1;32m*\x1b[0m", repair) + repeatChar("-", 3 - repair) + "] ");
    if(repair > 0) {
        console.print("\x1b[1;30m(Heals " + repair + " damage/5sec)\x1b[0m\r\n");
    } else {
        console.print("\x1b[1;30m(None)\x1b[0m\r\n");
    }
    
    console.print("\x1b[1;36m  Lucky Pass\x1b[0m         ");
    console.print("[" + repeatChar("\x1b[1;33m*\x1b[0m", lucky) + repeatChar("-", 3 - lucky) + "] ");
    var passBonus = 10 + (lucky * 5);
    console.print("\x1b[1;30m(+" + passBonus + " pts per pass)\x1b[0m\r\n");
    
    console.print("\x1b[1;36m  Steady Hands\x1b[0m       ");
    console.print("[" + repeatChar("\x1b[1;36m*\x1b[0m", steady) + repeatChar("-", 3 - steady) + "] ");
    if(steady > 0) {
        console.print("\x1b[1;30m(Smoother steering)\x1b[0m\r\n");
    } else {
        console.print("\x1b[1;30m(Standard)\x1b[0m\r\n");
    }
    
    console.print("\x1b[1;36m  Weapon Upgrade\x1b[0m     ");
    console.print("[" + repeatChar("\x1b[1;31m*\x1b[0m", weapon) + repeatChar("-", 3 - weapon) + "] ");
    console.print("\x1b[1;30m(Ammo: " + ammoCapacity + " rounds)\x1b[0m\r\n\r\n");
    
    // Achievements
    console.print("\x1b[1;35m--- ACHIEVEMENTS ---\x1b[0m\r\n");
    var ach = pdata.achievements || {};
    var achCount = 0;
    if(ach.firstWin) achCount++;
    if(ach.perfectRun) achCount++;
    if(ach.speedDemon) achCount++;
    if(ach.sharpshooter) achCount++;
    if(ach.survivor) achCount++;
    if(ach.levelTen) achCount++;
    if(ach.allTracksUnlocked) achCount++;
    
    console.print("\x1b[1;37m  Unlocked: \x1b[1;33m" + achCount + " / 7\x1b[0m\r\n\r\n");
    
    if(ach.firstWin) console.print("\x1b[1;32m  +\x1b[0m First Victory\r\n");
    else console.print("\x1b[1;30m +\x1b[0m First Victory \x1b[1;30m(Complete your first race)\x1b[0m\r\n");
    
    if(ach.perfectRun) console.print("\x1b[1;32m  +\x1b[0m Perfect Drive\r\n");
    else console.print("\x1b[1;30m +\x1b[0m Perfect Drive \x1b[1;30m(Complete with 0 damage)\x1b[0m\r\n");
    
    if(ach.speedDemon) console.print("\x1b[1;32m  +\x1b[0m Speed Demon\r\n");
    else console.print("\x1b[1;30m +\x1b[0m Speed Demon \x1b[1;30m(Record time)\x1b[0m\r\n");
    
    if(ach.sharpshooter) console.print("\x1b[1;32m  +\x1b[0m Sharpshooter\r\n");
    else console.print("\x1b[1;30m +\x1b[0m Sharpshooter \x1b[1;30m(Fire 50 shots)\x1b[0m\r\n");
    
    if(ach.survivor) console.print("\x1b[1;32m  +\x1b[0m Survivor\r\n");
    else console.print("\x1b[1;30m +\x1b[0m Survivor \x1b[1;30m(Finish barely alive)\x1b[0m\r\n");
    
    if(ach.levelTen) console.print("\x1b[1;32m  +\x1b[0m Veteran Racer\r\n");
    else console.print("\x1b[1;30m +\x1b[0m Veteran Racer \x1b[1;30m(Reach level 10)\x1b[0m\r\n");
    
    if(ach.allTracksUnlocked) console.print("\x1b[1;32m  +\x1b[0m Track Master\r\n");
    else console.print("\x1b[1;30m +\x1b[0m Track Master \x1b[1;30m(Unlock all tracks)\x1b[0m\r\n");
    
    // Unlocked tracks
    console.print("\r\n\x1b[1;35m--- UNLOCKED TRACKS ---\x1b[0m\r\n");
    var unlockedCount = (pdata.unlockedTracks || ["neon-1"]).length;
    var allTracks = loadTracks();
    console.print("\x1b[1;37m  " + unlockedCount + " / " + allTracks.length + " tracks unlocked\x1b[0m\r\n\r\n");
    
    console.print("\x1b[1;36m\x1b[0m\r\n");
    console.print("\x1b[1;37mPress any key to return to menu...\x1b[0m\r\n");
    console.getkey();
}

function showPerkMenu(pdata) {
    while(pdata.perkPoints > 0 && bbs.online) {
        console.clear();
        console.print("\x1b[1;36m========================================\r\n");
        console.print("\x1b[1;33m          UPGRADE PERKS                 \r\n");
        console.print("\x1b[1;36m========================================\x1b[0m\r\n\r\n");
        console.print("\x1b[1;37mLevel: " + pdata.level + " | Perk Points Available: \x1b[1;33m" + pdata.perkPoints + "\x1b[0m\r\n\r\n");
        
        console.print("\x1b[1;32m1)\x1b[0;37m Reinforced Tires   [" + pdata.perks.reinforcedTires + "/3] - +10 max damage per level\r\n");
        console.print("\x1b[1;32m2)\x1b[0;37m Turbo Boost        [" + pdata.perks.turboBoost + "/3] - +15% boost speed per level\r\n");
        console.print("\x1b[1;32m3)\x1b[0;37m Quick Repair       [" + pdata.perks.quickRepair + "/3] - Heal damage over time\r\n");
        console.print("\x1b[1;32m4)\x1b[0;37m Lucky Pass         [" + pdata.perks.luckyPass + "/3] - +5 bonus points per level\r\n");
        console.print("\x1b[1;32m5)\x1b[0;37m Steady Hands       [" + pdata.perks.steadyHands + "/3] - Better steering control\r\n");
        console.print("\x1b[1;32m6)\x1b[0;37m Weapon Upgrade     [" + (pdata.perks.weaponUpgrade || 0) + "/3] - +5 ammo capacity per level\r\n");
        console.print("\x1b[1;31mQ)\x1b[0;37m Save and Exit\r\n\r\n");
        console.print("\x1b[1;36mSelect:\x1b[0m ");
        
        var sel = console.getkey();
        if(!sel) break;
        sel = String(sel).toUpperCase();
        
        if(sel === "Q") break;
        
        var perkKey = null;
        var perkName = "";
        
        if(sel === "1") { perkKey = "reinforcedTires"; perkName = "Reinforced Tires"; }
        else if(sel === "2") { perkKey = "turboBoost"; perkName = "Turbo Boost"; }
        else if(sel === "3") { perkKey = "quickRepair"; perkName = "Quick Repair"; }
        else if(sel === "4") { perkKey = "luckyPass"; perkName = "Lucky Pass"; }
        else if(sel === "5") { perkKey = "steadyHands"; perkName = "Steady Hands"; }
        else if(sel === "6") { perkKey = "weaponUpgrade"; perkName = "Weapon Upgrade"; }
        
        if(perkKey && pdata.perks[perkKey] < 3) {
            pdata.perks[perkKey]++;
            progression_upgradePerk(pdata, perkKey);
            pdata.perkPoints--;
            savePlayer(pdata.userNumber, pdata);
            console.print("\r\n\x1b[1;32m+ " + perkName + " upgraded!\x1b[0m\r\n");
            mswait(1000);
        } else if(perkKey) {
            console.print("\r\n\x1b[1;31m- Perk already maxed!\x1b[0m\r\n");
            mswait(1000);
        }
    }
}

function showHUD(gameState) {
    // Weather
    console.print(weather_getHUDString());

    // Power-ups inventory/status
    var pustr = JSON.stringify(powerups_getHUDStatus());
    console.print("Power-Ups: " + pustr);

    // Progression XP/level/perks
    console.print(progression_getHUDString(pdata));

    // Track environment/hazards
    console.print(trackfeatures_getHUDString());

    // Economy/currency
    console.print(economy_getHUDString());

    // Multiplayer/leaderboard
    console.print(multiplayer_getHUDString(track.id));

    // QOL accessibility/settings
    console.print(qol_getHUDString());

    // AI status
    console.print(ai_getHUDString());
}

function carCustomizationMenu(pdata) {
    console.clear();
    console.print("Car Customization:\n");
    console.print("1) Unlock Chrome Paint\n");
    console.print("2) Add 'Super Charger' to garage\n");
    console.print("3) Join team 'Night Owls'\n");
    console.print("4) Enable Practice Mode\n");
    console.print("Q) Quit\n");
    console.print("Select: ");
    var sel = console.getkey();
    sel = String(sel).toUpperCase();

    switch(sel) {
        case "1":
            progression_unlockItem(pdata, "paintJobs", 2); // Index 2 is Chrome
            console.print("Paint job unlocked!\n");
            break;
        case "2":
            economy_addCarToGarage({ id: "racecar4", name: "Super Charger", upgrades: [] });
            console.print("Super Charger added to garage!\n");
            break;
        case "3":
            multiplayer_joinTeam(pdata.alias, "Night Owls");
            console.print("Joined the Night Owls team!\n");
            break;
        case "4":
            qol_enablePracticeMode();
            qol_enableTutorialMode();
            console.print("Practice or tutorial mode enabled!\n");
            break;
        case "Q":
            return;
    }
    mswait(1000);
}

function endRace(raceResult, track, pdata) {
    var newAchievements = progression_checkAchievements(pdata, raceResult, track);
    showAchievements(newAchievements, pdata);

    var xpGained = calculateXPGain(raceResult, track, pdata);
    var levelsGained = progression_awardXP(pdata, xpGained);

    economy_earn(raceResult.score);
    multiplayer_updateLeaderboard(track.id, pdata.alias, raceResult.timeMs);
    multiplayer_recordGhost(pdata, raceResult);

    savePlayer(pdata.userNumber, pdata);
}

// After race ends or in stats/performance menu
qol_showAnalytics({
    avgSpeed: avgSpeed, // you calculate during race
    maxCombo: maxCombo, // e.g. from combo system
    hitRate: shotsHit / Math.max(1, shotsThisRace),
    favoriteTrack: pdata.favoriteTrack || track.name
}, console);

qol_showPerformanceGraph(speedHistory, console); // speedHistory: array from race

/* ---------- Main menu ---------- */
function mainMenu(){
    ensureDirs();
    ensureSampleTracks();

    var tracks = loadTracks();
    if(!tracks || tracks.length === 0){
        tracks = [ 
            race.sampleTrack("neon-1","Neon Loop",60,3,[{segment:20,lane:0},{segment:40,lane:2}]), 
            race.sampleTrack("neon-2","Neon Circuit",90,4,[{segment:30,lane:1},{segment:60,lane:2}]) 
        ];
    }

    var userNumber = (user && user.number) ? user.number : 9999;
    var pdata = loadPlayer(userNumber);
    pdata.alias = pdata.alias || ((user && user.alias) ? user.alias : "Guest");

    // Display welcome.ans ONCE at the beginning
    console.clear();
    var welcomePath = null;
    var welcomeCandidates = [
        BASE_DIR + "welcome.ans",
        BASE_DIR + "art\\welcome.ans",
        BASE_DIR + "..\\art\\welcome.ans",
        BASE_DIR + "..\\welcome.ans"
    ];
    
    for(var i = 0; i < welcomeCandidates.length; i++){
        if(file_exists(welcomeCandidates[i])){
            welcomePath = welcomeCandidates[i];
            break;
        }
    }
    
    if(welcomePath){
        try{
            console.clear();
            console.home();
            console.printfile(welcomePath);
        }catch(e){
            try{
                var f = new File(welcomePath);
                if(f.open("rb")){
                    console.clear();
                    console.home();
                    var content = f.read();
                    f.close();
                    console.write(content);
                }
            }catch(e2){
                // Just continue if both fail
            }
        }
        
        console.crlf();
        console.crlf();
        console.print("Press any key to continue...");
        console.getkey();
    }

    // Main menu loop
    var running = true;
    while(running && bbs.online && !js.terminated){
        console.clear();
        
        // Display menu.ans if it exists
        var introPath = null;
        var introCandidates = [
            BASE_DIR + "menu.ans",
            BASE_DIR + "art\\menu.ans",
            BASE_DIR + "..\\menu.ans"
        ];
        for(var i=0; i<introCandidates.length; i++){
            if(file_exists(introCandidates[i])){
                introPath = introCandidates[i];
                break;
            }
        }
        
        if(introPath){
            try{
                console.printfile(introPath);
            }catch(e){
                try{
                    var f = new File(introPath);
                    if(f.open("r")){
                        var line;
                        while((line = f.readln()) !== null){
                            console.print(line + "\r\n");
                        }
                        f.close();
                    }
                }catch(e2){
                    console.print("========================================\r\n");
                    console.print("          A-NET RACING v1.0             \r\n");
                    console.print("========================================\r\n\r\n");
                }
            }
        } else {
            console.print("========================================\r\n");
            console.print("          A-NET RACING v1.0             \r\n");
            console.print("========================================\r\n\r\n");
        }
        
        // Main Menu
        console.print("\x1b[1;37mWelcome, \x1b[1;36m" + pdata.alias + "\x1b[1;37m! [Level " + pdata.level + "]\x1b[0m\r\n\r\n");
        console.print("\x1b[1;36m1)\x1b[1;37m Your Car\x1b[0m\r\n");
        console.print("\x1b[1;31m2)\x1b[1;37m Start Race\x1b[0m\r\n");
        console.print("\x1b[1;34m3)\x1b[1;37m Leaderboards\x1b[0m\r\n");
        console.print("\x1b[1;33m4)\x1b[1;37m My Best Times\x1b[0m\r\n");
        console.print("\x1b[1;35m5)\x1b[1;37m Upgrade Perks " + (pdata.perkPoints > 0 ? "[\x1b[1;33m" + pdata.perkPoints + " pts\x1b[1;35m]" : "") + "\x1b[0m\r\n");
        console.print("\x1b[1;32m6)\x1b[1;37m Help\x1b[0m\r\n");
        console.print("\x1b[1;31m7)\x1b[1;37m Car Customization\x1b[0m\r\n");
        console.print("\x1b[1;31mQ)\x1b[1;37m Quit\x1b[0m\r\n\r\n");
        console.print("\x1b[1;36mSelect:\x1b[0m ");
        
        var sel = console.getkey();
        if(!sel) sel = "Q";
        sel = String(sel).toUpperCase();
        
        switch(sel){
            case "1":
                showYourCar(pdata);
                break;
            case "2":
                var chosenCarFile = chooseCar(pdata);
                chooseTrackAndStart(tracks, pdata, chosenCarFile);
                break;
            case "3": 
                showLeaderboards(tracks);
                console.print(multiplayer_getHUDString(track.id));
                console.print(multiplayer_getTeams());
                break;
            case "4": 
                showMyBest(pdata, tracks); 
                break;
            case "5":
                if(pdata.perkPoints > 0) {
                    showPerkMenu(pdata);
                } else {
                    console.print("\r\n\x1b[1;33mNo perk points available. Level up to earn more!\x1b[0m\r\n");
                    console.print("Press any key...\r\n");
                    console.getkey();
                }
                break;
            case "6": //6 or H for help menu
            case "H":
                showHelp(); 
                break;
            case "7": //car customization
                carCustomizationMenu(pdata);
                break;
            case "8": // boss race hidden
                ai_spawnBossRace("RIVAL 9000");
                console.print(ai_getBossStatus());
                mswait(1000);
                break;
            case "Q": 
            case "q":
                running = false; 
                break;
            default: 
                console.print("Invalid selection. Press any key...\r\n");
                console.getkey();
                break;
        }
    }

    console.clear();
    
    // Display scores.ans on exit if it exists
    var scoresPath = BASE_DIR + "scores.ans";
    
    if(file_exists(scoresPath)){
        try{
            console.clear();
            console.home();
            console.printfile(scoresPath);
            console.getkey();
        }catch(e){
            try{
                var f = new File(scoresPath);
                if(f.open("r")){
                    var content = f.read();
                    f.close();
                    console.print(content);
                    console.getkey();
                }
            }catch(e2){
                console.print("========================================\r\n");
                console.print("     Thanks for playing A-Net Racing!   \r\n");
                console.print("========================================\r\n");
            }
        }
    } else {
        console.print("========================================\r\n");
        console.print("     Thanks for playing A-Net Racing!   \r\n");
        console.print("========================================\r\n");
    }
}

/* ---------- Entry point ---------- */
function main(){
    try{
        mainMenu();
    }catch(err){
        try{ 
            console.print("\r\n\r\nFatal error: " + (err && err.toString ? err.toString() : String(err)) + "\r\n");
            if(err && err.stack) console.print("Stack: " + err.stack + "\r\n");
        }catch(x){}
    }
}

main();
