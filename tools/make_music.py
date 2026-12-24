#!/usr/bin/env python3
"""ANetRACE soundtrack: four original pieces, written as notation here and
turned into Standard MIDI Files (format 1) embedded in src/music_data.c.
SyncTERM 2.0 plays them through its MIDI synth, looping each track.

    python3 tools/make_music.py          (rewrites src/music_data.c)
    python3 tools/make_music.py --mid D  (also writes the .mid files to D, to listen)

Notation: "D5/2" = note D octave 5 for 2 eighths; "r/2" a rest; chords are
lists. Octave 4 starts at middle C (MIDI 60).  Every bar is checked to add up
to eight eighths."""
import sys, os


PPQ = 96
EIGHTH = PPQ // 2
NOTES = {'C': 0, 'D': 2, 'E': 4, 'F': 5, 'G': 7, 'A': 9, 'B': 11}


def pitch(n):
    base = NOTES[n[0]]
    i = 1
    while n[i] in '#b':
        base += 1 if n[i] == '#' else -1
        i += 1
    return 12 * (int(n[i:]) + 1) + base


def parse(seq):
    """'D5/2 E5/1 r/1 [D4,F#4,A4]/8' -> [(pitches, eighths)]"""
    out = []
    for tok in seq.split():
        what, dur = tok.split('/')
        if what == 'r':
            out.append(([], float(dur)))
        elif what.startswith('['):
            out.append(([pitch(p) for p in what[1:-1].split(',')], float(dur)))
        else:
            out.append(([pitch(what)], float(dur)))
    return out


def vlq(v):
    b = [v & 0x7F]
    v >>= 7
    while v:
        b.insert(0, (v & 0x7F) | 0x80)
        v >>= 7
    return bytes(b)


def track(events):
    """events: (tick, priority, bytes) -> MTrk chunk"""
    events.sort(key=lambda e: (e[0], e[1]))
    data, now = b'', 0
    for t, _, ev in events:
        data += vlq(t - now) + ev
        now = t
    data += vlq(0) + b'\xff\x2f\x00'
    return b'MTrk' + len(data).to_bytes(4, 'big') + data


def voice(seq, ch, program, vel, gate=0.9, repeat=1):
    ev = [(0, 0, bytes([0xC0 | ch, program]))]
    t = 0
    for _ in range(repeat):
        for ps, d in parse(seq):
            length = int(d * EIGHTH)
            for p in ps:
                ev.append((t, 2, bytes([0x90 | ch, p, vel])))
                ev.append((t + max(1, int(length * gate)), 1, bytes([0x80 | ch, p, 0])))
            t += length
    return ev, t


