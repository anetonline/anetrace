/* race_logic.js - small helper for anetrace / Synchronet 3.20
 *
 * Exports:
 *  - formatTime(ms) -> "MM:SS.xx"
 *  - sampleTrack(id,name,lengthSeconds,lanes,obstacles)
 *
 * Works as module.exports if module exists, otherwise attaches to global this.race
 */

(function(){
    "use strict";

    function pad(n) { return (n < 10 ? '0' + n : '' + n); }

    function formatTime(ms) {
        var s = Math.floor(ms / 1000);
        var mm = Math.floor(s / 60);
        var ss = s % 60;
        var rem = ms % 1000;
        return pad(mm) + ':' + pad(ss) + '.' + Math.floor(rem / 10);
    }

    function sampleTrack(id, name, lengthSeconds, lanes, obstacles) {
        // Convert lengthSeconds to segments for the segment-based runner
        var segments = Math.max(20, Math.round((lengthSeconds / 60) * 120));
        return {
            id: id,
            name: name,
            length: segments,
            lanes: lanes,
            obstacles: obstacles || []
        };
    }

    var exportsObj = {
        formatTime: formatTime,
        sampleTrack: sampleTrack
    };

    // CommonJS support when available
    try {
        if (typeof module !== "undefined" && module && typeof module.exports !== "undefined") {
            module.exports = exportsObj;
        } else {
            // attach to global (so code using `race.formatTime` will work)
            this.race = exportsObj;
        }
    } catch (e) {
        // best-effort fallback
        this.race = exportsObj;
    }
})();
