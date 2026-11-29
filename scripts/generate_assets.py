import glob
import os
import shutil
import numpy as np
from scipy.io import wavfile
from scipy.signal import butter, lfilter, sosfilt, iirpeak

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
SR = 44100
rng = np.random.default_rng(1995)  # Lamentation / Dungeon Synth golden era

def save_wav(path, stereo_float):
    peak = np.max(np.abs(stereo_float))
    if peak > 1e-6:
        stereo_float = stereo_float / peak * 0.88
    pcm = np.clip(stereo_float * 32767.0, -32768, 32767).astype(np.int16)
    wavfile.write(path, SR, pcm)

def lowpass(x, cutoff, order=3):
    sos = butter(order, min(cutoff / (SR * 0.5), 0.95), btype='low', output='sos')
    return sosfilt(sos, x)

def bandpass(x, lo, hi, order=2):
    sos = butter(order, [max(lo / (SR * 0.5), 0.001), min(hi / (SR * 0.5), 0.95)], btype='band', output='sos')
    return sosfilt(sos, x)

def pink_noise(n):
    white = rng.standard_normal(n)
    X = np.fft.rfft(white)
    freqs = np.fft.rfftfreq(n, 1.0 / SR)
    freqs[0] = 1.0
    X /= np.sqrt(freqs)
    y = np.fft.irfft(X, n=n)
    return y / (np.std(y) + 1e-9)

def karplus_strong(freq_hz, dur_s, damping=0.996, brightness_hz=3200.0, pluck_pos=0.25, body_modes=None):
    n = int(SR * dur_s)
    delay = max(2, int(round(SR / freq_hz)))
    # Plucked noise burst with comb-filtered pluck position
    exc = lowpass(rng.standard_normal(delay), brightness_hz, order=2)
    shift = max(1, int(delay * pluck_pos))
    exc = exc - 0.85 * np.roll(exc, shift)
    buf = np.zeros(n)
    buf[:delay] = exc
    prev = 0.0
    for i in range(delay, n):
        s = 0.5 * (buf[i - delay] + prev) * damping
        prev = buf[i - delay]
        buf[i] = s
    if body_modes:
        body = np.zeros_like(buf)
        for fc, q, g in body_modes:
            b, a = iirpeak(min(fc / (SR * 0.5), 0.92), q)
            body += g * lfilter(b, a, buf)
        buf = buf * 0.72 + body * 0.45
    return buf

def make_stereo(mono, spread_ms=9.0):
    d = int(SR * spread_ms / 1000.0)
    r = np.roll(mono, d)
    r[:d] *= 0.2
    return np.stack([mono, r], axis=1)

# 01. Medieval Bells (dark bronze toll)
dur = 4.5
t = np.linspace(0, dur, int(SR * dur), endpoint=False)
f0 = 130.81
bell_l = np.zeros_like(t)
bell_r = np.zeros_like(t)
for ratio, amp, dec in [(0.5, 0.50, 0.65), (1.0, 1.0, 0.85), (1.189, 0.82, 1.05),
                        (1.504, 0.55, 1.4), (2.0, 0.62, 1.8), (2.51, 0.35, 2.4), (3.01, 0.28, 3.0)]:
    env = np.exp(-t * dec) * (1.0 - np.exp(-t * 280.0))
    bell_l += amp * env * np.sin(2 * np.pi * f0 * ratio * t)
    bell_r += amp * env * np.sin(2 * np.pi * f0 * ratio * 1.0022 * t + 0.35)
strike = bandpass(rng.standard_normal(len(t)), 500, 2400) * np.exp(-t * 50.0) * 0.42
save_wav(os.path.join(ROOT, "Assets/Samples/01_medieval_bells.wav"), np.stack([bell_l + strike, bell_r + strike * 0.9], axis=1))

