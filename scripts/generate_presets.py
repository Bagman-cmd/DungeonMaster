import json
import os
import shutil

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))

ENG = {
    "Analog": 0, "Wavetable": 1, "Sample": 2, "FM": 3, "Additive": 4,
    "Noise": 5, "Granular": 6, "PluckedString": 7, "MedievalWind": 8
}
SYNTH = {
    "AncientAnalog": 0, "HauntedDigital": 1, "MedievalTexture": 2,
    "DegradedTape": 3, "OldKeyboard": 4
}
WAVE = {
    "Sine": 0, "Triangle": 1, "Saw": 2, "Square": 3, "Pulse": 4,
    "AncientSaw": 5, "HollowPipe": 6, "FuneralBell": 7, "HauntedChoir": 8,
    "MedievalOrgan": 9, "IronCathedral": 10, "SubAbyss": 11, "CorruptedTape": 12, "AbyssalDrone": 13
}
SAMP = {
    "MedievalBells": 0, "ChurchOrgan": 1, "Harpsichord": 2, "AncientPiano": 3,
    "ChoirTextures": 4, "Wind": 5, "Thunder": 6, "Rain": 7, "Fire": 8,
    "StoneAmbience": 9, "MetallicImpacts": 10, "DistantDrones": 11,
    "CreakingDoors": 12, "DarkAtmos": 13,
    "MedievalLute": 14, "AncientHarp": 15, "WoodenRecorder": 16,
    "Harmonium": 17, "DulcimerPsaltery": 18, "HurdyGurdy": 19
}
FLT = {"LowPass": 0, "HighPass": 1, "BandPass": 2, "Notch": 3, "Ladder24": 4, "SVF_Dark": 5}
LFO = {"Sine": 0, "Triangle": 1, "Saw": 2, "Square": 3, "SH": 4, "SmoothRnd": 5}
SRC = {"None": 0, "LFO1": 1, "LFO2": 2, "FilterEnv": 3, "PitchEnv": 4, "Vel": 5, "MW": 6, "SH": 7, "SlowDrift": 8}
DST = {"None": 0, "Pitch": 1, "Cutoff": 2, "OscVol": 3, "Pan": 4, "WTPos": 5, "Noise": 6, "Degrad": 7, "Reverb": 8, "Chorus": 9}
TAPE = {"OldCassette": 0, "DamagedReel": 1, "ForgottenArchive": 2}
PLAY = {"Poly16": 0, "Mono": 1, "Legato": 2}

def clean_base_preset():
    # Clean neutral base so every preset keeps its true distinct acoustic/synth voice!
    return {
        "name": "Init", "category": "Forgotten Darkness", "author": "ABYSSAL Factory",
        "description": "",
        "playMode": PLAY["Poly16"], "synthMode": SYNTH["OldKeyboard"],
        "glideTime": 0.01, "velocitySens": 0.72, "masterVolume": 0.90,
        "osc": [
            {"engine": ENG["Wavetable"], "wave": WAVE["HollowPipe"], "sample": SAMP["ChurchOrgan"],
             "oct": 0, "semi": 0, "fine": 0.0, "detune": 0.05, "level": 0.85, "phase": 0.0,
             "unison": 1, "wtPos": 0.25, "sub": 0.0, "noise": 0.0, "pan": 0.0},
            {"engine": ENG["Wavetable"], "wave": WAVE["Sine"], "sample": SAMP["StoneAmbience"],
             "oct": 0, "semi": 0, "fine": 0.0, "detune": 0.0, "level": 0.0, "phase": 0.0,
             "unison": 1, "wtPos": 0.0, "sub": 0.0, "noise": 0.0, "pan": 0.0},
            {"engine": ENG["Sample"], "wave": WAVE["Sine"], "sample": SAMP["StoneAmbience"],
             "oct": 0, "semi": 0, "fine": 0.0, "detune": 0.0, "level": 0.0, "phase": 0.0,
             "unison": 1, "wtPos": 0.0, "sub": 0.0, "noise": 0.0, "pan": 0.0},
        ],
        "filter": {"type": FLT["LowPass"], "cutoff": 4500.0, "res": 0.10, "drive": 0.05, "envAmt": 0.15, "keyTrack": 0.35},
        "ampEnv": {"a": 0.02, "d": 1.2, "s": 0.75, "r": 1.2},
        "fltEnv": {"a": 0.02, "d": 1.0, "s": 0.50, "r": 1.0},
        "pitEnv": {"a": 0.01, "d": 0.25, "s": 0.0, "r": 0.3, "amt": 0.0},
        "lfo1": {"shape": LFO["Sine"], "rate": 0.18, "depth": 0.12},
        "lfo2": {"shape": LFO["SmoothRnd"], "rate": 0.05, "depth": 0.10},
        "mod": [[0, 0, 0.0] for _ in range(8)],
        "macros": {
            "darkness": 0.0, "decay": 0.0, "ruins": 0.0, "frost": 0.0, "depth": 0.0,
            "ancient": 0.0, "drone": 0.0, "instability": 0.0, "dust": 0.0, "void": 0.0,
            "masterRuins": 0.0, "masterCathedral": 0.0, "masterTape": 0.0, "masterFrost": 0.0, "masterForgotten": 0.0
        },
        "ruins": {
            "amount": 0.0, "mech": 0.0, "tapeWear": 0.0, "sigDecay": 0.0, "pitchDrift": 0.0,
            "volInstab": 0.0, "freqLoss": 0.0, "crackle": 0.0, "dust": 0.0, "static": 0.0,
            "analogDmg": 0.0, "digital": 0.0, "bitDepth": 16.0, "srReduce": 0.0, "clockInstab": 0.0,
            "tubeDrive": 0.0, "transDrive": 0.0
        },
        "cathedral": {
            "amount": 0.18, "size": 0.55, "time": 0.50, "early": 0.40, "late": 0.65,
            "diffusion": 0.70, "damping": 0.60, "preDelay": 18.0, "width": 0.75, "distance": 0.15,
            "darkness": 0.40, "lowRes": 0.20, "lowCut": 55.0, "highCut": 5200.0,
            "infinite": False, "convMix": 0.0, "ir": 0
        },
        "tape": {
            "amount": 0.0, "model": TAPE["OldCassette"], "sat": 0.20, "wow": 0.15, "flutter": 0.10,
            "speed": 1.0, "age": 0.20, "hiss": 0.12, "crackle": 0.05, "dropouts": 0.0,
            "noiseFloor": 0.08, "freqLoss": 0.22, "headBump": 0.25, "stereoInstab": 0.10,
            "magDmg": 0.05, "stop": False
        },
        "frost": {
            "amount": 0.0, "iceRes": 0.25, "width": 0.65, "coldFlt": 0.40, "mod": 0.20,
            "air": 0.15, "delay": 0.25, "crystal": 0.25, "temp": 0.35, "wind": 0.10
        },
        "fx": {
            "dist": 0.0, "sat": 0.06, "chorusMix": 0.0, "chorusRate": 0.30, "chorusDepth": 0.35,
            "flangerMix": 0.0, "flangerRate": 0.12, "flangerFb": 0.35,
            "phaserMix": 0.0, "phaserRate": 0.10, "phaserFb": 0.35,
            "shiftMix": 0.0, "shiftHz": 0.0,
            "delayMix": 0.0, "delayTime": 0.38, "delayFb": 0.30, "tapeEcho": True,
            "hallMix": 0.0, "hallSize": 0.50, "hallDecay": 0.45,
            "noiseGen": 0.0, "stereoWidth": 1.0, "darkness": 0.0
        },
        "oldSchool": {
            "attackSharpness": 0.0, "upperHarmonics": 0.0, "keyboardDistortion": 0.0,
            "pitchInstability": 0.0, "analogSaturation": 0.0, "cassetteCrunch": 0.0,
            "transientEmphasis": 0.0, "monoWidth": 1.0, "tremoloDepth": 0.0, "organNasality": 0.0
        }
    }

def deep_merge(base, overrides):
    out = json.loads(json.dumps(base))
    for k, v in overrides.items():
        if isinstance(v, dict) and k in out and isinstance(out[k], dict):
            out[k] = deep_merge(out[k], v)
        elif k == "osc" and isinstance(v, list):
            for idx, ov in enumerate(v):
                if idx < 3 and isinstance(ov, dict):
                    out["osc"][idx] = deep_merge(out["osc"][idx], ov)
        else:
            out[k] = v
    return out

def make_preset(cat, name, desc, ov):
    p = clean_base_preset()
    p["category"] = cat
    p["name"] = name
    p["description"] = desc
    return deep_merge(p, ov)

PRESETS = []

# ==============================================================================
# BANK I — FORGOTTEN DARKNESS (Lamentation 1994–1996 Dark Keyboards & Cassette) [1..20]
# ==============================================================================
B1 = "Forgotten Darkness"

PRESETS.append(make_preset(B1, "Haunted Medieval Organ", "Old slightly detuned organ with cold 1995 cassette warmth.", {
    "synthMode": SYNTH["OldKeyboard"],
    "osc": [
        {"engine": ENG["Additive"], "wave": WAVE["MedievalOrgan"], "oct": 0, "wtPos": 0.40, "unison": 2, "detune": 0.14, "level": 0.80},
        {"engine": ENG["Sample"], "sample": SAMP["ChurchOrgan"], "oct": -1, "fine": -7.0, "level": 0.55},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 1850.0, "res": 0.15, "drive": 0.12},
    "ampEnv": {"a": 0.045, "d": 0.8, "s": 0.88, "r": 2.4},
    "tape": {"amount": 0.34, "model": TAPE["OldCassette"], "wow": 0.22, "flutter": 0.14, "hiss": 0.14, "freqLoss": 0.30, "headBump": 0.35},
    "cathedral": {"amount": 0.54, "size": 0.82, "time": 0.74, "darkness": 0.62, "convMix": 0.32, "ir": 2}
}))

PRESETS.append(make_preset(B1, "Primitive Pipe Organ", "Raw 90s keyboard pipe organ stops with subtle air fluctuation.", {
    "synthMode": SYNTH["OldKeyboard"],
    "osc": [
        {"engine": ENG["MedievalWind"], "wave": 11, "oct": 0, "wtPos": 0.35, "level": 0.78},
        {"engine": ENG["Analog"], "wave": WAVE["Pulse"], "oct": -1, "wtPos": 0.28, "fine": 6.0, "level": 0.42},
    ],
    "filter": {"type": FLT["Ladder24"], "cutoff": 1650.0, "res": 0.18, "drive": 0.16},
    "ampEnv": {"a": 0.03, "d": 0.5, "s": 0.90, "r": 1.8},
    "tape": {"amount": 0.28, "model": TAPE["OldCassette"], "wow": 0.15, "hiss": 0.12},
    "cathedral": {"amount": 0.48, "size": 0.76, "time": 0.68, "darkness": 0.58}
}))

PRESETS.append(make_preset(B1, "Dark Funeral Organ", "Heavy solemn 16' and 8' funeral reed organ in a cold stone crypt.", {
    "synthMode": SYNTH["AncientAnalog"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["ChurchOrgan"], "oct": -1, "level": 0.85},
        {"engine": ENG["Additive"], "wave": WAVE["MedievalOrgan"], "oct": -1, "semi": 0, "fine": -9.0, "wtPos": 0.22, "level": 0.58},
        {"engine": ENG["Analog"], "wave": WAVE["Triangle"], "oct": -2, "level": 0.38}
    ],
    "filter": {"type": FLT["Ladder24"], "cutoff": 1180.0, "res": 0.22, "drive": 0.24},
    "ampEnv": {"a": 0.09, "d": 1.2, "s": 0.86, "r": 3.2},
    "tape": {"amount": 0.30, "model": TAPE["DamagedReel"], "headBump": 0.45, "wow": 0.18},
    "cathedral": {"amount": 0.62, "size": 0.88, "time": 0.80, "darkness": 0.70, "ir": 1}
}))

PRESETS.append(make_preset(B1, "Hollow Digital Organ", "Cheap early-1990s digital FM/additive organ with cold hollow tone.", {
    "synthMode": SYNTH["OldKeyboard"],
    "osc": [
        {"engine": ENG["FM"], "wave": WAVE["HollowPipe"], "oct": 0, "wtPos": 0.20, "level": 0.78},
        {"engine": ENG["Wavetable"], "wave": WAVE["HollowPipe"], "oct": -1, "fine": 8.0, "level": 0.45},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2200.0, "res": 0.14, "drive": 0.08},
    "ampEnv": {"a": 0.015, "d": 0.9, "s": 0.78, "r": 2.0},
    "fx": {"chorusMix": 0.28, "chorusRate": 0.45, "chorusDepth": 0.40},
    "tape": {"amount": 0.26, "model": TAPE["OldCassette"], "wow": 0.18, "freqLoss": 0.25},
    "cathedral": {"amount": 0.52, "size": 0.78, "time": 0.72, "darkness": 0.55}
}))

