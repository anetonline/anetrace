(function(){
/* car_renderer.js
 * Helpers to load an ANSI car sprite and render a scrolling track + car HUD.
 * Designed for Synchronet 3.20 (uses File, file_exists, mkdir, js.exec_dir).
 *
 * Usage:
 *   var carRenderer = require('./car_renderer.js');
 *   var car = carRenderer.loadCarAnsi(js.exec_dir + "art\\racecar1.ans"); // returns array of lines or null
 *   // in your update loop:
 *   trackOffset = trackOffset + 1; // advance to animate
 *   carRenderer.renderTrackWithCar(track, segment, lane, boost, elapsed, car, trackOffset);
 */

"use strict";

function safeReadAnsiFile(fp) {
    try {
        if (!file_exists(fp)) return null;
        var f = new File(fp);
        if (!f.open("r")) return null;
        var lines = f.readAll();
        f.close();
        // readAll returns array of lines already; normalize EOLs
        for (var i=0;i<lines.length;i++) {
            // ensure string
            lines[i] = String(lines[i]);
        }
        return lines;
    } catch (e) {
        try { if (typeof bbs !== 'undefined') bbs.log('error', 'car_renderer safeReadAnsiFile error: ' + e); } catch(x) {}
        return null;
    }
}

// Helper: compute maximum line length of ANSI sprite (approx)
function maxLineLen(lines) {
    if (!lines || !lines.length) return 0;
    var m = 0;
    for (var i=0;i<lines.length;i++) {
        if (lines[i].length > m) m = lines[i].length;
    }
    return m;
}

// Render a simple vertical-scrolling track and draw the ANSI car centered under it.
// Parameters:
// - track: object with lanes, length, obstacles[] {segment, lane}
// - segment: current player segment index (progress)
// - lane: current player lane index
// - boost: number 0-100 for boost meter (will be shown)
// - elapsed: ms elapsed (for time display)
// - carAnsiLines: array of ANSI lines (or null)
// - offset: integer offset that increments each tick to animate movement
// - opts: optional settings {width:cols, lookahead:rows}
function renderTrackWithCar(track, segment, lane, boost, elapsed, carAnsiLines, offset, opts) {
    opts = opts || {};
    var termCols = (typeof console !== "undefined" && typeof console.screen_columns === "number" && console.screen_columns > 0) ? console.screen_columns : 80;
    var contentWidth = Math.max(40, (opts.width || termCols));
    var lookahead = (typeof opts.lookahead === 'number') ? opts.lookahead : 10;

    // Build a simple track surface width
    // We render lanes as groups like: | [ ] [ ] [ ] | with side edges
    var laneWidth = 3; // each lane displays as [ ] or [X]
    var trackInnerWidth = track.lanes * laneWidth;
    var sidePadding = Math.max(2, Math.floor((contentWidth - (trackInnerWidth + 2)) / 2)); // 2 for left/right wall

    // Header line: track name + time
    try {
        console.clear();
    } catch (e) {}

    console.print(track.name + '   Time: ' + (typeof elapsed === 'number' ? formatMillis(elapsed) : '') + '\r\n');

    // Draw lookahead rows (the moving road)
    for (var s = 0; s < lookahead; s++) {
        var segIndex = segment + s + offset;
        // Build row string
        var row = "";
        // left padding
        row += repeat(' ', sidePadding);
        // left wall
        row += '|';
        // lanes
        for (var l = 0; l < track.lanes; l++) {
            // determine if an obstacle exists at this world segment and lane
            var hasObs = false;
            if (track.obstacles && track.obstacles.length) {
                for (var oi = 0; oi < track.obstacles.length; oi++) {
                    var o = track.obstacles[oi];
                    // obstacles' segment indexes are in world coordinates; compare to segIndex (approx)
                    if (o.segment === segIndex && o.lane === l) { hasObs = true; break; }
                }
            }
            if (hasObs) row += '[X]';
            else row += '[ ]';
        }
        // right wall
        row += '|';
        console.print(row + '\r\n');
    }

    // Draw boost meter line
    var meterBlocks = Math.ceil((boost || 0) / 10);
    var meter = "[" + repeat('#', meterBlocks).padEnd(10, ' ') + "]";
    console.print(repeat(' ', sidePadding) + "Boost: " + meter + '\r\n');

    // Render car ANSI sprite below the track, centered within contentWidth
    if (carAnsiLines && carAnsiLines.length) {
        var carW = maxLineLen(carAnsiLines);
        // If carW > contentWidth, we allow overflow; otherwise center
        var leftPad = Math.max(0, Math.floor((contentWidth - carW) / 2));
        for (var ci = 0; ci < carAnsiLines.length; ci++) {
            var line = carAnsiLines[ci];
            // Ensure string
            if (typeof line !== 'string') line = String(line || '');
            console.print(repeat(' ', leftPad) + line + '\r\n');
        }
    } else {
        // simple ascii car fallback centered
        var carStr = '  __/\\__ ';
        var carPad = Math.max(0, Math.floor((contentWidth - carStr.length) / 2));
        console.print(repeat(' ', carPad) + carStr + '\r\n');
        console.print(repeat(' ', carPad) + '  (o--o)  ' + '\r\n');
    }
}

// Utility: repeat char n times
function repeat(ch, n) { var s=""; for (var i=0;i<n;i++) s+=ch; return s; }

// Minimal time formatter for header (MM:SS.xx)
function formatMillis(ms) {
    if (!ms && ms !== 0) return "";
    var s = Math.floor(ms / 1000);
    var mm = Math.floor(s / 60);
    var ss = s % 60;
    var rem = ms % 1000;
    return (mm < 10 ? '0' + mm : '' + mm) + ':' + (ss < 10 ? '0' + ss : '' + ss) + '.' + Math.floor(rem/10);
}

// Public exports (CommonJS or attach to global)
var exportsObj = {
    loadCarAnsi: function(fp) {
        return safeReadAnsiFile(fp);
    },
    renderTrackWithCar: renderTrackWithCar
};

try { if (typeof module !== "undefined" && module && typeof module.exports !== "undefined") module.exports = exportsObj; else this.carRenderer = exportsObj; } catch (e) { this.carRenderer = exportsObj; }

})();