# 02. Church Organ (16'+8'+4'+2 2/3' rich gothic pipe rank)
dur = 4.0
t = np.linspace(0, dur, int(SR * dur), endpoint=False)
env = np.minimum(t / 0.12, 1.0) * np.minimum((dur - t) / 0.25, 1.0)
org_l = np.zeros_like(t)
org_r = np.zeros_like(t)
f0 = 130.81
for h, amp in [(0.5, 0.85), (1.0, 1.0), (1.5, 0.42), (2.0, 0.65), (3.0, 0.36), (4.0, 0.25), (6.0, 0.14), (8.0, 0.08)]:
    drift = 0.0018 * np.sin(2 * np.pi * (0.19 * h + 0.1) * t)
    org_l += amp * np.sin(2 * np.pi * f0 * h * (t + drift))
    org_r += amp * np.sin(2 * np.pi * f0 * h * 1.0015 * (t - drift) + 0.5)
blower = bandpass(pink_noise(len(t)), 160, 1500) * 0.09
save_wav(os.path.join(ROOT, "Assets/Samples/02_church_organ.wav"),
         np.stack([lowpass(org_l, 2600) * env + blower * env, lowpass(org_r, 2500) * env + blower * env], axis=1))

# 03. Harpsichord (plucked brass/quill string on C3)
h_l = karplus_strong(130.81, 3.0, damping=0.9965, brightness_hz=5400.0, pluck_pos=0.14,
                     body_modes=[(195.0, 6.0, 0.45), (410.0, 7.0, 0.55), (890.0, 8.0, 0.35)])
h_r = karplus_strong(130.81 * 1.0012, 3.0, damping=0.9963, brightness_hz=5200.0, pluck_pos=0.15,
                     body_modes=[(195.0, 6.0, 0.45), (410.0, 7.0, 0.55), (890.0, 8.0, 0.35)])
save_wav(os.path.join(ROOT, "Assets/Samples/03_harpsichord.wav"), np.stack([h_l, h_r], axis=1))

# 04. Ancient Piano (warm dull antique felt upright piano C3 - Lamentation style)
dur = 4.0
t = np.linspace(0, dur, int(SR * dur), endpoint=False)
f0 = 130.81
p_l = np.zeros_like(t)
p_r = np.zeros_like(t)
B = 0.00048
for h in range(1, 10):
    fh = f0 * h * np.sqrt(1.0 + B * h * h)
    amp = 1.0 / (h ** 1.45)
    dec = 0.60 + 0.32 * h
    e = np.exp(-t * dec) * (1.0 - np.exp(-t * 160.0))
    p_l += amp * e * (np.sin(2 * np.pi * fh * t) + 0.65 * np.sin(2 * np.pi * fh * 1.0034 * t))
    p_r += amp * e * (np.sin(2 * np.pi * fh * 0.9974 * t + 0.2) + 0.65 * np.sin(2 * np.pi * fh * t))
hammer = lowpass(rng.standard_normal(len(t)), 480) * np.exp(-t * 55.0) * 0.55
save_wav(os.path.join(ROOT, "Assets/Samples/04_ancient_piano.wav"),
         np.stack([lowpass(p_l + hammer, 1550), lowpass(p_r + hammer, 1500)], axis=1))

# 05. Choir Textures (distant church singing C3)
dur = 4.5
t = np.linspace(0, dur, int(SR * dur), endpoint=False)
env = np.minimum(t / 0.65, 1.0) * np.minimum((dur - t) / 0.65, 1.0)
src_l = np.zeros_like(t)
src_r = np.zeros_like(t)
for nf, wt in [(130.81, 1.0), (130.81 * 0.996, 0.7), (130.81 * 1.004, 0.7)]:
    vib = 0.0038 * np.sin(2 * np.pi * (4.4 + nf * 0.002) * t)
    for h in range(1, 16):
        src_l += wt * (1.0 / h) * np.sin(2 * np.pi * nf * h * (t + vib))
        src_r += wt * (1.0 / h) * np.sin(2 * np.pi * nf * 1.003 * h * (t - vib) + h * 0.4)
def apply_formants(sig):
    out = np.zeros_like(sig)
    for fc, Q, g in [(340.0, 5.5, 1.0), (760.0, 6.5, 0.72), (2200.0, 8.0, 0.20)]:
        b, a = iirpeak(fc / (SR * 0.5), Q)
        out += g * lfilter(b, a, sig)
    return out
