// ===============================
// gameplay_mechanics.js
// ===============================
// Entry point for enhanced gameplay features: delegates to all subsystems.
//
// All system "hook functions" for power-ups, hazards, weather, progression, etc.
// Loads and links to:
//   - powerups.js
//   - weather.js
//   - progression.js
//   - trackfeatures.js
//   - multiplayer.js
//   - economy.js
//   - qol.js
//   - ai.js

load("powerups.js");
load("weather.js");
load("progression.js");
load("trackfeatures.js");
load("multiplayer.js");
load("economy.js");
load("qol.js");
load("ai.js");

// Example global functions for orchestration:
function gameplay_setWeather(trackId) {
    weather_setWeather(trackId);
}

function gameplay_spawnPowerUps() {
    powerups_spawnAll();
}

function gameplay_loadTrack(type) {
    trackfeatures_loadTrack(type);
}

// Many more "glue" functions can be exposed here according to your preferred API.
// ...