PRESETS.append(make_preset(B1, "Broken Piano", "Out-of-tune decaying upright piano with key instability and tape flutter.", {
    "synthMode": SYNTH["OldKeyboard"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["AncientPiano"], "oct": 0, "level": 0.88},
        {"engine": ENG["PluckedString"], "wave": 4, "oct": 0, "fine": -14.0, "wtPos": 0.35, "level": 0.32},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 1950.0, "res": 0.12, "drive": 0.14, "envAmt": 0.28},
    "ampEnv": {"a": 0.004, "d": 1.8, "s": 0.14, "r": 2.2},
    "fltEnv": {"a": 0.004, "d": 1.0, "s": 0.20, "r": 1.6},
    "ruins": {"amount": 0.26, "pitchDrift": 0.32, "volInstab": 0.18, "dust": 0.22, "crackle": 0.18},
    "tape": {"amount": 0.44, "model": TAPE["OldCassette"], "wow": 0.38, "flutter": 0.28, "hiss": 0.16},
    "cathedral": {"amount": 0.46, "size": 0.72, "time": 0.66, "darkness": 0.58}
}))

PRESETS.append(make_preset(B1, "Old Acoustic Piano", "Melancholic felt-muted vintage piano recorded softly onto cassette.", {
    "synthMode": SYNTH["DegradedTape"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["AncientPiano"], "oct": 0, "level": 0.90},
        {"engine": ENG["Analog"], "wave": WAVE["Sine"], "oct": -1, "level": 0.20},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 1650.0, "res": 0.08, "drive": 0.10, "envAmt": 0.22},
    "ampEnv": {"a": 0.008, "d": 2.2, "s": 0.18, "r": 2.6},
    "tape": {"amount": 0.38, "model": TAPE["OldCassette"], "wow": 0.20, "sat": 0.25, "headBump": 0.40, "hiss": 0.14},
    "cathedral": {"amount": 0.42, "size": 0.68, "time": 0.62, "darkness": 0.55, "convMix": 0.25}
}))

PRESETS.append(make_preset(B1, "Dark Electric Piano", "Somber bell-tine 90s electric piano drenched in dark hall chorus.", {
    "synthMode": SYNTH["OldKeyboard"],
    "osc": [
        {"engine": ENG["FM"], "wave": WAVE["Sine"], "oct": 0, "wtPos": 0.22, "level": 0.80},
        {"engine": ENG["Wavetable"], "wave": WAVE["Triangle"], "oct": 0, "fine": 6.0, "level": 0.40},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2100.0, "res": 0.16, "drive": 0.12, "envAmt": 0.30},
    "ampEnv": {"a": 0.006, "d": 1.9, "s": 0.25, "r": 2.4},
    "fx": {"chorusMix": 0.36, "chorusRate": 0.35, "chorusDepth": 0.50, "delayMix": 0.18, "delayTime": 0.42},
    "tape": {"amount": 0.28, "model": TAPE["OldCassette"], "wow": 0.18, "sat": 0.22},
    "cathedral": {"amount": 0.48, "size": 0.74, "time": 0.68, "darkness": 0.60}
}))

PRESETS.append(make_preset(B1, "Haunted Harpsichord", "Brittle ghostly harpsichord with cold stone tail and light tape wear.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["Harpsichord"], "oct": 0, "level": 0.84},
        {"engine": ENG["PluckedString"], "wave": 8, "oct": 0, "fine": -8.0, "wtPos": 0.15, "level": 0.45},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2800.0, "res": 0.18, "drive": 0.14, "envAmt": 0.35},
    "ampEnv": {"a": 0.003, "d": 1.2, "s": 0.08, "r": 1.8},
    "tape": {"amount": 0.32, "model": TAPE["OldCassette"], "wow": 0.24, "flutter": 0.16, "hiss": 0.12},
    "cathedral": {"amount": 0.56, "size": 0.80, "time": 0.72, "darkness": 0.60, "convMix": 0.30, "ir": 1}
}))

PRESETS.append(make_preset(B1, "Ghost Flute", "Thin spectral breathy flute with eerie pitch instability (Lamentation style).", {
    "synthMode": SYNTH["OldKeyboard"],
    "playMode": PLAY["Legato"], "glideTime": 0.055,
    "osc": [
        {"engine": ENG["MedievalWind"], "wave": 2, "oct": 0, "wtPos": 0.35, "level": 0.82},
        {"engine": ENG["Sample"], "sample": SAMP["WoodenRecorder"], "oct": 0, "fine": 6.0, "level": 0.42},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2600.0, "res": 0.18, "drive": 0.08},
    "ampEnv": {"a": 0.12, "d": 0.6, "s": 0.82, "r": 2.4},
    "lfo1": {"shape": LFO["SmoothRnd"], "rate": 0.45, "depth": 0.18},
    "mod": [[SRC["LFO1"], DST["Pitch"], 0.03], [SRC["LFO2"], DST["Cutoff"], 0.12], [0,0,0],[0,0,0],[0,0,0],[0,0,0],[0,0,0],[0,0,0]],
    "tape": {"amount": 0.35, "model": TAPE["OldCassette"], "wow": 0.30, "hiss": 0.16},
    "cathedral": {"amount": 0.64, "size": 0.88, "time": 0.80, "darkness": 0.58}
}))

PRESETS.append(make_preset(B1, "Ancient Choir", "Distant mournful monastic church singing through dark cathedral reverb.", {
    "synthMode": SYNTH["OldKeyboard"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["ChoirTextures"], "oct": 0, "level": 0.84},
        {"engine": ENG["Wavetable"], "wave": WAVE["HauntedChoir"], "oct": 0, "unison": 3, "detune": 0.20, "wtPos": 0.25, "level": 0.48},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 1900.0, "res": 0.14, "drive": 0.10},
    "ampEnv": {"a": 0.55, "d": 1.5, "s": 0.85, "r": 3.5},
    "tape": {"amount": 0.30, "model": TAPE["DamagedReel"], "wow": 0.22, "freqLoss": 0.28},
    "cathedral": {"amount": 0.72, "size": 0.92, "time": 0.84, "darkness": 0.62, "convMix": 0.42, "ir": 2}
}))

PRESETS.append(make_preset(B1, "Dark Synth Strings", "Primitive 90s string-machine ensemble veiled in murky lowpass warmth.", {
    "synthMode": SYNTH["OldKeyboard"],
    "osc": [
        {"engine": ENG["Analog"], "wave": WAVE["AncientSaw"], "oct": 0, "unison": 4, "detune": 0.26, "level": 0.78},
        {"engine": ENG["Analog"], "wave": WAVE["Pulse"], "oct": -1, "wtPos": 0.30, "unison": 2, "detune": 0.18, "level": 0.45},
    ],
    "filter": {"type": FLT["Ladder24"], "cutoff": 1450.0, "res": 0.20, "drive": 0.18, "envAmt": 0.25},
    "ampEnv": {"a": 0.42, "d": 1.4, "s": 0.82, "r": 2.8},
    "fx": {"chorusMix": 0.35, "chorusRate": 0.42, "chorusDepth": 0.48},
    "tape": {"amount": 0.32, "model": TAPE["OldCassette"], "wow": 0.20, "freqLoss": 0.30},
    "cathedral": {"amount": 0.56, "size": 0.80, "time": 0.72, "darkness": 0.64}
}))

PRESETS.append(make_preset(B1, "Funeral Drone", "Deep anxious low-frequency organ/synth sustain creating dread.", {
    "synthMode": SYNTH["AncientAnalog"],
    "osc": [
        {"engine": ENG["Wavetable"], "wave": WAVE["SubAbyss"], "oct": -2, "unison": 3, "detune": 0.22, "level": 0.86, "sub": 0.45},
        {"engine": ENG["Sample"], "sample": SAMP["DistantDrones"], "oct": -1, "level": 0.58},
        {"engine": ENG["Wavetable"], "wave": WAVE["HollowPipe"], "oct": -1, "semi": 7, "level": 0.32}
    ],
    "filter": {"type": FLT["Ladder24"], "cutoff": 560.0, "res": 0.26, "drive": 0.28},
    "ampEnv": {"a": 1.8, "d": 2.4, "s": 0.90, "r": 5.0},
    "tape": {"amount": 0.32, "model": TAPE["DamagedReel"], "wow": 0.24, "headBump": 0.48},
    "cathedral": {"amount": 0.64, "size": 0.88, "time": 0.82, "darkness": 0.76, "lowRes": 0.50, "ir": 1}
}))

PRESETS.append(make_preset(B1, "Hollow Bass", "Woody primitive Moog/Casio dungeon bass for slow nocturnal lines.", {
    "synthMode": SYNTH["OldKeyboard"],
    "playMode": PLAY["Mono"], "glideTime": 0.04,
    "osc": [
        {"engine": ENG["Analog"], "wave": WAVE["Square"], "oct": -1, "level": 0.80, "sub": 0.42},
        {"engine": ENG["Wavetable"], "wave": WAVE["HollowPipe"], "oct": -1, "fine": -6.0, "level": 0.50},
    ],
    "filter": {"type": FLT["Ladder24"], "cutoff": 680.0, "res": 0.28, "drive": 0.26, "envAmt": 0.42},
    "ampEnv": {"a": 0.012, "d": 0.75, "s": 0.62, "r": 0.9},
    "fltEnv": {"a": 0.012, "d": 0.45, "s": 0.22, "r": 0.6},
    "tape": {"amount": 0.26, "model": TAPE["OldCassette"], "headBump": 0.42, "sat": 0.25},
    "cathedral": {"amount": 0.26, "size": 0.60, "time": 0.52, "darkness": 0.68}
}))

PRESETS.append(make_preset(B1, "Distant Bells", "Melancholic muffled tower bells echoing from across a dark valley.", {
    "synthMode": SYNTH["DegradedTape"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["MedievalBells"], "oct": 0, "level": 0.84},
        {"engine": ENG["FM"], "wave": WAVE["FuneralBell"], "oct": 0, "wtPos": 0.35, "level": 0.36},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 1950.0, "res": 0.14, "drive": 0.10, "envAmt": 0.22},
    "ampEnv": {"a": 0.008, "d": 2.8, "s": 0.10, "r": 3.8},
    "tape": {"amount": 0.38, "model": TAPE["OldCassette"], "wow": 0.24, "freqLoss": 0.35},
    "cathedral": {"amount": 0.74, "size": 0.90, "time": 0.84, "distance": 0.68, "darkness": 0.65, "convMix": 0.35}
}))

PRESETS.append(make_preset(B1, "Medieval Atmospheric Pad", "Warm dark misty pad blending pipe organ, choir, and room wind.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Wavetable"], "wave": WAVE["HollowPipe"], "oct": -1, "unison": 3, "detune": 0.22, "level": 0.72},
        {"engine": ENG["Sample"], "sample": SAMP["ChoirTextures"], "oct": 0, "level": 0.50},
        {"engine": ENG["Sample"], "sample": SAMP["Wind"], "oct": 0, "level": 0.22}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 1450.0, "res": 0.16, "drive": 0.12},
    "ampEnv": {"a": 1.4, "d": 2.2, "s": 0.86, "r": 4.5},
    "tape": {"amount": 0.28, "model": TAPE["DamagedReel"], "wow": 0.18},
    "cathedral": {"amount": 0.66, "size": 0.86, "time": 0.80, "darkness": 0.62}
}))

PRESETS.append(make_preset(B1, "Lamentation Organ (1995)", "Signature 1995 Greek demo-tape keyboard organ, dull and hypnotic.", {
    "synthMode": SYNTH["OldKeyboard"],
    "osc": [
        {"engine": ENG["Additive"], "wave": WAVE["MedievalOrgan"], "oct": 0, "wtPos": 0.28, "unison": 2, "detune": 0.16, "level": 0.84},
        {"engine": ENG["Sample"], "sample": SAMP["ChurchOrgan"], "oct": -1, "fine": -8.0, "level": 0.45},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 1520.0, "res": 0.18, "drive": 0.14},
    "ampEnv": {"a": 0.035, "d": 0.7, "s": 0.86, "r": 2.6},
    "tape": {"amount": 0.46, "model": TAPE["OldCassette"], "wow": 0.28, "flutter": 0.18, "hiss": 0.20, "freqLoss": 0.42, "headBump": 0.40},
    "cathedral": {"amount": 0.58, "size": 0.84, "time": 0.78, "darkness": 0.68, "ir": 1}
}))

PRESETS.append(make_preset(B1, "Dark Medieval Piano", "Dull nocturnal piano soaked in aged cassette warmth and cathedral tail.", {
    "synthMode": SYNTH["OldKeyboard"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["AncientPiano"], "oct": 0, "level": 0.90},
        {"engine": ENG["Wavetable"], "wave": WAVE["Sine"], "oct": -1, "level": 0.25}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 1350.0, "res": 0.10, "drive": 0.12, "envAmt": 0.20},
    "ampEnv": {"a": 0.008, "d": 2.0, "s": 0.16, "r": 2.8},
    "tape": {"amount": 0.44, "model": TAPE["OldCassette"], "wow": 0.26, "hiss": 0.18, "freqLoss": 0.40, "headBump": 0.42},
    "cathedral": {"amount": 0.52, "size": 0.78, "time": 0.72, "darkness": 0.66}
}))

PRESETS.append(make_preset(B1, "Hollow Synth", "Resonant hollow primitive synth with subtle organ overtones.", {
    "synthMode": SYNTH["OldKeyboard"],
    "osc": [
        {"engine": ENG["Wavetable"], "wave": WAVE["HollowPipe"], "oct": 0, "unison": 2, "detune": 0.15, "level": 0.82},
        {"engine": ENG["Analog"], "wave": WAVE["Pulse"], "oct": -1, "wtPos": 0.22, "level": 0.40}
    ],
    "filter": {"type": FLT["Ladder24"], "cutoff": 1620.0, "res": 0.24, "drive": 0.16, "envAmt": 0.25},
    "ampEnv": {"a": 0.04, "d": 1.1, "s": 0.70, "r": 2.2},
    "tape": {"amount": 0.30, "model": TAPE["OldCassette"], "wow": 0.20, "hiss": 0.12},
    "cathedral": {"amount": 0.50, "size": 0.76, "time": 0.70, "darkness": 0.60}
}))