save_wav(os.path.join(ROOT, "Assets/Samples/05_choir_textures.wav"),
         np.stack([apply_formants(src_l) * env, apply_formants(src_r) * env], axis=1))

# 06..14 Atmospheric & Foley Samples
dur = 5.0
t = np.linspace(0, dur, int(SR * dur), endpoint=False)
n1, n2 = pink_noise(len(t)), pink_noise(len(t))
gust1 = 0.5 + 0.5 * np.sin(2 * np.pi * 0.22 * t)
gust2 = 0.5 + 0.5 * np.sin(2 * np.pi * 0.17 * t + 1.4)
save_wav(os.path.join(ROOT, "Assets/Samples/06_wind.wav"),
         np.stack([bandpass(n1, 140, 750) * gust1, bandpass(n2, 160, 820) * gust2], axis=1))

th_env = np.exp(-np.maximum(t - 0.15, 0) * 0.85) * (1.0 - np.exp(-t * 15.0))
save_wav(os.path.join(ROOT, "Assets/Samples/07_thunder.wav"),
         np.stack([lowpass(pink_noise(len(t)), 190) * th_env, lowpass(pink_noise(len(t)), 175) * th_env], axis=1))

dur_r = 4.0
r_l = bandpass(rng.standard_normal(int(SR * dur_r)), 900, 6800) * 0.5 + lowpass(pink_noise(int(SR * dur_r)), 500) * 0.25
r_r = bandpass(rng.standard_normal(int(SR * dur_r)), 950, 6600) * 0.5 + lowpass(pink_noise(int(SR * dur_r)), 480) * 0.25
save_wav(os.path.join(ROOT, "Assets/Samples/08_rain.wav"), np.stack([r_l, r_r], axis=1))

f_l = lowpass(pink_noise(int(SR * dur_r)), 240)
f_r = lowpass(pink_noise(int(SR * dur_r)), 230)
for _ in range(240):
    pos = rng.integers(0, int(SR * dur_r) - 120)
    cr = bandpass(rng.standard_normal(120) * np.exp(-np.arange(120) / 14.0), 1800, 7500)
    f_l[pos:pos+120] += cr * 0.6
    f_r[pos:pos+120] += cr * 0.5
save_wav(os.path.join(ROOT, "Assets/Samples/09_fire.wav"), np.stack([f_l, f_r], axis=1))

st_l, st_r = lowpass(pink_noise(len(t)), 420), lowpass(pink_noise(len(t)), 400)
for fc, Q in [(58.0, 12.0), (112.0, 14.0), (235.0, 10.0)]:
    b, a = iirpeak(fc / (SR * 0.5), Q)
    st_l += 0.35 * lfilter(b, a, st_l)
    st_r += 0.35 * lfilter(b, a, st_r)
save_wav(os.path.join(ROOT, "Assets/Samples/10_stone_ambience.wav"), np.stack([st_l, st_r], axis=1))

dur_m = 3.5
tm = np.linspace(0, dur_m, int(SR * dur_m), endpoint=False)
m_l, m_r = np.zeros_like(tm), np.zeros_like(tm)
for i, mf in enumerate([82, 143, 219, 367, 512, 781, 1140, 1690]):
    m_l += (1.0 / (1 + i * 0.35)) * np.exp(-tm * (0.8 + i * 0.45)) * np.sin(2 * np.pi * mf * tm)
    m_r += (1.0 / (1 + i * 0.35)) * np.exp(-tm * (0.8 + i * 0.45)) * np.sin(2 * np.pi * mf * 1.006 * tm + i)
save_wav(os.path.join(ROOT, "Assets/Samples/11_metallic_impacts.wav"), np.stack([m_l, m_r], axis=1))

env = np.minimum(t / 0.9, 1.0) * np.minimum((dur - t) / 0.9, 1.0)
dr_l = sum(np.tanh(1.6 * np.sin(2 * np.pi * nf * t)) for nf in [65.41, 98.0, 130.81])
dr_r = sum(np.tanh(1.6 * np.sin(2 * np.pi * nf * 1.003 * t + 0.5)) for nf in [65.41, 98.0, 130.81])
save_wav(os.path.join(ROOT, "Assets/Samples/12_distant_drones.wav"), np.stack([lowpass(dr_l, 900) * env, lowpass(dr_r, 860) * env], axis=1))