def drums(pattern, bars, vel=90):
    """pattern: {note: 'x...x...'} one char per sixteenth, 16 per bar"""
    ev, s = [], PPQ // 4
    for bar in range(bars):
        for note, pat in pattern.items():
            for i, c in enumerate(pat):
                if c in 'xX':
                    t = (bar * 16 + i) * s
                    v = vel if c == 'x' else min(127, vel + 25)
                    ev.append((t, 2, bytes([0x99, note, v])))
                    ev.append((t + s // 2, 1, bytes([0x89, note, 0])))
    return ev


def song(bpm, parts, length):
    tempo = int(60_000_000 / bpm)
    head = [(0, 0, b'\xff\x51\x03' + tempo.to_bytes(3, 'big')), (0, 0, b'\xff\x58\x04\x04\x02\x18\x08')]
    chunks = [track(head)] + [track(p) for p in parts]
    # a silent marker at the very end so every loop is exactly `length` long
    chunks.append(track([(length, 0, b'\xff\x06\x03end')]))
    return b'MThd' + (6).to_bytes(4, 'big') + (1).to_bytes(2, 'big') + len(chunks).to_bytes(2, 'big') + PPQ.to_bytes(2, 'big') + b''.join(chunks)


def arps(chords, pattern):
    """each chord (list of note names) spread as eighths by index pattern"""
    out = []
    for ch in chords:
        for i in pattern:
            out.append(ch[i] + '/1')
    return ' '.join(out)



def bars(seq, n):
    """check a line adds up to n bars of 8 eighths"""
    total = sum(d for _, d in parse(seq))
    if abs(total - n * 8) > 1e-6: sys.exit('a part is %g eighths long, not %d' % (total, n * 8))
    return seq


def chord_line(chords, pattern):
    """a chord per bar, played in the rhythm `pattern` ('x/1 x/1 r/1 ...')"""
    out = []
    for c in chords:
        out.append(' '.join(('[%s]/%s' % (c, d)) if w == 'x' else 'r/%s' % d for w, d in (t.split('/') for t in pattern.split())))
    return ' '.join(out)


def bassline(roots, pattern):
    """per bar: each step is 'r' (root), 'o' (octave up), 'f' (fifth) or '-' (rest), an eighth each"""
    up = lambda n, k: n[:-1] + str(int(n[-1]) + k)
    fifth = {'C': 'G', 'D': 'A', 'E': 'B', 'F': 'C', 'G': 'D', 'A': 'E', 'B': 'F#'}
    out = []
    for r in roots:
        name = r[:-1]; octv = int(r[-1])
        f = fifth[name[0]] + ('b' if name.endswith('b') and name[0] != 'B' else '')
        if name == 'Bb': f = 'F'
        if name == 'B': f = 'F#'
        fo = octv + (1 if 'CDEFGAB'.index(f[0]) < 'CDEFGAB'.index(name[0]) else 0)
        for s in pattern:
            out.append({'r': r + '/1', 'o': up(r, 1) + '/1', 'f': '%s%d/1' % (f, fo), '-': 'r/1'}[s])
    return ' '.join(out)


# ---------------------------------------------------------------- title
# "Carrier Detect" -- E minor, 112 bpm, 16 bars.  Saw lead over electric
# piano arpeggios, a warm pad, a pulsing synth bass and soft drums.
TI_CH = {'Em': ['E3', 'B3', 'E4', 'G4', 'B4'], 'C': ['C3', 'G3', 'C4', 'E4', 'G4'], 'G': ['G2', 'D3', 'G3', 'B3', 'D4'],
         'D': ['D3', 'A3', 'D4', 'F#4', 'A4'], 'Am': ['A2', 'E3', 'A3', 'C4', 'E4'], 'B': ['B2', 'F#3', 'B3', 'D#4', 'F#4']}
TI_PROG = ['Em', 'C', 'G', 'D', 'Em', 'C', 'G', 'D', 'Am', 'Em', 'C', 'D', 'Am', 'Em', 'B', 'B']
TI_MEL = bars('E5/2 G5/2 B5/3 A5/1 '  'G5/2 E5/2 C5/4 '      'D5/2 G5/2 B5/2 D6/2 '  'C6/3 B5/1 A5/4 '
              'B5/2 E6/2 D6/2 B5/2 '  'C6/3 B5/1 G5/4 '      'B5/2 A5/2 G5/2 D5/2 '  'F#5/6 r/2 '
              'A5/2 C6/2 E6/3 D6/1 '  'B5/2 G5/2 E5/4 '      'E5/2 G5/2 C6/2 E6/2 '  'D6/3 C6/1 A5/2 F#5/2 '
              'A5/3 G5/1 E5/2 A5/2 '  'G5/2 B5/2 E6/4 '      'D#6/2 C#6/2 B5/2 A5/2 ' 'F#5/1 G5/1 A5/2 D#5/4', 16)


def title():
    chords = [TI_CH[c] for c in TI_PROG]
    arp = bars(arps(chords, [0, 2, 3, 4, 3, 2, 1, 2]), 16)
    pad = bars(' '.join('[%s]/8' % ','.join(c[1:4]) for c in chords), 16)
    bass = bars(bassline([c[0] for c in chords], 'rrorrrof'), 16)
    beat = {36: 'x.......x.......', 38: '....x.......x...', 42: '..x...x...x...x.'}
    parts = [voice(TI_MEL, 0, 81, 78, 0.9)[0], voice(arp, 1, 4, 58, 0.95)[0], voice(pad, 2, 89, 46, 1.0)[0],
             voice(bass, 3, 38, 84, 0.6)[0], drums(beat, 16, 64)]
    return song(112, parts, 16 * 8 * EIGHTH)


# ---------------------------------------------------------------- race A
# "Redline" -- A minor, 150 bpm, 16 bars.  Distorted power chords, a pick
# bass in eighths, a square lead, four-on-the-floor drums.
RA_PROG = ['A2', 'F2', 'G2', 'E2', 'A2', 'F2', 'G2', 'E2', 'F2', 'G2', 'A2', 'A2', 'F2', 'G2', 'E2', 'E2']
RA_LEAD = bars('A4/1 C5/1 E5/1 A5/1 G5/2 E5/2 '  'F5/2 E5/1 C5/1 A4/4 '   'G4/1 B4/1 D5/1 G5/1 F5/2 D5/2 '  'E5/3 D5/1 B4/2 G#4/2 '
               'A4/1 C5/1 E5/1 A5/1 C6/2 B5/2 '  'A5/2 G5/1 F5/1 C5/4 '   'B4/2 D5/2 G5/2 B5/2 '            'G#5/6 r/2 '
               'A5/2 F5/2 C6/3 A5/1 '            'B5/2 G5/2 D6/4 '        'C6/1 B5/1 A5/2 E5/2 A5/2 '       'C6/3 D6/1 E6/4 '
               'F6/2 E6/1 D6/1 C6/2 A5/2 '       'D6/2 B5/2 G5/4 '        'G#5/2 B5/2 E6/3 D6/1 '           'B5/2 G#5/2 E5/4', 16)


def race_a():
    power = lambda r: '%s,%s%d,%s' % (r, {'A': 'E', 'F': 'C', 'G': 'D', 'E': 'B'}[r[0]], int(r[-1]) + (1 if r[0] in 'FGAB' else 0), r[:-1] + str(int(r[-1]) + 1))
    gtr = bars(chord_line([power(r) for r in RA_PROG], 'x/1 x/1 r/1 x/1 r/1 x/1 x/2'), 16)
    bass = bars(bassline([r[:-1] + str(int(r[-1]) - 1) for r in RA_PROG], 'rrrrorrr'), 16)
    beat = {36: 'x...x...x...x...', 38: '....x.......x...', 42: 'x.x.x.x.x.x.x.x.', 46: '..............x.'}
    parts = [voice(RA_LEAD, 0, 80, 86, 0.85)[0], voice(gtr, 1, 30, 76, 0.8)[0],
             voice(bass, 2, 34, 92, 0.75)[0], drums(beat, 16, 88)]
    return song(150, parts, 16 * 8 * EIGHTH)


# ---------------------------------------------------------------- race B
# "Packet Storm" -- D minor, 160 bpm, 16 bars.  Saw arpeggios, an octave
# synth bass, a brassy lead and a breakbeat.
RB_CH = {'Dm': ['D3', 'A3', 'D4', 'F4', 'A4'], 'Bb': ['Bb2', 'F3', 'Bb3', 'D4', 'F4'], 'C': ['C3', 'G3', 'C4', 'E4', 'G4'],
         'Am': ['A2', 'E3', 'A3', 'C4', 'E4'], 'A': ['A2', 'E3', 'A3', 'C#4', 'E4'], 'Gm': ['G2', 'D3', 'G3', 'Bb3', 'D4']}
RB_PROG = ['Dm', 'Bb', 'C', 'Am', 'Dm', 'Bb', 'C', 'A', 'Gm', 'Bb', 'Dm', 'C', 'Gm', 'Bb', 'A', 'A']
RB_LEAD = bars('D5/2 F5/2 A5/2 D6/2 '      'C6/1 Bb5/1 A5/2 F5/4 '   'E5/2 G5/2 C6/2 E6/2 '   'D6/3 C6/1 A5/4 '
               'F5/1 E5/1 D5/2 A5/2 D6/2 ' 'F6/2 E6/1 D6/1 Bb5/4 '   'C6/2 E6/2 G6/2 E6/2 '   'C#6/6 r/2 '
               'Bb5/2 D6/2 G6/3 F6/1 '     'F6/2 D6/2 Bb5/4 '        'A5/2 D6/2 F6/2 A6/2 '   'G6/3 F6/1 E6/4 '
               'D6/2 Bb5/2 G5/2 Bb5/2 '    'D6/2 F6/2 Bb6/4 '        'A6/2 G6/1 F6/1 E6/2 C#6/2 ' 'E6/2 C#6/2 A5/4', 16)


def race_b():
    chords = [RB_CH[c] for c in RB_PROG]
    arp = bars(arps(chords, [1, 2, 3, 4, 3, 2, 3, 4]), 16)
    bass = bars(bassline([c[0][:-1] + str(int(c[0][-1]) - 1) for c in chords], 'roroforo'), 16)
    beat = {36: 'x.....x...x.....', 38: '....x.......x..x', 42: 'x.x.x.x.x.x.x.x.', 49: 'x...............'}
    parts = [voice(RB_LEAD, 0, 62, 84, 0.85)[0], voice(arp, 1, 81, 54, 0.6)[0],
             voice(bass, 2, 39, 92, 0.7)[0], drums(beat, 16, 90)]
    return song(160, parts, 16 * 8 * EIGHTH)


# ---------------------------------------------------------------- results
# "Victory Lap" -- G major, 128 bpm, 8 bars.  Brass melody, strings, bass.
VL_CH = ['G3,B3,D4', 'D3,F#3,A3', 'E3,G3,B3', 'C3,E3,G3', 'G3,B3,D4', 'D3,F#3,A3', 'C3,E3,G3', 'D3,F#3,A3']
VL_MEL = bars('G5/2 B5/2 D6/3 B5/1 '  'A5/2 F#5/2 D5/4 '  'E5/2 G5/2 B5/2 E6/2 '  'D6/3 C6/1 G5/4 '
              'B5/2 D6/2 G6/3 F#6/1 ' 'E6/2 D6/2 A5/4 '   'C6/2 E6/2 G6/2 E6/2 '  'D6/1 E6/1 F#6/2 A6/4', 8)


def results():
    strings = bars(' '.join('[%s]/8' % c for c in VL_CH), 8)
    bass = bars(bassline([c.split(',')[0][:-1] + str(int(c.split(',')[0][-1]) - 1) for c in VL_CH], 'r-r-r-of'), 8)
    beat = {36: 'x.......x.......', 38: '....x.......x...', 42: 'x.x.x.x.x.x.x.x.'}
    parts = [voice(VL_MEL, 0, 61, 88, 0.9)[0], voice(strings, 1, 48, 56, 1.0)[0],
             voice(bass, 2, 33, 84, 0.7)[0], drums(beat, 8, 74)]
    return song(128, parts, 8 * 8 * EIGHTH)


def main():
    import hashlib
    # (symbol, name, data, length in ms: bars * 4 beats at the tempo)
    songs = [('MUSIC_TITLE', 'title', title(), 16 * 4 * 60000 // 112), ('MUSIC_RACE_A', 'redline', race_a(), 16 * 4 * 60000 // 150),
             ('MUSIC_RACE_B', 'storm', race_b(), 16 * 4 * 60000 // 160), ('MUSIC_RESULTS', 'victory', results(), 8 * 4 * 60000 // 128)]
    # the name carries a hash of the notes: SyncTERM keeps the file in its
    # cache for the BBS, and a changed tune must not be mistaken for the old one
    songs = [(sym, 'anrace-%s-%s.mid' % (n, hashlib.sha256(d).hexdigest()[:8]), d, ms) for sym, n, d, ms in songs]
    here = os.path.dirname(os.path.abspath(__file__))
    out = ['/* Generated by tools/make_music.py -- do not edit.  Original compositions',
           ' * for ANetRACE (Standard MIDI Files, format 1). */', '#include "music.h"', '']
    for sym, name, data, ms in songs:
        out.append('static const unsigned char %s[%d] = {' % (sym, len(data)))
        for i in range(0, len(data), 16):
            out.append('    ' + ','.join('0x%02x' % b for b in data[i:i + 16]) + ',')
        out.append('};')
    out.append('')
    out.append('static const MusicTrack TRACKS[] = {')
    for sym, name, data, ms in songs:
        out.append('    { "%s", %s, sizeof %s, %d },' % (name, sym, sym, ms))
    out.append('};')
    out.append('')
    out.append('const MusicTrack *music_track(int track)')
    out.append('{')
    out.append('    if (track < 1 || track > (int)(sizeof TRACKS / sizeof TRACKS[0])) return 0;')
    out.append('    return &TRACKS[track - 1];')
    out.append('}')
    with open(os.path.join(here, '..', 'src', 'music_data.c'), 'w') as f:
        f.write('\n'.join(out) + '\n')
    if '--mid' in sys.argv:
        d = sys.argv[sys.argv.index('--mid') + 1]
        os.makedirs(d, exist_ok=True)
        for sym, name, data, ms in songs:
            open(os.path.join(d, name), 'wb').write(data)
    for sym, name, data, ms in songs:
        print(name, len(data), 'bytes', ms, 'ms')


if __name__ == '__main__':
    main()