PRESETS.append(make_preset(B1, "Broken Keys", "Detuned decaying 90s keyboard patch with fragile pitch drift.", {
    "synthMode": SYNTH["OldKeyboard"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["AncientPiano"], "oct": 0, "fine": -10.0, "level": 0.70},
        {"engine": ENG["FM"], "wave": WAVE["Triangle"], "oct": 0, "fine": 11.0, "wtPos": 0.24, "level": 0.55},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 1800.0, "res": 0.16, "drive": 0.15},
    "ampEnv": {"a": 0.01, "d": 1.4, "s": 0.28, "r": 2.1},
    "ruins": {"amount": 0.28, "pitchDrift": 0.34, "volInstab": 0.20, "dust": 0.18},
    "tape": {"amount": 0.42, "model": TAPE["OldCassette"], "wow": 0.35, "flutter": 0.24},
    "cathedral": {"amount": 0.48, "size": 0.74, "time": 0.68, "darkness": 0.60}
}))

PRESETS.append(make_preset(B1, "Black Monolith Drone", "Subterranean organ-and-analog drone steeped in creeping dread.", {
    "synthMode": SYNTH["AncientAnalog"],
    "osc": [
        {"engine": ENG["Wavetable"], "wave": WAVE["AbyssalDrone"], "oct": -1, "unison": 4, "detune": 0.28, "level": 0.80, "sub": 0.40},
        {"engine": ENG["Sample"], "sample": SAMP["ChurchOrgan"], "oct": -2, "level": 0.55},
    ],
    "filter": {"type": FLT["Ladder24"], "cutoff": 620.0, "res": 0.30, "drive": 0.30},
    "ampEnv": {"a": 2.2, "d": 2.5, "s": 0.90, "r": 5.5},
    "tape": {"amount": 0.35, "model": TAPE["DamagedReel"], "wow": 0.25, "headBump": 0.50},
    "cathedral": {"amount": 0.68, "size": 0.92, "time": 0.86, "darkness": 0.78, "ir": 1}
}))

# ==============================================================================
# BANK II — MEDIEVAL KINGDOM (Fief-inspired Authentic Medieval Instruments) [21..40]
# Clean, woody, expressive, melodic, natural decays — NO distortion/frost mud!
# ==============================================================================
B2 = "Medieval Kingdom"

PRESETS.append(make_preset(B2, "Medieval Lute", "Warm wooden plucked lute with hollow pear-body resonance and short natural decay.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["PluckedString"], "wave": 0, "oct": 0, "wtPos": 0.35, "sub": 0.18, "level": 0.78},
        {"engine": ENG["Sample"], "sample": SAMP["MedievalLute"], "oct": 0, "level": 0.62},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 4200.0, "res": 0.08, "drive": 0.04, "envAmt": 0.22},
    "ampEnv": {"a": 0.002, "d": 1.15, "s": 0.04, "r": 0.75},
    "fltEnv": {"a": 0.002, "d": 0.75, "s": 0.25, "r": 0.60},
    "cathedral": {"amount": 0.22, "size": 0.48, "time": 0.42, "darkness": 0.35, "early": 0.55, "late": 0.45}
}))

PRESETS.append(make_preset(B2, "Renaissance Lute", "Crisper double-course renaissance lute for intricate melodic counterpoint.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["PluckedString"], "wave": 2, "oct": 0, "wtPos": 0.22, "sub": 0.12, "level": 0.75},
        {"engine": ENG["Sample"], "sample": SAMP["MedievalLute"], "oct": 0, "fine": 3.5, "level": 0.58},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 5200.0, "res": 0.10, "drive": 0.04, "envAmt": 0.25},
    "ampEnv": {"a": 0.002, "d": 1.05, "s": 0.03, "r": 0.65},
    "cathedral": {"amount": 0.20, "size": 0.45, "time": 0.38, "darkness": 0.30, "early": 0.60, "late": 0.40}
}))

PRESETS.append(make_preset(B2, "Medieval Harp", "Soft open-string medieval harp with graceful warm sustain.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["PluckedString"], "wave": 4, "oct": 0, "wtPos": 0.52, "sub": 0.25, "level": 0.72},
        {"engine": ENG["Sample"], "sample": SAMP["AncientHarp"], "oct": 0, "level": 0.68},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 4600.0, "res": 0.06, "drive": 0.02, "envAmt": 0.18},
    "ampEnv": {"a": 0.004, "d": 2.4, "s": 0.08, "r": 1.9},
    "cathedral": {"amount": 0.30, "size": 0.62, "time": 0.56, "darkness": 0.32}
}))

PRESETS.append(make_preset(B2, "Small Harp", "Intimate lap harp with delicate finger-plucked warmth.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["PluckedString"], "wave": 5, "oct": 0, "wtPos": 0.60, "level": 0.76},
        {"engine": ENG["Sample"], "sample": SAMP["AncientHarp"], "oct": 0, "fine": 2.0, "level": 0.50},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 5000.0, "res": 0.06, "drive": 0.02},
    "ampEnv": {"a": 0.003, "d": 1.7, "s": 0.06, "r": 1.3},
    "cathedral": {"amount": 0.24, "size": 0.50, "time": 0.45, "darkness": 0.30}
}))

PRESETS.append(make_preset(B2, "Psaltery", "Ancient plucked box-zither with bright woody-metallic resonance.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["PluckedString"], "wave": 6, "oct": 0, "wtPos": 0.16, "sub": 0.22, "level": 0.78},
        {"engine": ENG["Sample"], "sample": SAMP["DulcimerPsaltery"], "oct": 0, "level": 0.56},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 5800.0, "res": 0.14, "drive": 0.04, "envAmt": 0.25},
    "ampEnv": {"a": 0.002, "d": 1.6, "s": 0.05, "r": 1.1},
    "cathedral": {"amount": 0.26, "size": 0.55, "time": 0.48, "darkness": 0.32}
}))

PRESETS.append(make_preset(B2, "Hammered Dulcimer", "Double-course hammered wooden dulcimer with shimmering sympathetic ring.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["DulcimerPsaltery"], "oct": 0, "level": 0.78},
        {"engine": ENG["PluckedString"], "wave": 7, "oct": 0, "fine": 4.5, "wtPos": 0.24, "sub": 0.28, "level": 0.62},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 6200.0, "res": 0.12, "drive": 0.05},
    "ampEnv": {"a": 0.002, "d": 1.9, "s": 0.06, "r": 1.4},
    "cathedral": {"amount": 0.28, "size": 0.58, "time": 0.50, "darkness": 0.34}
}))

PRESETS.append(make_preset(B2, "Medieval Lyre", "Ancient bardic gut-strung lyre with gentle open-string bloom.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["PluckedString"], "wave": 8, "oct": 0, "wtPos": 0.45, "sub": 0.30, "level": 0.78},
        {"engine": ENG["Sample"], "sample": SAMP["AncientHarp"], "oct": 0, "level": 0.44},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 4000.0, "res": 0.08, "drive": 0.03},
    "ampEnv": {"a": 0.003, "d": 1.8, "s": 0.08, "r": 1.4},
    "cathedral": {"amount": 0.25, "size": 0.54, "time": 0.46, "darkness": 0.35}
}))

PRESETS.append(make_preset(B2, "Hurdy-Gurdy", "Bowed wheel melody string with buzzing wooden bridge and drone fifth.", {
    "synthMode": SYNTH["MedievalTexture"],
    "playMode": PLAY["Legato"], "glideTime": 0.035,
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["HurdyGurdy"], "oct": 0, "level": 0.76},
        {"engine": ENG["PluckedString"], "wave": 11, "oct": 0, "wtPos": 0.25, "sub": 0.35, "level": 0.52},
    ],
    "filter": {"type": FLT["SVF_Dark"], "cutoff": 3100.0, "res": 0.22, "drive": 0.14},
    "ampEnv": {"a": 0.06, "d": 0.5, "s": 0.90, "r": 0.85},
    "cathedral": {"amount": 0.26, "size": 0.56, "time": 0.48, "darkness": 0.40}
}))

PRESETS.append(make_preset(B2, "Medieval Mandolin", "Crisp fast-decay wooden mandolin ideal for tavern & folk arpeggios.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["PluckedString"], "wave": 3, "oct": 0, "wtPos": 0.18, "level": 0.80},
        {"engine": ENG["PluckedString"], "wave": 3, "oct": 0, "fine": 5.5, "wtPos": 0.20, "level": 0.55},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 5400.0, "res": 0.12, "drive": 0.06},
    "ampEnv": {"a": 0.002, "d": 0.72, "s": 0.02, "r": 0.45},
    "cathedral": {"amount": 0.18, "size": 0.42, "time": 0.36, "darkness": 0.30}
}))

PRESETS.append(make_preset(B2, "Wooden Recorder", "Authentic breathy medieval wooden recorder with warm chiff attack.", {
    "synthMode": SYNTH["MedievalTexture"],
    "playMode": PLAY["Legato"], "glideTime": 0.035,
    "osc": [
        {"engine": ENG["MedievalWind"], "wave": 0, "oct": 0, "wtPos": 0.30, "level": 0.80},
        {"engine": ENG["Sample"], "sample": SAMP["WoodenRecorder"], "oct": 0, "level": 0.58},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 3800.0, "res": 0.08, "drive": 0.03},
    "ampEnv": {"a": 0.045, "d": 0.4, "s": 0.88, "r": 0.45},
    "cathedral": {"amount": 0.28, "size": 0.56, "time": 0.48, "darkness": 0.35}
}))

PRESETS.append(make_preset(B2, "Medieval Flute", "Expressive pastoral transverse wooden flute with gentle vibrato.", {
    "synthMode": SYNTH["MedievalTexture"],
    "playMode": PLAY["Legato"], "glideTime": 0.04,
    "osc": [
        {"engine": ENG["MedievalWind"], "wave": 2, "oct": 0, "wtPos": 0.45, "level": 0.82},
        {"engine": ENG["Sample"], "sample": SAMP["WoodenRecorder"], "oct": 0, "fine": 3.0, "level": 0.42},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 4200.0, "res": 0.06, "drive": 0.02},
    "ampEnv": {"a": 0.06, "d": 0.4, "s": 0.88, "r": 0.55},
    "cathedral": {"amount": 0.32, "size": 0.62, "time": 0.52, "darkness": 0.34}
}))

PRESETS.append(make_preset(B2, "Low Wooden Flute", "Warm bass wooden flute rich in breathy fundamental and woody overtones.", {
    "synthMode": SYNTH["MedievalTexture"],
    "playMode": PLAY["Legato"], "glideTime": 0.05,
    "osc": [
        {"engine": ENG["MedievalWind"], "wave": 3, "oct": -1, "wtPos": 0.38, "level": 0.86},
        {"engine": ENG["Sample"], "sample": SAMP["WoodenRecorder"], "oct": -1, "level": 0.45},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2600.0, "res": 0.10, "drive": 0.04},
    "ampEnv": {"a": 0.08, "d": 0.5, "s": 0.88, "r": 0.70},
    "cathedral": {"amount": 0.36, "size": 0.68, "time": 0.58, "darkness": 0.40}
}))

PRESETS.append(make_preset(B2, "Medieval Shawm", "Nasal double-reed medieval woodwind with piercing conical bore character.", {
    "synthMode": SYNTH["MedievalTexture"],
    "playMode": PLAY["Mono"], "glideTime": 0.025,
    "osc": [
        {"engine": ENG["MedievalWind"], "wave": 6, "oct": 0, "wtPos": 0.45, "level": 0.86},
        {"engine": ENG["Analog"], "wave": WAVE["Pulse"], "oct": 0, "wtPos": 0.22, "level": 0.24},
    ],
    "filter": {"type": FLT["SVF_Dark"], "cutoff": 3400.0, "res": 0.22, "drive": 0.12},
    "ampEnv": {"a": 0.025, "d": 0.3, "s": 0.90, "r": 0.35},
    "cathedral": {"amount": 0.24, "size": 0.54, "time": 0.45, "darkness": 0.38}
}))

PRESETS.append(make_preset(B2, "Ancient Fife", "High airy wooden fife for rustic marches and bright medieval motifs.", {
    "synthMode": SYNTH["MedievalTexture"],
    "playMode": PLAY["Legato"], "glideTime": 0.025,
    "osc": [
        {"engine": ENG["MedievalWind"], "wave": 4, "oct": 1, "wtPos": 0.40, "level": 0.78},
        {"engine": ENG["Sample"], "sample": SAMP["WoodenRecorder"], "oct": 1, "level": 0.38},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 5800.0, "res": 0.08, "drive": 0.03},
    "ampEnv": {"a": 0.025, "d": 0.3, "s": 0.86, "r": 0.38},
    "cathedral": {"amount": 0.22, "size": 0.48, "time": 0.42, "darkness": 0.30}
}))