dur_c = 3.0
tc = np.linspace(0, dur_c, int(SR * dur_c), endpoint=False)
phase = np.cumsum(2 * np.pi * (28.0 + 35.0 * np.sin(np.pi * tc / dur_c)) / SR)
creak_src = (np.maximum(0.0, np.sin(phase)) ** 18) * np.sin(np.pi * tc / dur_c)
cr_l = np.zeros_like(tc)
for fc, Q, g in [(240.0, 14.0, 1.0), (510.0, 16.0, 0.85), (890.0, 18.0, 0.65)]:
    b, a = iirpeak(fc / (SR * 0.5), Q)
    cr_l += g * lfilter(b, a, creak_src)
save_wav(os.path.join(ROOT, "Assets/Samples/13_creaking_doors.wav"), make_stereo(cr_l, 11.0))

at_l = lowpass(pink_noise(len(t)), 1400) * 0.4 + 0.4 * np.sin(2 * np.pi * 130.81 * t)
at_r = lowpass(pink_noise(len(t)), 1350) * 0.4 + 0.4 * np.sin(2 * np.pi * 131.1 * t + 0.7)
save_wav(os.path.join(ROOT, "Assets/Samples/14_dark_atmospheric_textures.wav"), np.stack([at_l * env, at_r * env], axis=1))

# NEW MEDIEVAL INSTRUMENT SAMPLES (15..20)
# 15. Medieval Lute (warm wooden gut-string pluck, short natural decay, pear body resonance)
lute_l = karplus_strong(130.81, 2.8, damping=0.9925, brightness_hz=2300.0, pluck_pos=0.33,
                        body_modes=[(122.0, 5.5, 0.85), (265.0, 6.0, 0.65), (540.0, 7.0, 0.25)])
lute_r = karplus_strong(130.81 * 1.0008, 2.8, damping=0.9922, brightness_hz=2200.0, pluck_pos=0.34,
                        body_modes=[(124.0, 5.5, 0.85), (260.0, 6.0, 0.65), (545.0, 7.0, 0.25)])
save_wav(os.path.join(ROOT, "Assets/Samples/15_medieval_lute.wav"), np.stack([lute_l, lute_r], axis=1))

# 16. Ancient Harp (soft open finger-plucked string, sweet warm sustain)
harp_l = karplus_strong(130.81, 3.8, damping=0.9968, brightness_hz=2600.0, pluck_pos=0.42,
                        body_modes=[(140.0, 4.5, 0.65), (320.0, 5.5, 0.45)])
harp_r = karplus_strong(130.81 * 1.0005, 3.8, damping=0.9966, brightness_hz=2500.0, pluck_pos=0.44,
                        body_modes=[(142.0, 4.5, 0.65), (315.0, 5.5, 0.45)])
save_wav(os.path.join(ROOT, "Assets/Samples/16_ancient_harp.wav"), np.stack([harp_l, harp_r], axis=1))

# 17. Wooden Recorder (gentle breath chiff + hollow woodwind odd harmonics + subtle vibrato)
dur_w = 3.5
tw = np.linspace(0, dur_w, int(SR * dur_w), endpoint=False)
w_env = np.minimum(tw / 0.08, 1.0) * np.minimum((dur_w - tw) / 0.15, 1.0)
f0_rec = 261.63  # C4 (note: rootMidiNote = 60 for recorder, or 130.81 for C3)
f0_rec = 130.81
vib = 0.0045 * np.sin(2 * np.pi * 4.8 * tw) * np.minimum(tw / 0.45, 1.0)
rec_tone = (1.0 * np.sin(2 * np.pi * f0_rec * (tw + vib))
            + 0.22 * np.sin(2 * np.pi * f0_rec * 2.0 * (tw + vib))
            + 0.34 * np.sin(2 * np.pi * f0_rec * 3.0 * (tw + vib))
            + 0.08 * np.sin(2 * np.pi * f0_rec * 5.0 * (tw + vib)))
