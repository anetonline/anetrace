// ==========================
// weather.js
// ==========================
// Implements advanced weather system for A-Net Racing.

// Supported weather types
var weatherTypes = ['Clear', 'Rain', 'Fog', 'Night', 'Ice'];
var currentWeather = 'Clear';

// For track-specific weather seeding (so the same track ID gives same weather)
function weather_setWeather(trackIdOrSeed) {
    var seed = 0;
    if (trackIdOrSeed) {
        var s = String(trackIdOrSeed);
        for (var i = 0; i < s.length; i++) seed += s.charCodeAt(i);
    } else {
        seed = Date.now();
    }
    var idx = Math.abs(seed) % weatherTypes.length;
    currentWeather = weatherTypes[idx];
    // Optionally, display message in-game
    // e.g. console.print("Weather set: " + currentWeather);
}

function weather_getCurrent() {
    return currentWeather;
}

// Effects: called every tick/frame in race loop
function weather_applyEffects(gameState) {
    // gameState is an object: { speed, tireDamage, ... }
    if (currentWeather === 'Rain') {
        // Reduced grip/steering, slight random slow
        gameState.speed *= 0.94;
        // Could add: "slip chance"
    }
    else if (currentWeather === 'Fog') {
        // Reduced visibility -- pass a flag to rendering
        gameState.foggy = true;
    }
    else if (currentWeather === 'Night') {
        // Hud displays low visibility; optionally decrease "seeing obstacles"
        gameState.night = true;
    }
    else if (currentWeather === 'Ice') {
        // Random slip/skid: chance of major speed reduction
        if (Math.random() < 0.03) {
            gameState.speed *= 0.6;
            gameState.tireDamage = (gameState.tireDamage || 0) + 2;
            gameState.icySlip = true;
        }
        // Optionally show "Slipped on ice!"
    }
    // Clear: no extra effect
}

// For HUD: returns colored/weather-icon display
function weather_getHUDString() {
    var icon = '';
    var desc = '';
    switch (currentWeather) {
        case "Clear":  icon = '\x1b[1;32m☀️\x1b[0m '; desc = "Clear"; break;
        case "Rain":   icon = '\x1b[1;34m🌧️\x1b[0m '; desc = "Rain"; break;
        case "Fog":    icon = '\x1b[1;37m🌫️\x1b[0m '; desc = "Fog"; break;
        case "Night":  icon = '\x1b[1;30m🌑\x1b[0m '; desc = "Night"; break;
        case "Ice":    icon = '\x1b[1;36m❄️\x1b[0m '; desc = "Ice"; break;
    }
    return icon + desc;
}

/*
Usage:
- At race start: weather_setWeather(track.id)
- Each frame: weather_applyEffects(gameState)
- For HUD: weather_getHUDString()
*/