PRESETS.append(make_preset(B2, "Bagpipe Drone", "Reedy medieval bagpipe chanter accompanied by an earthy fifth bourdon.", {
    "synthMode": SYNTH["MedievalTexture"],
    "playMode": PLAY["Legato"], "glideTime": 0.02,
    "osc": [
        {"engine": ENG["MedievalWind"], "wave": 8, "oct": 0, "wtPos": 0.50, "level": 0.82},
        {"engine": ENG["MedievalWind"], "wave": 6, "oct": 0, "fine": 3.0, "level": 0.36},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 3200.0, "res": 0.18, "drive": 0.10},
    "ampEnv": {"a": 0.05, "d": 0.4, "s": 0.94, "r": 0.65},
    "cathedral": {"amount": 0.28, "size": 0.62, "time": 0.50, "darkness": 0.36}
}))

PRESETS.append(make_preset(B2, "Medieval Harpsichord", "Authentic plucked harpsichord with crisp quill transient and wood case tone.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["Harpsichord"], "oct": 0, "level": 0.86},
        {"engine": ENG["PluckedString"], "wave": 9, "oct": 0, "wtPos": 0.12, "level": 0.45},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 5200.0, "res": 0.12, "drive": 0.06, "envAmt": 0.25},
    "ampEnv": {"a": 0.002, "d": 1.1, "s": 0.04, "r": 0.70},
    "cathedral": {"amount": 0.26, "size": 0.52, "time": 0.46, "darkness": 0.32, "convMix": 0.20}
}))

PRESETS.append(make_preset(B2, "Renaissance Harpsichord", "Double-manual 8'+4' bright harpsichord with octave chime clarity.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["Harpsichord"], "oct": 0, "level": 0.82},
        {"engine": ENG["PluckedString"], "wave": 9, "oct": 1, "wtPos": 0.14, "level": 0.40},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 6400.0, "res": 0.10, "drive": 0.05},
    "ampEnv": {"a": 0.002, "d": 1.25, "s": 0.04, "r": 0.75},
    "cathedral": {"amount": 0.24, "size": 0.50, "time": 0.44, "darkness": 0.28}
}))

PRESETS.append(make_preset(B2, "Medieval Harmonium", "Warm trembling bellows harmonium with nostalgic wooden reed texture.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["Harmonium"], "oct": 0, "level": 0.82},
        {"engine": ENG["MedievalWind"], "wave": 10, "oct": 0, "fine": 4.0, "wtPos": 0.38, "level": 0.48},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2800.0, "res": 0.12, "drive": 0.08},
    "ampEnv": {"a": 0.09, "d": 0.6, "s": 0.88, "r": 0.95},
    "cathedral": {"amount": 0.32, "size": 0.58, "time": 0.52, "darkness": 0.40}
}))

PRESETS.append(make_preset(B2, "Reed Organ", "Intimate pump-bellows reed organ with gentle mechanical airflow swell.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["MedievalWind"], "wave": 12, "oct": 0, "wtPos": 0.48, "level": 0.78},
        {"engine": ENG["Sample"], "sample": SAMP["Harmonium"], "oct": -1, "level": 0.46},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2600.0, "res": 0.14, "drive": 0.08},
    "ampEnv": {"a": 0.07, "d": 0.5, "s": 0.90, "r": 0.85},
    "cathedral": {"amount": 0.28, "size": 0.52, "time": 0.48, "darkness": 0.42}
}))

PRESETS.append(make_preset(B2, "Ancient Chamber Organ", "Sweet woody portative chamber organ for Renaissance polyphony.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Additive"], "wave": WAVE["MedievalOrgan"], "oct": 0, "wtPos": 0.25, "level": 0.78},
        {"engine": ENG["Sample"], "sample": SAMP["ChurchOrgan"], "oct": 0, "level": 0.44},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 3400.0, "res": 0.10, "drive": 0.05},
    "ampEnv": {"a": 0.04, "d": 0.4, "s": 0.90, "r": 0.95},
    "cathedral": {"amount": 0.34, "size": 0.60, "time": 0.54, "darkness": 0.36}
}))

# ==============================================================================
# BANK III — ANCIENT FANTASY (Hybrid Medieval + Dungeon Synth Worlds) [41..60]
# Every hybrid combines at least two genuinely different sound sources!
# ==============================================================================
B3 = "Ancient Fantasy"

PRESETS.append(make_preset(B3, "Haunted Lute", "Wooden plucked lute processed through aged 1995 cassette warmth & crypt tail.", {
    "synthMode": SYNTH["DegradedTape"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["MedievalLute"], "oct": 0, "level": 0.82},
        {"engine": ENG["PluckedString"], "wave": 0, "oct": 0, "wtPos": 0.32, "level": 0.50},
        {"engine": ENG["Sample"], "sample": SAMP["DarkAtmos"], "oct": -1, "level": 0.22}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2400.0, "res": 0.14, "drive": 0.12},
    "ampEnv": {"a": 0.003, "d": 1.6, "s": 0.08, "r": 2.2},
    "tape": {"amount": 0.42, "model": TAPE["OldCassette"], "wow": 0.28, "hiss": 0.14, "freqLoss": 0.32},
    "cathedral": {"amount": 0.58, "size": 0.82, "time": 0.76, "darkness": 0.58}
}))

PRESETS.append(make_preset(B3, "Frozen Harp", "Plucked ancient harp layered with icy spectral wind & glacial shimmer.", {
    "synthMode": SYNTH["HauntedDigital"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["AncientHarp"], "oct": 0, "level": 0.80},
        {"engine": ENG["PluckedString"], "wave": 4, "oct": 0, "wtPos": 0.45, "level": 0.45},
        {"engine": ENG["Sample"], "sample": SAMP["Wind"], "oct": 0, "level": 0.25}
    ],
    "filter": {"type": FLT["SVF_Dark"], "cutoff": 3600.0, "res": 0.20, "drive": 0.05},
    "ampEnv": {"a": 0.005, "d": 2.6, "s": 0.14, "r": 3.4},
    "frost": {"amount": 0.56, "iceRes": 0.48, "frozenDelay": 0.48, "crystal": 0.42, "temperature": 0.16},
    "cathedral": {"amount": 0.68, "size": 0.88, "time": 0.82, "darkness": 0.45}
}))

PRESETS.append(make_preset(B3, "Black Cathedral Organ", "Colossal gothic pipe organ fused with sub-abyssal synth drone.", {
    "synthMode": SYNTH["AncientAnalog"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["ChurchOrgan"], "oct": 0, "level": 0.84},
        {"engine": ENG["Wavetable"], "wave": WAVE["AbyssalDrone"], "oct": -1, "unison": 3, "detune": 0.22, "level": 0.52},
        {"engine": ENG["Additive"], "wave": WAVE["MedievalOrgan"], "oct": -2, "level": 0.40}
    ],
    "filter": {"type": FLT["Ladder24"], "cutoff": 1950.0, "res": 0.20, "drive": 0.26},
    "ampEnv": {"a": 0.08, "d": 1.0, "s": 0.88, "r": 3.4},
    "cathedral": {"amount": 0.78, "size": 0.96, "time": 0.88, "darkness": 0.65, "convMix": 0.52, "ir": 0}
}))

PRESETS.append(make_preset(B3, "Ancient Synth Flute", "Breathy wooden flute blended with warm analog string pad.", {
    "synthMode": SYNTH["OldKeyboard"],
    "osc": [
        {"engine": ENG["MedievalWind"], "wave": 2, "oct": 0, "wtPos": 0.42, "level": 0.78},
        {"engine": ENG["Analog"], "wave": WAVE["AncientSaw"], "oct": -1, "unison": 3, "detune": 0.18, "level": 0.36}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2600.0, "res": 0.16, "drive": 0.08},
    "ampEnv": {"a": 0.08, "d": 0.8, "s": 0.84, "r": 2.2},
    "tape": {"amount": 0.26, "model": TAPE["OldCassette"], "wow": 0.18},
    "cathedral": {"amount": 0.54, "size": 0.80, "time": 0.74, "darkness": 0.50}
}))

PRESETS.append(make_preset(B3, "Forgotten Harpsichord", "Harpsichord + distant misty choir decaying on damaged reel tape.", {
    "synthMode": SYNTH["DegradedTape"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["Harpsichord"], "oct": 0, "level": 0.82},
        {"engine": ENG["Sample"], "sample": SAMP["ChoirTextures"], "oct": 0, "level": 0.34}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2900.0, "res": 0.14, "drive": 0.12},
    "ampEnv": {"a": 0.004, "d": 1.8, "s": 0.16, "r": 2.8},
    "tape": {"amount": 0.45, "model": TAPE["DamagedReel"], "wow": 0.30, "age": 0.45},
    "cathedral": {"amount": 0.64, "size": 0.86, "time": 0.78, "darkness": 0.58}
}))

PRESETS.append(make_preset(B3, "Spectral Recorder", "Wooden recorder with cold glacial delay modulation and phantom echoes.", {
    "synthMode": SYNTH["HauntedDigital"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["WoodenRecorder"], "oct": 0, "level": 0.78},
        {"engine": ENG["MedievalWind"], "wave": 0, "oct": 0, "fine": 5.0, "level": 0.44},
        {"engine": ENG["Granular"], "sample": SAMP["DarkAtmos"], "oct": 0, "level": 0.24}
    ],
    "filter": {"type": FLT["SVF_Dark"], "cutoff": 2800.0, "res": 0.18, "drive": 0.06},
    "ampEnv": {"a": 0.07, "d": 0.8, "s": 0.84, "r": 2.6},
    "frost": {"amount": 0.50, "iceRes": 0.40, "frozenDelay": 0.55, "mod": 0.40},
    "cathedral": {"amount": 0.66, "size": 0.86, "time": 0.80, "darkness": 0.52}
}))

PRESETS.append(make_preset(B3, "Medieval Dream Pad", "Nostalgic fairytale blend of harp shimmer, harmonium warmth, and dark pad.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["Harmonium"], "oct": 0, "level": 0.55},
        {"engine": ENG["Wavetable"], "wave": WAVE["HollowPipe"], "oct": -1, "unison": 4, "detune": 0.22, "level": 0.65},
        {"engine": ENG["PluckedString"], "wave": 4, "oct": 1, "wtPos": 0.55, "level": 0.30}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2100.0, "res": 0.14, "drive": 0.08},
    "ampEnv": {"a": 0.85, "d": 1.8, "s": 0.84, "r": 3.8},
    "fx": {"chorusMix": 0.30, "delayMix": 0.22},
    "cathedral": {"amount": 0.64, "size": 0.85, "time": 0.78, "darkness": 0.48}
}))

PRESETS.append(make_preset(B3, "Broken Royal Organ", "Majestic court chamber organ decaying with tape wobble and antique dust.", {
    "synthMode": SYNTH["OldKeyboard"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["ChurchOrgan"], "oct": 0, "level": 0.76},
        {"engine": ENG["MedievalWind"], "wave": 10, "oct": -1, "fine": -9.0, "level": 0.48}
    ],
    "filter": {"type": FLT["Ladder24"], "cutoff": 1950.0, "res": 0.18, "drive": 0.18},
    "ampEnv": {"a": 0.06, "d": 0.9, "s": 0.86, "r": 2.4},
    "ruins": {"amount": 0.32, "pitchDrift": 0.26, "dust": 0.25, "crackle": 0.22},
    "tape": {"amount": 0.44, "model": TAPE["DamagedReel"], "wow": 0.32, "flutter": 0.20},
    "cathedral": {"amount": 0.62, "size": 0.84, "time": 0.76, "ir": 2}
}))

PRESETS.append(make_preset(B3, "Dark Castle Strings", "Bowed hurdy-gurdy strings fused with somber analog saw ensemble.", {
    "synthMode": SYNTH["AncientAnalog"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["HurdyGurdy"], "oct": 0, "level": 0.58},
        {"engine": ENG["Analog"], "wave": WAVE["AncientSaw"], "oct": 0, "unison": 5, "detune": 0.26, "level": 0.72},
        {"engine": ENG["Analog"], "wave": WAVE["Saw"], "oct": -1, "level": 0.40}
    ],
    "filter": {"type": FLT["Ladder24"], "cutoff": 1750.0, "res": 0.20, "drive": 0.20},
    "ampEnv": {"a": 0.45, "d": 1.4, "s": 0.84, "r": 3.0},
    "cathedral": {"amount": 0.62, "size": 0.84, "time": 0.78, "darkness": 0.58}
}))

PRESETS.append(make_preset(B3, "Frozen Medieval Choir", "Monastic choir voices crystallized by sub-zero Frost resonance.", {
    "synthMode": SYNTH["HauntedDigital"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["ChoirTextures"], "oct": 0, "level": 0.78},
        {"engine": ENG["Wavetable"], "wave": WAVE["HauntedChoir"], "oct": 0, "unison": 4, "detune": 0.25, "level": 0.50}
    ],
    "filter": {"type": FLT["SVF_Dark"], "cutoff": 2200.0, "res": 0.22, "drive": 0.08},
    "ampEnv": {"a": 0.80, "d": 1.6, "s": 0.86, "r": 4.0},
    "frost": {"amount": 0.65, "iceRes": 0.58, "windAmount": 0.35, "crystal": 0.50, "temperature": 0.12},
    "cathedral": {"amount": 0.76, "size": 0.92, "time": 0.86, "ir": 2}
}))