chiff = bandpass(pink_noise(len(tw)), 650, 2600) * (0.14 + 0.42 * np.exp(-tw * 18.0))
rec_mono = lowpass((rec_tone + chiff) * w_env, 3200)
save_wav(os.path.join(ROOT, "Assets/Samples/17_wooden_recorder.wav"), make_stereo(rec_mono, 6.0))

# 18. Harmonium (warm trembling bellows free-reed organ with rich mid harmonics)
dur_h = 4.0
th = np.linspace(0, dur_h, int(SR * dur_h), endpoint=False)
h_env = np.minimum(th / 0.14, 1.0) * np.minimum((dur_h - th) / 0.22, 1.0)
trem = 1.0 + 0.08 * np.sin(2 * np.pi * 3.8 * th)
harm_l = np.zeros_like(th)
harm_r = np.zeros_like(th)
for h in range(1, 14):
    amp = (1.0 / (h ** 0.9)) * (0.85 if h % 2 == 1 else 0.65)
    harm_l += amp * np.sin(2 * np.pi * 130.81 * h * th)
    harm_r += amp * np.sin(2 * np.pi * 130.81 * 1.0018 * h * th + 0.3)
b1, a1 = iirpeak(420.0 / (SR * 0.5), 2.5)
b2, a2 = iirpeak(980.0 / (SR * 0.5), 3.0)
harm_l = lowpass(lfilter(b1, a1, harm_l) * 0.6 + lfilter(b2, a2, harm_l) * 0.4 + harm_l * 0.4, 2400) * h_env * trem
harm_r = lowpass(lfilter(b1, a1, harm_r) * 0.6 + lfilter(b2, a2, harm_r) * 0.4 + harm_r * 0.4, 2350) * h_env * trem
save_wav(os.path.join(ROOT, "Assets/Samples/18_harmonium.wav"), np.stack([harm_l, harm_r], axis=1))

# 19. Dulcimer / Psaltery (bright double-course hammered metallic-wood pluck)
dulc_l = karplus_strong(130.81, 3.2, damping=0.9960, brightness_hz=4800.0, pluck_pos=0.22,
                        body_modes=[(240.0, 5.0, 0.55), (620.0, 7.0, 0.45)])
dulc_r = karplus_strong(130.81 * 1.0020, 3.2, damping=0.9958, brightness_hz=4600.0, pluck_pos=0.23,
                        body_modes=[(242.0, 5.0, 0.55), (615.0, 7.0, 0.45)])
save_wav(os.path.join(ROOT, "Assets/Samples/19_dulcimer_psaltery.wav"), np.stack([dulc_l, dulc_r], axis=1))

# 20. Hurdy-Gurdy (continuous bowed wheel string + buzzing wooden bridge + drone fifth)
dur_g = 4.0
tg = np.linspace(0, dur_g, int(SR * dur_g), endpoint=False)
g_env = np.minimum(tg / 0.12, 1.0) * np.minimum((dur_g - tg) / 0.25, 1.0)
rosin = 1.0 + 0.05 * pink_noise(len(tg))
mel_bow = np.zeros_like(tg)
dr_bow = np.zeros_like(tg)
for h in range(1, 16):
    mel_bow += (1.0 / (h ** 0.85)) * np.sin(2 * np.pi * 130.81 * h * tg + 0.2 * h)
    dr_bow += (1.0 / (h ** 1.0)) * np.sin(2 * np.pi * (65.41 * 1.498) * h * tg)
buzz = 0.15 * np.maximum(0.0, np.sin(2 * np.pi * 65.41 * tg)) ** 6
hg = lowpass((mel_bow * 0.72 + dr_bow * 0.35 + buzz) * rosin * g_env, 2900)
b_hg, a_hg = iirpeak(520.0 / (SR * 0.5), 3.0)
hg = hg * 0.7 + lfilter(b_hg, a_hg, hg) * 0.45
save_wav(os.path.join(ROOT, "Assets/Samples/20_hurdy_gurdy.wav"), make_stereo(hg, 8.0))

print("Total samples generated:", len(os.listdir(os.path.join(ROOT, "Assets/Samples"))))
