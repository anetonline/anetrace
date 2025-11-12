/* service.js
 *
 * InterBBS JSON service wrapper (ES5 style)
 * - Reads server.ini for server_url
 * - Exposes:
 *    postRun(runObj, callback)
 *    getLeaderboard(trackId, callback)
 *
 * Expected remote endpoints:
 *  POST /api/runs     -> accepts { trackId, userNumber, alias, time, ghost }
 *  GET  /api/leaderboard/:trackId -> returns JSON array
 */

var fs = require('fs');
var urlmod = require('url');
var http = require('http');
var https = require('https');
var path = require('path');

var INI_PATH = path.join(path.dirname(module.filename), '..', 'server.ini');

function readConfig() {
    var cfg = { server_url: null };
    try {
        if (!fs.existsSync(INI_PATH)) return cfg;
        var raw = fs.readFileSync(INI_PATH, 'utf8');
        var lines = raw.split(/\r?\n/);
        for (var i = 0; i < lines.length; i++) {
            var ln = lines[i].trim();
            if (!ln || ln.charAt(0) === ';' || ln.charAt(0) === '#') continue;
            var kv = ln.split('=');
            if (kv.length >= 2) {
                var k = kv[0].trim().toLowerCase();
                var v = kv.slice(1).join('=').trim();
                if (k === 'server_url') cfg.server_url = v;
            }
        }
    } catch (e) { if (typeof bbs !== 'undefined') bbs.log('error', 'service.readConfig: ' + e); }
    return cfg;
}

function httpRequest(urlStr, method, bodyObj, cb) {
    try {
        var parsed = urlmod.parse(urlStr);
        var isHttps = parsed.protocol === 'https:';
        var opts = {
            hostname: parsed.hostname,
            port: parsed.port || (isHttps ? 443 : 80),
            path: parsed.path,
            method: method || 'GET',
            headers: {
                'User-Agent': 'chickendelivery/1.0',
                'Accept': 'application/json'
            },
            timeout: 8000
        };
        var bodyStr = null;
        if (bodyObj) {
            bodyStr = JSON.stringify(bodyObj);
            opts.headers['Content-Type'] = 'application/json';
            opts.headers['Content-Length'] = Buffer.byteLength(bodyStr, 'utf8');
        }
        var transport = isHttps ? https : http;
        var req = transport.request(opts, function(res) {
            var chunks = [];
            res.on('data', function(c) { chunks.push(c); });
            res.on('end', function() {
                var raw = Buffer.concat(chunks).toString('utf8');
                var parsedJson = null;
                try { parsedJson = JSON.parse(raw); } catch (e) {}
                cb(null, { status: res.statusCode, body: parsedJson || raw });
            });
        });
        req.on('error', function(err) { cb(err); });
        req.on('timeout', function() { req.abort(); cb(new Error('timeout')); });
        if (bodyStr) req.write(bodyStr);
        req.end();
    } catch (e) {
        cb(e);
    }
}

function postRun(runObj, cb) {
    var cfg = readConfig();
    if (!cfg.server_url) return cb(new Error('no server_url configured (edit server.ini)'));
    var url = cfg.server_url;
    if (url.substr(-1) === '/') url = url.slice(0, -1);
    url = url + '/api/runs';
    httpRequest(url, 'POST', runObj, function(err, res) {
        if (err) return cb(err);
        if (!res || res.status !== 200) return cb(new Error('unexpected status ' + (res && res.status)));
        return cb(null, res.body);
    });
}

function getLeaderboard(trackId, cb) {
    var cfg = readConfig();
    if (!cfg.server_url) return cb(new Error('no server_url configured (edit server.ini)'));
    var url = cfg.server_url;
    if (url.substr(-1) === '/') url = url.slice(0, -1);
    url = url + '/api/leaderboard/' + encodeURIComponent(trackId);
    httpRequest(url, 'GET', null, function(err, res) {
        if (err) return cb(err);
        if (!res || res.status !== 200) return cb(new Error('unexpected status ' + (res && res.status)));
        return cb(null, res.body);
    });
}

module.exports = {
    postRun: postRun,
    getLeaderboard: getLeaderboard,
    readConfig: readConfig
};