PRESETS.append(make_preset(B3, "Hollow Psaltery", "Plucked psaltery strings answered by hollow woodwind pipe sustain.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["PluckedString"], "wave": 6, "oct": 0, "wtPos": 0.20, "sub": 0.25, "level": 0.76},
        {"engine": ENG["Wavetable"], "wave": WAVE["HollowPipe"], "oct": -1, "level": 0.42}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 3400.0, "res": 0.16, "drive": 0.08},
    "ampEnv": {"a": 0.004, "d": 1.9, "s": 0.20, "r": 2.4},
    "cathedral": {"amount": 0.56, "size": 0.78, "time": 0.72, "darkness": 0.50}
}))

PRESETS.append(make_preset(B3, "Ghostly Hurdy-Gurdy", "Spinning hurdy-gurdy drone and wheel melody faded into foggy tape.", {
    "synthMode": SYNTH["DegradedTape"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["HurdyGurdy"], "oct": 0, "level": 0.78},
        {"engine": ENG["Wavetable"], "wave": WAVE["SubAbyss"], "oct": -1, "level": 0.38}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2100.0, "res": 0.20, "drive": 0.16},
    "ampEnv": {"a": 0.12, "d": 1.0, "s": 0.86, "r": 2.8},
    "tape": {"amount": 0.48, "model": TAPE["DamagedReel"], "wow": 0.32, "freqLoss": 0.35},
    "cathedral": {"amount": 0.62, "size": 0.84, "time": 0.78, "darkness": 0.60}
}))

PRESETS.append(make_preset(B3, "Ruined Kingdom Bells", "Tower bells + hammered dulcimer echoing over ruined stone walls.", {
    "synthMode": SYNTH["DegradedTape"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["MedievalBells"], "oct": 0, "level": 0.76},
        {"engine": ENG["Sample"], "sample": SAMP["DulcimerPsaltery"], "oct": 0, "level": 0.52},
        {"engine": ENG["Sample"], "sample": SAMP["StoneAmbience"], "oct": 0, "level": 0.28}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2800.0, "res": 0.16, "drive": 0.14},
    "ampEnv": {"a": 0.004, "d": 2.6, "s": 0.12, "r": 3.4},
    "ruins": {"amount": 0.36, "pitchDrift": 0.22, "crackle": 0.24, "dust": 0.22},
    "cathedral": {"amount": 0.72, "size": 0.90, "time": 0.84, "convMix": 0.45, "ir": 0}
}))

PRESETS.append(make_preset(B3, "Ancient Wind Organ", "Reed organ blended with howling mountain wind and icy upper harmonics.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["Harmonium"], "oct": 0, "level": 0.74},
        {"engine": ENG["Sample"], "sample": SAMP["Wind"], "oct": 0, "level": 0.42},
        {"engine": ENG["MedievalWind"], "wave": 11, "oct": -1, "level": 0.40}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2200.0, "res": 0.16, "drive": 0.10},
    "ampEnv": {"a": 0.25, "d": 1.2, "s": 0.86, "r": 3.2},
    "frost": {"amount": 0.38, "windAmount": 0.45, "iceRes": 0.30},
    "cathedral": {"amount": 0.64, "size": 0.86, "time": 0.80, "darkness": 0.55}
}))

PRESETS.append(make_preset(B3, "Black Forest Harp", "Mysterious woodland harp layered with nocturnal forest rain and low drone.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["AncientHarp"], "oct": 0, "level": 0.80},
        {"engine": ENG["Sample"], "sample": SAMP["Rain"], "oct": 0, "level": 0.24},
        {"engine": ENG["Wavetable"], "wave": WAVE["HollowPipe"], "oct": -1, "level": 0.32}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 3000.0, "res": 0.12, "drive": 0.06},
    "ampEnv": {"a": 0.006, "d": 2.4, "s": 0.16, "r": 3.0},
    "cathedral": {"amount": 0.58, "size": 0.82, "time": 0.74, "darkness": 0.52}
}))

PRESETS.append(make_preset(B3, "Forgotten Minstrel", "Lute pluck paired with melancholic wooden recorder undertone on warm tape.", {
    "synthMode": SYNTH["DegradedTape"],
    "osc": [
        {"engine": ENG["PluckedString"], "wave": 0, "oct": 0, "wtPos": 0.35, "level": 0.78},
        {"engine": ENG["MedievalWind"], "wave": 0, "oct": 0, "wtPos": 0.28, "level": 0.36}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 3100.0, "res": 0.12, "drive": 0.08},
    "ampEnv": {"a": 0.004, "d": 1.5, "s": 0.28, "r": 2.0},
    "tape": {"amount": 0.34, "model": TAPE["OldCassette"], "wow": 0.20, "hiss": 0.12},
    "cathedral": {"amount": 0.48, "size": 0.74, "time": 0.66, "darkness": 0.45}
}))

PRESETS.append(make_preset(B3, "Underground Lyre", "Plucked lyre resonating inside a damp echoing subterranean cavern.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["PluckedString"], "wave": 8, "oct": 0, "wtPos": 0.42, "sub": 0.28, "level": 0.80},
        {"engine": ENG["Sample"], "sample": SAMP["StoneAmbience"], "oct": 0, "level": 0.34}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2600.0, "res": 0.18, "drive": 0.10},
    "ampEnv": {"a": 0.004, "d": 2.0, "s": 0.10, "r": 2.8},
    "cathedral": {"amount": 0.68, "size": 0.84, "time": 0.78, "lowRes": 0.45, "ir": 1}
}))

PRESETS.append(make_preset(B3, "Abandoned Monastery", "Monastery choir, chamber organ, and gentle fire crackle in stone halls.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["ChurchOrgan"], "oct": -1, "level": 0.72},
        {"engine": ENG["Sample"], "sample": SAMP["ChoirTextures"], "oct": 0, "level": 0.56},
        {"engine": ENG["Sample"], "sample": SAMP["Fire"], "oct": 0, "level": 0.20}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 1800.0, "res": 0.14, "drive": 0.12},
    "ampEnv": {"a": 0.65, "d": 1.8, "s": 0.85, "r": 4.2},
    "cathedral": {"amount": 0.76, "size": 0.92, "time": 0.86, "convMix": 0.48, "ir": 2}
}))

PRESETS.append(make_preset(B3, "Eternal Medieval Drone", "Infinite cathedral sustain merging hurdy-gurdy drone and ancient organ.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["HurdyGurdy"], "oct": -1, "level": 0.68},
        {"engine": ENG["Additive"], "wave": WAVE["MedievalOrgan"], "oct": -1, "wtPos": 0.35, "level": 0.58},
        {"engine": ENG["Wavetable"], "wave": WAVE["SubAbyss"], "oct": -2, "level": 0.42}
    ],
    "filter": {"type": FLT["Ladder24"], "cutoff": 1150.0, "res": 0.22, "drive": 0.18},
    "ampEnv": {"a": 1.8, "d": 2.5, "s": 0.90, "r": 6.0},
    "cathedral": {"amount": 0.82, "size": 0.96, "time": 0.92, "infinite": True, "convMix": 0.45, "ir": 0}
}))

PRESETS.append(make_preset(B3, "Last Kingdom", "Melancholic hybrid of lute, distant choir, and warm cassette synth strings.", {
    "synthMode": SYNTH["DegradedTape"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["MedievalLute"], "oct": 0, "level": 0.72},
        {"engine": ENG["Sample"], "sample": SAMP["ChoirTextures"], "oct": 0, "level": 0.45},
        {"engine": ENG["Analog"], "wave": WAVE["AncientSaw"], "oct": -1, "unison": 3, "detune": 0.20, "level": 0.42}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2100.0, "res": 0.15, "drive": 0.12},
    "ampEnv": {"a": 0.04, "d": 1.8, "s": 0.45, "r": 3.2},
    "tape": {"amount": 0.38, "model": TAPE["OldCassette"], "wow": 0.22, "headBump": 0.35},
    "cathedral": {"amount": 0.64, "size": 0.86, "time": 0.78, "darkness": 0.55}
}))

# ==============================================================================
# BANK IV — EXPERIMENTAL & EXTREMES (Royal Ensemble, Fairytale, Extreme Engines) [61..80]
# ==============================================================================
B4 = "Experimental & Extremes"

PRESETS.append(make_preset(B4, "Royal String Ensemble", "Warm vintage court string ensemble with natural bow swell.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Analog"], "wave": WAVE["AncientSaw"], "oct": 0, "unison": 5, "detune": 0.22, "level": 0.78},
        {"engine": ENG["Sample"], "sample": SAMP["HurdyGurdy"], "oct": 0, "level": 0.34},
        {"engine": ENG["Wavetable"], "wave": WAVE["HollowPipe"], "oct": -1, "level": 0.30}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2600.0, "res": 0.12, "drive": 0.08},
    "ampEnv": {"a": 0.32, "d": 1.2, "s": 0.84, "r": 2.2},
    "fx": {"chorusMix": 0.32, "chorusRate": 0.38, "chorusDepth": 0.45},
    "cathedral": {"amount": 0.44, "size": 0.72, "time": 0.64, "darkness": 0.42}
}))

PRESETS.append(make_preset(B4, "Fairytale Bells", "Nostalgic storybook small bells and warm chimes (wistful, non-cheesy).", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["FM"], "wave": WAVE["Sine"], "oct": 1, "wtPos": 0.20, "level": 0.74},
        {"engine": ENG["Sample"], "sample": SAMP["MedievalBells"], "oct": 0, "level": 0.50},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 3800.0, "res": 0.10, "drive": 0.04},
    "ampEnv": {"a": 0.004, "d": 1.8, "s": 0.08, "r": 2.2},
    "tape": {"amount": 0.22, "model": TAPE["OldCassette"], "wow": 0.14},
    "cathedral": {"amount": 0.48, "size": 0.70, "time": 0.62, "darkness": 0.42}
}))

PRESETS.append(make_preset(B4, "Dusty Celesta", "Antique felt-hammer celesta dusted with vinyl crackle and cassette age.", {
    "synthMode": SYNTH["DegradedTape"],
    "osc": [
        {"engine": ENG["FM"], "wave": WAVE["Triangle"], "oct": 1, "wtPos": 0.18, "level": 0.78},
        {"engine": ENG["Sample"], "sample": SAMP["AncientPiano"], "oct": 1, "level": 0.32},
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 3100.0, "res": 0.10, "drive": 0.08},
    "ampEnv": {"a": 0.003, "d": 1.4, "s": 0.06, "r": 1.8},
    "ruins": {"amount": 0.36, "crackle": 0.38, "dust": 0.40, "pitchDrift": 0.18},
    "tape": {"amount": 0.38, "model": TAPE["OldCassette"], "wow": 0.25, "hiss": 0.24},
    "cathedral": {"amount": 0.46, "size": 0.68, "time": 0.60, "darkness": 0.48}
}))

PRESETS.append(make_preset(B4, "Castle Atmosphere", "Airy stone courtyard tone with wind, distant rain, and soft pipe shimmer.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["StoneAmbience"], "oct": 0, "level": 0.62},
        {"engine": ENG["Sample"], "sample": SAMP["Wind"], "oct": 0, "level": 0.42},
        {"engine": ENG["Wavetable"], "wave": WAVE["HollowPipe"], "oct": 0, "level": 0.36}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 1950.0, "res": 0.16, "drive": 0.06},
    "ampEnv": {"a": 1.8, "d": 2.4, "s": 0.85, "r": 5.0},
    "cathedral": {"amount": 0.72, "size": 0.90, "time": 0.84, "darkness": 0.52, "convMix": 0.45, "ir": 0}
}))

PRESETS.append(make_preset(B4, "Monastery Choir", "Warm sacred abbey choir echoing softly through ancient timber & stone.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["ChoirTextures"], "oct": 0, "level": 0.86},
        {"engine": ENG["Sample"], "sample": SAMP["Harmonium"], "oct": -1, "level": 0.32}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2200.0, "res": 0.10, "drive": 0.06},
    "ampEnv": {"a": 0.55, "d": 1.4, "s": 0.86, "r": 3.4},
    "cathedral": {"amount": 0.70, "size": 0.88, "time": 0.82, "darkness": 0.50, "convMix": 0.48, "ir": 2}
}))

PRESETS.append(make_preset(B4, "Soft Choir", "Gentle ethereal vocal ensemble for wistful medieval passages.", {
    "synthMode": SYNTH["MedievalTexture"],
    "osc": [
        {"engine": ENG["Wavetable"], "wave": WAVE["HauntedChoir"], "oct": 0, "unison": 4, "detune": 0.18, "wtPos": 0.18, "level": 0.76},
        {"engine": ENG["Sample"], "sample": SAMP["ChoirTextures"], "oct": 0, "level": 0.52}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 2400.0, "res": 0.10, "drive": 0.04},
    "ampEnv": {"a": 0.65, "d": 1.4, "s": 0.82, "r": 3.0},
    "fx": {"chorusMix": 0.25},
    "cathedral": {"amount": 0.58, "size": 0.78, "time": 0.72, "darkness": 0.45}
}))

PRESETS.append(make_preset(B4, "Damaged Cassette 1994", "Chewed-up black-ambient cassette tape with heavy wow, hiss, and dropouts.", {
    "synthMode": SYNTH["DegradedTape"],
    "osc": [
        {"engine": ENG["Sample"], "sample": SAMP["AncientPiano"], "oct": 0, "level": 0.72},
        {"engine": ENG["Wavetable"], "wave": WAVE["CorruptedTape"], "oct": -1, "level": 0.55}
    ],
    "filter": {"type": FLT["LowPass"], "cutoff": 1400.0, "res": 0.20, "drive": 0.28},
    "ampEnv": {"a": 0.08, "d": 1.8, "s": 0.62, "r": 2.8},
    "tape": {"amount": 0.86, "model": TAPE["OldCassette"], "sat": 0.65, "wow": 0.72, "flutter": 0.52,
             "age": 0.80, "hiss": 0.48, "crackle": 0.42, "dropouts": 0.42, "freqLoss": 0.58, "headBump": 0.60},
    "cathedral": {"amount": 0.45, "size": 0.70, "time": 0.66}
}))

