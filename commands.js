/* commands.js - Synchronet 3.20 compatible admin helper
   - Uses js.exec_dir and Synchronet File / file_exists / directory listing helpers
   - ES5 style and defensive
   Usage: require('./commands.js').listPlayers();
*/

load("sbbsdefs.js");

var DATA_DIR = (typeof js !== "undefined" && js.exec_dir) ? js.exec_dir + "anetrace_data\\" : ".\\anetrace_data\\";
var PLAYERS_DIR = DATA_DIR + "players\\";

// Ensure paths exist (mkdir is provided by Synchronet)
function ensureDirs() {
    try { if (!file_exists(DATA_DIR)) mkdir(DATA_DIR); } catch (e) {}
    try { if (!file_exists(PLAYERS_DIR)) mkdir(PLAYERS_DIR); } catch (e) {}
}

function readJsonFile(fp) {
    try {
        if (!file_exists(fp)) return null;
        var f = new File(fp);
        if (!f.open("r")) return null;
        var raw = f.readAll().join("");
        f.close();
        return JSON.parse(raw);
    } catch (e) { return null; }
}

function listPlayers() {
    ensureDirs();
    var out = [];
    try {
        // directory() returns an array of filenames in the folder (Synchronet)
        var files = directory(PLAYERS_DIR) || [];
        for (var i = 0; i < files.length; i++) {
            var fn = files[i];
            if (!fn) continue;
            if (fn.indexOf('player-') === 0 && fn.slice(-5).toLowerCase() === '.json') {
                try {
                    var data = readJsonFile(PLAYERS_DIR + fn);
                    if (data) out.push(data);
                } catch (e) {
                    // ignore corrupt player file
                }
            }
        }
    } catch (e) {
        try { bbs.log("error", "commands.listPlayers failure: " + e); } catch (x) {}
    }
    return out;
}

exports.listPlayers = listPlayers;