extra_extremes = [
    ("Archive From 1347", "Forgotten Archive tape pushed to catastrophic oxide collapse.", {
        "synthMode": SYNTH["DegradedTape"],
        "osc": [{"engine": ENG["Sample"], "sample": SAMP["ChurchOrgan"], "oct": 0, "level": 0.80},
                {"engine": ENG["Wavetable"], "wave": WAVE["CorruptedTape"], "oct": -1, "level": 0.55}],
        "tape": {"amount": 0.94, "model": TAPE["ForgottenArchive"], "sat": 0.78, "wow": 0.75, "flutter": 0.58,
                 "speed": 0.72, "age": 0.90, "hiss": 0.55, "crackle": 0.50, "dropouts": 0.48, "freqLoss": 0.72, "magDmg": 0.65},
        "ruins": {"amount": 0.62, "crackle": 0.55, "dust": 0.55, "sigDecay": 0.35},
        "cathedral": {"amount": 0.60, "size": 0.84, "time": 0.78, "ir": 2}
    }),
    ("Glacial Monolith", "Maximum Frost Engine ice comb resonances in an infinite cathedral.", {
        "synthMode": SYNTH["HauntedDigital"],
        "osc": [{"engine": ENG["Wavetable"], "wave": WAVE["IronCathedral"], "oct": -1, "unison": 4, "detune": 0.28, "level": 0.78},
                {"engine": ENG["Sample"], "sample": SAMP["Wind"], "oct": 0, "level": 0.50}],
        "frost": {"amount": 0.92, "iceRes": 0.85, "width": 1.0, "coldFlt": 0.82, "mod": 0.60,
                  "air": 0.50, "delay": 0.75, "crystal": 0.78, "temperature": 0.03, "wind": 0.62},
        "cathedral": {"amount": 0.80, "size": 0.96, "time": 0.90, "infinite": True}
    }),
    ("Collapsed Vault", "Extreme Ruins Engine mechanical & analog voltage collapse.", {
        "synthMode": SYNTH["AncientAnalog"],
        "osc": [{"engine": ENG["Analog"], "wave": WAVE["Saw"], "oct": -1, "unison": 4, "detune": 0.32, "level": 0.82},
                {"engine": ENG["Sample"], "sample": SAMP["MetallicImpacts"], "oct": -1, "level": 0.45}],
        "ruins": {"amount": 0.92, "mech": 0.80, "tapeWear": 0.70, "sigDecay": 0.55, "pitchDrift": 0.68,
                  "volInstab": 0.60, "freqLoss": 0.55, "crackle": 0.60, "dust": 0.50, "static": 0.42,
                  "analogDmg": 0.82, "digital": 0.38, "tubeDrive": 0.70, "transDrive": 0.58},
        "cathedral": {"amount": 0.56, "size": 0.80, "time": 0.74, "ir": 1}
    }),
    ("Infinite Abyssal Nave", "Cathedral Engine pushed into colossal endless self-sustaining drone.", {
        "synthMode": SYNTH["MedievalTexture"],
        "osc": [{"engine": ENG["Sample"], "sample": SAMP["MedievalBells"], "oct": -1, "level": 0.70},
                {"engine": ENG["Sample"], "sample": SAMP["ChoirTextures"], "oct": 0, "level": 0.65}],
        "ampEnv": {"a": 0.25, "d": 2.4, "s": 0.85, "r": 6.5},
        "cathedral": {"amount": 0.92, "size": 1.0, "time": 0.98, "early": 0.65, "late": 0.95, "diffusion": 0.92,
                      "damping": 0.70, "preDelay": 60.0, "width": 1.0, "distance": 0.65, "darkness": 0.72,
                      "lowRes": 0.70, "infinite": True, "convMix": 0.68, "ir": 0}
    }),
    ("One-Bit Crypt", "Crushed 2.5-bit clocked ruins colliding with deep stone reverb.", {
        "synthMode": SYNTH["HauntedDigital"],
        "osc": [{"engine": ENG["FM"], "wave": WAVE["Square"], "oct": -1, "wtPos": 0.62, "level": 0.80},
                {"engine": ENG["Wavetable"], "wave": WAVE["HauntedChoir"], "oct": 0, "level": 0.48}],
        "ruins": {"amount": 0.84, "digital": 0.90, "bitDepth": 2.5, "srReduce": 0.76, "clockInstab": 0.80,
                  "freqLoss": 0.45, "static": 0.32},
        "cathedral": {"amount": 0.68, "size": 0.86, "time": 0.80, "darkness": 0.75, "ir": 1}
    }),
    ("Warped Reel Requiem", "Slowed half-speed damaged reel-to-reel funeral hymn.", {
        "synthMode": SYNTH["DegradedTape"],
        "osc": [{"engine": ENG["Sample"], "sample": SAMP["AncientPiano"], "oct": 0, "level": 0.76},
                {"engine": ENG["Sample"], "sample": SAMP["ChurchOrgan"], "oct": -1, "level": 0.60}],
        "tape": {"amount": 0.88, "model": TAPE["DamagedReel"], "speed": 0.50, "wow": 0.80, "flutter": 0.50,
                 "sat": 0.62, "headBump": 0.75, "stereoInstab": 0.70, "dropouts": 0.32},
        "cathedral": {"amount": 0.72, "size": 0.88, "time": 0.82}
    }),
    ("Permafrost Catacomb", "Frost and Cathedral maxed together for desolate sub-zero space.", {
        "synthMode": SYNTH["HauntedDigital"],
        "osc": [{"engine": ENG["Granular"], "sample": SAMP["StoneAmbience"], "oct": -1, "wtPos": 0.62, "level": 0.70},
                {"engine": ENG["Sample"], "sample": SAMP["Wind"], "oct": 0, "level": 0.52}],
        "ampEnv": {"a": 1.6, "d": 2.4, "s": 0.85, "r": 5.5},
        "frost": {"amount": 0.88, "iceRes": 0.80, "wind": 0.72, "crystal": 0.72, "delay": 0.70, "temp": 0.02},
        "cathedral": {"amount": 0.84, "size": 0.96, "time": 0.88, "darkness": 0.68, "ir": 1}
    }),
    ("Plague Bell Archive", "Demonic frequency-shifted bronze bells on rotting tape.", {
        "synthMode": SYNTH["DegradedTape"],
        "osc": [{"engine": ENG["Sample"], "sample": SAMP["MedievalBells"], "oct": -1, "level": 0.84},
                {"engine": ENG["FM"], "wave": WAVE["IronCathedral"], "oct": 0, "wtPos": 0.74, "level": 0.52}],
        "ampEnv": {"a": 0.005, "d": 2.6, "s": 0.14, "r": 3.4},
        "fx": {"shiftMix": 0.55, "shiftHz": -22.0, "dist": 0.30},
        "tape": {"amount": 0.74, "model": TAPE["ForgottenArchive"], "magDmg": 0.60, "wow": 0.52, "crackle": 0.50},
        "cathedral": {"amount": 0.74, "size": 0.90, "time": 0.84}
    }),
    ("Clockwork Sepulchre", "Rhythmic mechanical ruin clicks driving resonant icy frost.", {
        "synthMode": SYNTH["HauntedDigital"],
        "osc": [{"engine": ENG["Sample"], "sample": SAMP["CreakingDoors"], "oct": -1, "level": 0.66},
                {"engine": ENG["Sample"], "sample": SAMP["MetallicImpacts"], "oct": 0, "level": 0.60}],
        "ruins": {"amount": 0.82, "mech": 0.90, "digital": 0.52, "bitDepth": 7.0, "crackle": 0.58},
        "frost": {"amount": 0.62, "iceRes": 0.75, "delay": 0.58},
        "cathedral": {"amount": 0.66, "size": 0.82, "time": 0.76}
    }),
    ("Melancholy Tape Stop", "Sorrowful decaying keys with heavy wow and magnetic smear.", {
        "synthMode": SYNTH["DegradedTape"],
        "osc": [{"engine": ENG["Sample"], "sample": SAMP["AncientPiano"], "oct": 0, "level": 0.78},
                {"engine": ENG["Sample"], "sample": SAMP["Harpsichord"], "oct": 0, "fine": -12.0, "level": 0.40}],
        "ampEnv": {"a": 0.006, "d": 2.0, "s": 0.18, "r": 2.6},
        "tape": {"amount": 0.86, "model": TAPE["OldCassette"], "wow": 0.82, "flutter": 0.62,
                 "dropouts": 0.40, "headBump": 0.65, "magDmg": 0.58},
        "cathedral": {"amount": 0.64, "size": 0.82, "time": 0.76}
    }),
    ("Cryogenic Crypt", "Icy flanger + granular wind + infinite frozen stone sustain.", {
        "synthMode": SYNTH["HauntedDigital"],
        "osc": [{"engine": ENG["Wavetable"], "wave": WAVE["HollowPipe"], "oct": -1, "unison": 5, "detune": 0.32, "level": 0.74},
                {"engine": ENG["Sample"], "sample": SAMP["Wind"], "oct": 0, "level": 0.58}],
        "ampEnv": {"a": 1.4, "d": 2.4, "s": 0.85, "r": 5.2},
        "fx": {"flangerMix": 0.52, "flangerRate": 0.08, "flangerFb": 0.70, "stereoWidth": 1.45},
        "frost": {"amount": 0.90, "iceRes": 0.76, "width": 1.0, "coldFlt": 0.80, "crystal": 0.70, "temp": 0.04},
        "cathedral": {"amount": 0.78, "size": 0.94, "time": 0.88, "infinite": True, "ir": 1}
    }),
    ("Obsidian Harpsichord", "Harpsichord crushed through 4.5-bit logic and warped magnetic tape.", {
        "synthMode": SYNTH["DegradedTape"],
        "osc": [{"engine": ENG["Sample"], "sample": SAMP["Harpsichord"], "oct": 0, "level": 0.84},
                {"engine": ENG["FM"], "wave": WAVE["FuneralBell"], "oct": -1, "wtPos": 0.45, "level": 0.42}],
        "ampEnv": {"a": 0.003, "d": 1.4, "s": 0.12, "r": 2.2},
        "ruins": {"amount": 0.70, "digital": 0.65, "bitDepth": 4.5, "srReduce": 0.40, "analogDmg": 0.48},
        "tape": {"amount": 0.64, "model": TAPE["ForgottenArchive"], "wow": 0.42, "sat": 0.58},
        "cathedral": {"amount": 0.62, "size": 0.82, "time": 0.76}
    }),
    ("Void Of The Ancients", "Maximum dark atmosphere: all 5 signature engines pushed to the abyss.", {
        "synthMode": SYNTH["DegradedTape"],
        "osc": [{"engine": ENG["Wavetable"], "wave": WAVE["AbyssalDrone"], "oct": -2, "unison": 5, "detune": 0.40, "level": 0.82, "sub": 0.60},
                {"engine": ENG["Granular"], "sample": SAMP["DarkAtmos"], "oct": -1, "wtPos": 0.82, "level": 0.64},
                {"engine": ENG["Sample"], "sample": SAMP["DistantDrones"], "oct": -1, "level": 0.52}],
        "filter": {"type": FLT["Ladder24"], "cutoff": 520.0, "res": 0.34, "drive": 0.42},
        "ampEnv": {"a": 2.6, "d": 3.2, "s": 0.90, "r": 7.5},
        "ruins": {"amount": 0.72, "analogDmg": 0.60, "crackle": 0.48, "pitchDrift": 0.44, "sigDecay": 0.32},
        "tape": {"amount": 0.74, "model": TAPE["ForgottenArchive"], "speed": 0.68, "wow": 0.54, "magDmg": 0.58},
        "frost": {"amount": 0.68, "iceRes": 0.64, "wind": 0.58, "temp": 0.05},
        "cathedral": {"amount": 0.90, "size": 1.0, "time": 0.96, "infinite": True, "convMix": 0.62, "ir": 0}
    }),
]

for nm, desc, ov in extra_extremes:
    PRESETS.append(make_preset(B4, nm, desc, ov))

# ==============================================================================
# BANK V — OLD-SCHOOL AGGRESSIVE DUNGEON SYNTH (Lamentation / Faerhaaven) [81..90]
# Loud, sharp, nasal, primitive, unstable vintage 90s keyboard tones with headroom!
# ==============================================================================
B5 = "Old-School Aggressive"

old_school_bank = [
    ("ROTTEN PIANO", "Harsh slightly detuned digital piano with aggressive attack, metallic upper harmonics & mild tape crunch.", {
        "synthMode": SYNTH["OldKeyboard"], "masterVolume": 0.86,
        "osc": [
            {"engine": ENG["Sample"], "sample": SAMP["AncientPiano"], "oct": 0, "fine": 6.0, "level": 0.82},
            {"engine": ENG["FM"], "wave": WAVE["FuneralBell"], "oct": 0, "fine": -8.0, "wtPos": 0.48, "level": 0.46},
            {"engine": ENG["Analog"], "wave": WAVE["Saw"], "oct": 0, "detune": 0.12, "level": 0.28}
        ],
        "filter": {"type": FLT["LowPass"], "cutoff": 4200.0, "res": 0.22, "drive": 0.24, "envAmt": 0.30, "keyTrack": 0.50},
        "ampEnv": {"a": 0.002, "d": 1.05, "s": 0.14, "r": 0.34},
        "fltEnv": {"a": 0.002, "d": 0.60, "s": 0.22, "r": 0.35},
        "tape": {"amount": 0.34, "model": TAPE["OldCassette"], "sat": 0.38, "wow": 0.22, "flutter": 0.22, "hiss": 0.10, "freqLoss": 0.16},
        "cathedral": {"amount": 0.20, "size": 0.56, "time": 0.38, "darkness": 0.54},
        "oldSchool": {
            "attackSharpness": 0.80, "upperHarmonics": 0.72, "keyboardDistortion": 0.48,
            "pitchInstability": 0.42, "analogSaturation": 0.36, "cassetteCrunch": 0.46,
            "transientEmphasis": 0.70, "monoWidth": 0.35, "tremoloDepth": 0.0, "organNasality": 0.22
        }
    }),
    ("TREMBLING ORGAN", "Loud primitive organ with unstable pitch, strong tremolo, nasal harmonics & rough saturation.", {
        "synthMode": SYNTH["OldKeyboard"], "masterVolume": 0.85,
        "osc": [
            {"engine": ENG["Wavetable"], "wave": WAVE["MedievalOrgan"], "oct": 0, "detune": 0.15, "unison": 2, "wtPos": 0.52, "level": 0.80},
            {"engine": ENG["Sample"], "sample": SAMP["ChurchOrgan"], "oct": 0, "fine": -9.0, "level": 0.48},
            {"engine": ENG["Analog"], "wave": WAVE["Square"], "oct": -1, "level": 0.32}
        ],
        "filter": {"type": FLT["LowPass"], "cutoff": 3400.0, "res": 0.28, "drive": 0.30, "keyTrack": 0.45},
        "ampEnv": {"a": 0.006, "d": 0.40, "s": 0.90, "r": 0.28},
        "tape": {"amount": 0.30, "model": TAPE["OldCassette"], "sat": 0.36, "wow": 0.24, "flutter": 0.18, "freqLoss": 0.18},
        "cathedral": {"amount": 0.24, "size": 0.62, "time": 0.44, "darkness": 0.58},
        "oldSchool": {
            "attackSharpness": 0.48, "upperHarmonics": 0.54, "keyboardDistortion": 0.38,
            "pitchInstability": 0.58, "analogSaturation": 0.64, "cassetteCrunch": 0.34,
            "transientEmphasis": 0.32, "monoWidth": 0.30, "tremoloDepth": 0.78, "organNasality": 0.76
        }
    }),
    ("WITCH FLUTE", "Sharp haunting synthetic medieval flute with breath noise, unstable vibrato & biting upper harmonics.", {
        "synthMode": SYNTH["OldKeyboard"], "masterVolume": 0.86,
        "osc": [
            {"engine": ENG["MedievalWind"], "wave": 2, "oct": 0, "wtPos": 0.58, "noise": 0.12, "level": 0.80},
            {"engine": ENG["Sample"], "sample": SAMP["WoodenRecorder"], "oct": 0, "fine": 7.0, "level": 0.46},
            {"engine": ENG["Analog"], "wave": WAVE["Pulse"], "oct": 1, "wtPos": 0.25, "level": 0.20}
        ],
        "filter": {"type": FLT["LowPass"], "cutoff": 3900.0, "res": 0.26, "drive": 0.22, "keyTrack": 0.55},
        "ampEnv": {"a": 0.014, "d": 0.35, "s": 0.86, "r": 0.36},
        "lfo1": {"shape": LFO["Sine"], "rate": 5.4, "depth": 0.26},
        "mod": [[SRC["LFO1"], DST["Pitch"], 0.16]] + [[0, 0, 0.0] for _ in range(7)],
        "tape": {"amount": 0.28, "model": TAPE["OldCassette"], "sat": 0.30, "wow": 0.18, "hiss": 0.12, "freqLoss": 0.16},
        "cathedral": {"amount": 0.24, "size": 0.60, "time": 0.42, "darkness": 0.52},
        "oldSchool": {
            "attackSharpness": 0.55, "upperHarmonics": 0.64, "keyboardDistortion": 0.42,
            "pitchInstability": 0.58, "analogSaturation": 0.44, "cassetteCrunch": 0.32,
            "transientEmphasis": 0.45, "monoWidth": 0.28, "tremoloDepth": 0.18, "organNasality": 0.34
        }
    }),
    ("IRON HARPSICHORD", "Bright aggressive harpsichord with razor pluck transient, metallic resonance, short decay & cassette bite.", {
        "synthMode": SYNTH["OldKeyboard"], "masterVolume": 0.86,
        "osc": [
            {"engine": ENG["Sample"], "sample": SAMP["Harpsichord"], "oct": 0, "level": 0.84},
            {"engine": ENG["PluckedString"], "wave": 3, "oct": 0, "wtPos": 0.68, "level": 0.52},
            {"engine": ENG["FM"], "wave": WAVE["IronCathedral"], "oct": 1, "wtPos": 0.42, "level": 0.26}
        ],
        "filter": {"type": FLT["LowPass"], "cutoff": 5200.0, "res": 0.32, "drive": 0.26, "envAmt": 0.32, "keyTrack": 0.55},
        "ampEnv": {"a": 0.001, "d": 0.72, "s": 0.04, "r": 0.26},
        "fltEnv": {"a": 0.001, "d": 0.42, "s": 0.15, "r": 0.25},
        "tape": {"amount": 0.38, "model": TAPE["OldCassette"], "sat": 0.44, "wow": 0.16, "flutter": 0.20, "freqLoss": 0.14},
        "cathedral": {"amount": 0.18, "size": 0.52, "time": 0.36, "darkness": 0.50},
        "oldSchool": {
            "attackSharpness": 0.86, "upperHarmonics": 0.78, "keyboardDistortion": 0.45,
            "pitchInstability": 0.30, "analogSaturation": 0.42, "cassetteCrunch": 0.62,
            "transientEmphasis": 0.88, "monoWidth": 0.40, "tremoloDepth": 0.0, "organNasality": 0.38
        }
    }),
    ("CURSED KEYBOARD", "Primitive 1990s digital synthesizer using detuned square & pulse waves, strong mids & digital dirt.", {
        "synthMode": SYNTH["HauntedDigital"], "masterVolume": 0.85,
        "osc": [
            {"engine": ENG["Analog"], "wave": WAVE["Square"], "oct": 0, "fine": -7.0, "unison": 2, "detune": 0.16, "level": 0.76},
            {"engine": ENG["Analog"], "wave": WAVE["Pulse"], "oct": 0, "fine": 8.0, "wtPos": 0.32, "level": 0.64},
            {"engine": ENG["Wavetable"], "wave": WAVE["HauntedChoir"], "oct": 1, "level": 0.26}
        ],
        "filter": {"type": FLT["LowPass"], "cutoff": 3200.0, "res": 0.24, "drive": 0.32, "envAmt": 0.24},
        "ampEnv": {"a": 0.003, "d": 0.55, "s": 0.76, "r": 0.38},
        "tape": {"amount": 0.32, "model": TAPE["OldCassette"], "sat": 0.40, "wow": 0.20, "freqLoss": 0.18},
        "cathedral": {"amount": 0.22, "size": 0.58, "time": 0.40, "darkness": 0.56},
        "oldSchool": {
            "attackSharpness": 0.62, "upperHarmonics": 0.60, "keyboardDistortion": 0.68,
            "pitchInstability": 0.38, "analogSaturation": 0.40, "cassetteCrunch": 0.48,
            "transientEmphasis": 0.52, "monoWidth": 0.32, "tremoloDepth": 0.12, "organNasality": 0.48
        }
    }),
    ("CASTLE ALARM", "Piercing medieval organ with fierce nasal resonances, aggressive harmonics & short dark stone verb.", {
        "synthMode": SYNTH["OldKeyboard"], "masterVolume": 0.84,
        "osc": [
            {"engine": ENG["Additive"], "wave": WAVE["MedievalOrgan"], "oct": 0, "wtPos": 0.62, "level": 0.78},
            {"engine": ENG["MedievalWind"], "wave": 10, "oct": 0, "fine": 6.0, "wtPos": 0.55, "level": 0.54},
            {"engine": ENG["Analog"], "wave": WAVE["Saw"], "oct": -1, "level": 0.34}
        ],
        "filter": {"type": FLT["LowPass"], "cutoff": 3850.0, "res": 0.40, "drive": 0.32, "keyTrack": 0.60},
        "ampEnv": {"a": 0.002, "d": 0.30, "s": 0.92, "r": 0.24},
        "tape": {"amount": 0.26, "model": TAPE["OldCassette"], "sat": 0.36, "freqLoss": 0.14},
        "cathedral": {"amount": 0.22, "size": 0.50, "time": 0.34, "darkness": 0.62},
        "oldSchool": {
            "attackSharpness": 0.76, "upperHarmonics": 0.82, "keyboardDistortion": 0.52,
            "pitchInstability": 0.28, "analogSaturation": 0.50, "cassetteCrunch": 0.38,
            "transientEmphasis": 0.64, "monoWidth": 0.25, "tremoloDepth": 0.24, "organNasality": 0.86
        }
    }),
    ("WOODEN BASS", "Dry punchy low-register keyboard with woody plucked attack, short decay & deep driven fundamental.", {
        "synthMode": SYNTH["AncientAnalog"], "masterVolume": 0.88,
        "osc": [
            {"engine": ENG["PluckedString"], "wave": 0, "oct": -1, "wtPos": 0.24, "sub": 0.45, "level": 0.84},
            {"engine": ENG["Analog"], "wave": WAVE["Square"], "oct": -1, "level": 0.56},
            {"engine": ENG["Sample"], "sample": SAMP["AncientPiano"], "oct": -1, "level": 0.34}
        ],
        "filter": {"type": FLT["Ladder24"], "cutoff": 1450.0, "res": 0.26, "drive": 0.34, "envAmt": 0.42, "keyTrack": 0.40},
        "ampEnv": {"a": 0.002, "d": 0.44, "s": 0.28, "r": 0.18},
        "fltEnv": {"a": 0.001, "d": 0.26, "s": 0.12, "r": 0.16},
        "tape": {"amount": 0.22, "model": TAPE["OldCassette"], "sat": 0.34, "headBump": 0.42, "freqLoss": 0.20},
        "cathedral": {"amount": 0.10, "size": 0.38, "time": 0.26, "darkness": 0.68},
        "oldSchool": {
            "attackSharpness": 0.68, "upperHarmonics": 0.28, "keyboardDistortion": 0.36,
            "pitchInstability": 0.16, "analogSaturation": 0.58, "cassetteCrunch": 0.30,
            "transientEmphasis": 0.72, "monoWidth": 0.15, "tremoloDepth": 0.0, "organNasality": 0.18
        }
    }),
    ("BLACK CHIMES", "Loud metallic medieval bell tones with unstable tuning, sharp transients, rough highs & dark resonance.", {
        "synthMode": SYNTH["HauntedDigital"], "masterVolume": 0.85,
        "osc": [
            {"engine": ENG["FM"], "wave": WAVE["FuneralBell"], "oct": 0, "fine": 8.0, "wtPos": 0.62, "level": 0.78},
            {"engine": ENG["Sample"], "sample": SAMP["MedievalBells"], "oct": 0, "fine": -10.0, "level": 0.62},
            {"engine": ENG["Wavetable"], "wave": WAVE["IronCathedral"], "oct": 1, "level": 0.32}
        ],
        "filter": {"type": FLT["SVF_Dark"], "cutoff": 4300.0, "res": 0.32, "drive": 0.28, "keyTrack": 0.50},
        "ampEnv": {"a": 0.001, "d": 1.45, "s": 0.08, "r": 0.92},
        "tape": {"amount": 0.34, "model": TAPE["OldCassette"], "sat": 0.38, "wow": 0.22, "flutter": 0.26, "freqLoss": 0.16},
        "cathedral": {"amount": 0.30, "size": 0.66, "time": 0.50, "darkness": 0.58},
        "oldSchool": {
            "attackSharpness": 0.82, "upperHarmonics": 0.76, "keyboardDistortion": 0.48,
            "pitchInstability": 0.54, "analogSaturation": 0.38, "cassetteCrunch": 0.50,
            "transientEmphasis": 0.80, "monoWidth": 0.45, "tremoloDepth": 0.15, "organNasality": 0.30
        }
    }),
    ("HAUNTED REED", "Nasal aggressive reed-organ tone with rich harmonics, mild clipping & unstable primitive modulation.", {
        "synthMode": SYNTH["OldKeyboard"], "masterVolume": 0.85,
        "osc": [
            {"engine": ENG["Sample"], "sample": SAMP["Harmonium"], "oct": 0, "level": 0.78},
            {"engine": ENG["MedievalWind"], "wave": 12, "oct": 0, "fine": -7.0, "wtPos": 0.58, "level": 0.56},
            {"engine": ENG["Analog"], "wave": WAVE["Square"], "oct": 0, "fine": 6.0, "level": 0.26}
        ],
        "filter": {"type": FLT["LowPass"], "cutoff": 3100.0, "res": 0.30, "drive": 0.32, "keyTrack": 0.45},
        "ampEnv": {"a": 0.012, "d": 0.45, "s": 0.88, "r": 0.32},
        "tape": {"amount": 0.36, "model": TAPE["OldCassette"], "sat": 0.44, "wow": 0.26, "flutter": 0.20, "freqLoss": 0.20},
        "cathedral": {"amount": 0.22, "size": 0.56, "time": 0.40, "darkness": 0.58},
        "oldSchool": {
            "attackSharpness": 0.52, "upperHarmonics": 0.62, "keyboardDistortion": 0.54,
            "pitchInstability": 0.48, "analogSaturation": 0.62, "cassetteCrunch": 0.46,
            "transientEmphasis": 0.42, "monoWidth": 0.30, "tremoloDepth": 0.58, "organNasality": 0.82
        }
    }),
    ("FAERHAAVEN ATTACK", "Raw layered digital piano & primitive organ with fierce attack, detuned mids & 1995 cassette grit.", {
        "synthMode": SYNTH["OldKeyboard"], "masterVolume": 0.85,
        "osc": [
            {"engine": ENG["Sample"], "sample": SAMP["AncientPiano"], "oct": 0, "fine": 5.0, "level": 0.74},
            {"engine": ENG["Wavetable"], "wave": WAVE["MedievalOrgan"], "oct": 0, "fine": -7.0, "unison": 2, "detune": 0.16, "wtPos": 0.54, "level": 0.64},
            {"engine": ENG["Analog"], "wave": WAVE["Saw"], "oct": -1, "level": 0.30}
        ],
        "filter": {"type": FLT["LowPass"], "cutoff": 3700.0, "res": 0.26, "drive": 0.30, "envAmt": 0.28, "keyTrack": 0.50},
        "ampEnv": {"a": 0.002, "d": 0.90, "s": 0.52, "r": 0.40},
        "fltEnv": {"a": 0.002, "d": 0.48, "s": 0.28, "r": 0.36},
        "tape": {"amount": 0.42, "model": TAPE["OldCassette"], "sat": 0.48, "wow": 0.26, "flutter": 0.24, "hiss": 0.12, "freqLoss": 0.18},
        "cathedral": {"amount": 0.26, "size": 0.60, "time": 0.42, "darkness": 0.56},
        "oldSchool": {
            "attackSharpness": 0.84, "upperHarmonics": 0.74, "keyboardDistortion": 0.58,
            "pitchInstability": 0.44, "analogSaturation": 0.56, "cassetteCrunch": 0.64,
            "transientEmphasis": 0.78, "monoWidth": 0.32, "tremoloDepth": 0.22, "organNasality": 0.66
        }
    }),
]

for nm, desc, ov in old_school_bank:
    PRESETS.append(make_preset(B5, nm, desc, ov))

assert len(PRESETS) == 90, f"Expected 90 presets, got {len(PRESETS)}"

# Clean old Presets/ folders and recreate cleanly
presets_root = os.path.join(ROOT, "Presets")
if os.path.exists(presets_root):
    shutil.rmtree(presets_root)

cat_folders = {
    B1: "A_Forgotten_Darkness",
    B2: "B_Medieval_Kingdom",
    B3: "C_Ancient_Fantasy",
    B4: "D_Experimental_And_Extremes",
    B5: "E_Old_School_Aggressive",
}
for f in cat_folders.values():
    os.makedirs(os.path.join(presets_root, f), exist_ok=True)

for idx, pr in enumerate(PRESETS, 1):
    folder = cat_folders[pr["category"]]
    safe_name = "".join(c if c.isalnum() or c in " _-" else "" for c in pr["name"]).strip().replace(" ", "_")
    out_path = os.path.join(presets_root, folder, f"{idx:02d}_{safe_name}.abyssal")
    with open(out_path, "w", encoding="utf-8") as f:
        json.dump(pr, f, indent=2)

# Generate C++ header FactoryPresetData.h
lines = [
    "#pragma once",
    '#include "../DSP/AbyssalSynth.h"',
    "#include <string>",
    "#include <vector>",
    "",
    "namespace abyssal {",
    "",
    "struct PresetMetadata {",
    "    std::string name;",
    "    std::string category;",
    "    std::string author;",
    "    std::string description;",
    "    bool isFactory = true;",
    "    bool isFavorite = false;",
    "    int irIndex = 0;",
    "    AbyssalPatchState state{};",
    "};",
    "",
    "inline std::vector<PresetMetadata> createFactoryPresets() {",
    "    std::vector<PresetMetadata> list;",
    "    list.reserve(90);",
]

def cstr(s):
    return '"' + s.replace('\\', '\\\\').replace('"', '\\"') + '"'

def fval(v):
    return f"{float(v):.5f}f"

def bval(v):
    return "true" if v else "false"

for pr in PRESETS:
    lines.append("    {")
    lines.append("        PresetMetadata p;")
    lines.append(f"        p.name = {cstr(pr['name'])};")
    lines.append(f"        p.category = {cstr(pr['category'])};")
    lines.append(f"        p.author = {cstr(pr['author'])};")
    lines.append(f"        p.description = {cstr(pr['description'])};")
    lines.append("        p.isFactory = true;")
    lines.append(f"        p.irIndex = {int(pr['cathedral']['ir'])};")
    lines.append(f"        p.state.playMode = static_cast<VoicePlayMode>({int(pr['playMode'])});")
    lines.append(f"        p.state.voice.synthMode = static_cast<SynthMode>({int(pr['synthMode'])});")
    lines.append(f"        p.state.voice.glideTimeSec = {fval(pr['glideTime'])};")
    lines.append(f"        p.state.voice.velocitySens = {fval(pr['velocitySens'])};")
    lines.append(f"        p.state.fx.masterVolume = {fval(pr['masterVolume'])};")
    for oi, o in enumerate(pr["osc"]):
        lines.append(
            f"        p.state.voice.osc[{oi}] = {{{int(o['engine'])}, {int(o['wave'])}, {int(o['sample'])}, "
            f"{int(o['oct'])}, {int(o['semi'])}, {fval(o['fine'])}, {fval(o['detune'])}, "
            f"{fval(o['level'])}, {fval(o['phase'])}, {int(o['unison'])}, {fval(o['wtPos'])}, "
            f"{fval(o['sub'])}, {fval(o['noise'])}, {fval(o['pan'])}}};"
        )
    fl = pr["filter"]
    lines.append(
        f"        p.state.voice.filter = {{{int(fl['type'])}, {fval(fl['cutoff'])}, {fval(fl['res'])}, "
        f"{fval(fl['drive'])}, {fval(fl['envAmt'])}, {fval(fl['keyTrack'])}}};"
    )
    ae = pr["ampEnv"]; fe = pr["fltEnv"]; pe = pr["pitEnv"]
    lines.append(f"        p.state.voice.ampEnv = {{{fval(ae['a'])}, {fval(ae['d'])}, {fval(ae['s'])}, {fval(ae['r'])}}};")
    lines.append(f"        p.state.voice.filterEnv = {{{fval(fe['a'])}, {fval(fe['d'])}, {fval(fe['s'])}, {fval(fe['r'])}}};")
    lines.append(f"        p.state.voice.pitchEnv = {{{fval(pe['a'])}, {fval(pe['d'])}, {fval(pe['s'])}, {fval(pe['r'])}}};")
    lines.append(f"        p.state.voice.pitchEnvAmountSemi = {fval(pe['amt'])};")
    l1 = pr["lfo1"]; l2 = pr["lfo2"]
    lines.append(f"        p.state.lfo1 = {{{int(l1['shape'])}, {fval(l1['rate'])}, {fval(l1['depth'])}}};")
    lines.append(f"        p.state.lfo2 = {{{int(l2['shape'])}, {fval(l2['rate'])}, {fval(l2['depth'])}}};")
    for mi, m in enumerate(pr["mod"]):
        lines.append(f"        p.state.voice.modMatrix[{mi}] = {{{int(m[0])}, {int(m[1])}, {fval(m[2])}}};")
    mc = pr["macros"]
    lines.append(
        f"        p.state.macros = {{{fval(mc['darkness'])}, {fval(mc['decay'])}, {fval(mc['ruins'])}, "
        f"{fval(mc['frost'])}, {fval(mc['depth'])}, {fval(mc['ancient'])}, {fval(mc['drone'])}, "
        f"{fval(mc['instability'])}, {fval(mc['dust'])}, {fval(mc['void'])}, "
        f"{fval(mc['masterRuins'])}, {fval(mc['masterCathedral'])}, {fval(mc['masterTape'])}, "
        f"{fval(mc['masterFrost'])}, {fval(mc['masterForgotten'])}}};"
    )
    rn = pr["ruins"]
    lines.append(
        f"        p.state.ruins = {{{fval(rn['amount'])}, {fval(rn['mech'])}, {fval(rn['tapeWear'])}, "
        f"{fval(rn['sigDecay'])}, {fval(rn['pitchDrift'])}, {fval(rn['volInstab'])}, {fval(rn['freqLoss'])}, "
        f"{fval(rn['crackle'])}, {fval(rn['dust'])}, {fval(rn['static'])}, {fval(rn['analogDmg'])}, "
        f"{fval(rn['digital'])}, {fval(rn['bitDepth'])}, {fval(rn['srReduce'])}, {fval(rn['clockInstab'])}, "
        f"{fval(rn['tubeDrive'])}, {fval(rn['transDrive'])}, 0.0f}};"
    )
    ct = pr["cathedral"]
    lines.append(
        f"        p.state.cathedral = {{{fval(ct['amount'])}, {fval(ct['size'])}, {fval(ct['time'])}, "
        f"{fval(ct['early'])}, {fval(ct['late'])}, {fval(ct['diffusion'])}, {fval(ct['damping'])}, "
        f"{fval(ct['preDelay'])}, {fval(ct['width'])}, {fval(ct['distance'])}, {fval(ct['darkness'])}, "
        f"{fval(ct['lowRes'])}, {fval(ct['lowCut'])}, {fval(ct['highCut'])}, {bval(ct['infinite'])}, {fval(ct['convMix'])}}};"
    )
    tp = pr["tape"]
    lines.append(
        f"        p.state.tape = {{{fval(tp['amount'])}, {int(tp['model'])}, {fval(tp['sat'])}, "
        f"{fval(tp['wow'])}, {fval(tp['flutter'])}, {fval(tp['speed'])}, {fval(tp['age'])}, "
        f"{fval(tp['hiss'])}, {fval(tp['crackle'])}, {fval(tp['dropouts'])}, {fval(tp['noiseFloor'])}, "
        f"{fval(tp['freqLoss'])}, {fval(tp['headBump'])}, {fval(tp['stereoInstab'])}, {fval(tp['magDmg'])}, {bval(tp['stop'])}}};"
    )
    fr = pr["frost"]
    lines.append(
        f"        p.state.frost = {{{fval(fr['amount'])}, {fval(fr['iceRes'])}, {fval(fr['width'])}, "
        f"{fval(fr['coldFlt'])}, {fval(fr['mod'])}, {fval(fr['air'])}, {fval(fr['delay'])}, "
        f"{fval(fr['crystal'])}, {fval(fr['temp'])}, {fval(fr['wind'])}}};"
    )
    fx = pr["fx"]
    lines.append(
        f"        p.state.fx = {{{fval(fx['dist'])}, {fval(fx['sat'])}, {fval(fx['chorusMix'])}, "
        f"{fval(fx['chorusRate'])}, {fval(fx['chorusDepth'])}, {fval(fx['flangerMix'])}, "
        f"{fval(fx['flangerRate'])}, {fval(fx['flangerFb'])}, {fval(fx['phaserMix'])}, "
        f"{fval(fx['phaserRate'])}, {fval(fx['phaserFb'])}, {fval(fx['shiftMix'])}, {fval(fx['shiftHz'])}, "
        f"{fval(fx['delayMix'])}, {fval(fx['delayTime'])}, {fval(fx['delayFb'])}, {bval(fx['tapeEcho'])}, "
        f"{fval(fx['hallMix'])}, {fval(fx['hallSize'])}, {fval(fx['hallDecay'])}, "
        f"{fval(fx['noiseGen'])}, {fval(fx['stereoWidth'])}, {fval(fx['darkness'])}, {fval(pr['masterVolume'])}}};"
    )
    os_cfg = pr["oldSchool"]
    lines.append(
        f"        p.state.oldSchool = {{{fval(os_cfg['attackSharpness'])}, {fval(os_cfg['upperHarmonics'])}, "
        f"{fval(os_cfg['keyboardDistortion'])}, {fval(os_cfg['pitchInstability'])}, {fval(os_cfg['analogSaturation'])}, "
        f"{fval(os_cfg['cassetteCrunch'])}, {fval(os_cfg['transientEmphasis'])}, {fval(os_cfg['monoWidth'])}, "
        f"{fval(os_cfg['tremoloDepth'])}, {fval(os_cfg['organNasality'])}}};"
    )
    lines.append("        list.push_back(std::move(p));")
    lines.append("    }")

lines.append("    return list;")
lines.append("}")
lines.append("} // namespace abyssal")

header_path = os.path.join(ROOT, "Source", "Presets", "FactoryPresetData.h")
with open(header_path, "w", encoding="utf-8") as f:
    f.write("\n".join(lines) + "\n")

print(f"Generated {len(PRESETS)} authentic presets across 5 banks!")
