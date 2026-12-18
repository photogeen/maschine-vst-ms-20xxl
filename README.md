# MS-20XXL for Maschine+

A CreativeCave port of **[L’Cronx / sunskiefer’s MS20XXL for MPC](https://github.com/sunskiefer/MS20XXL)**, adapted for the two displays, eight touch-sensitive encoders and screen buttons on standalone Maschine+. Sweep the two resonant filters together or route a modulation source to a new destination. Includes both filter revisions and an SQ-10-style sequencer.

[Install with Chrome](https://photogeen.github.io/creativecave-plugins/installer/?instrument=MS-20XXL) · [Download the SD ZIP](https://github.com/photogeen/maschine-vst-ms-20xxl/releases/download/v0.1.0/MS-20XXL-0.1.0-MaschinePlus.zip) · [CreativeCave gallery](https://photogeen.github.io/creativecave-plugins/)

![MS-20XXL on the Maschine+ displays](screens/preview-1.png)

**63 patches · 13 pages · 28 patch outputs** · No ROM required to start.

## First sounds

Touch encoder **1** to open the program list. Turn to scroll. Hold SHIFT for finer control and release to close the overlay. Use the screen buttons for sections. Press a section again to cycle through its pages.

Start with **Init (normalled)**. The left pair of filter controls removes low frequencies and the right pair removes highs. Raise the peaks and sweep both cutoffs. On the four PATCH pages each encoder selects a destination for one output. Select the dash to disconnect it. The first 17 settings after Init follow the original MS-20 Settings Examples. The sequencer recalls the patch pattern and exposes transport, timing and routing. External audio input is unavailable in this instrument build.

![MS-20XXL second panel page](screens/preview-2.png)
![MS-20XXL fourth panel page](screens/preview-4.png)

## Installation

**Maschine+ standalone · NativeOS 2.4 · Maschine 3.7.3 · Linux x86-64 VST3**

1. Save your project and back up your card. Enable **Custom VSTs** and **Custom Resources** under **Settings → System → Advanced** and export the built-in resources.
2. Connect the SD card to your computer. In desktop Chrome use the installer above, choose **Native Instruments**, select **MS-20XXL** and include **PANEL**. All private sound files stay on your computer or SD card.
3. Safely eject the card and put it back in Maschine+. Rescan Custom VSTs and reload Custom Resources. Select **Instrument → VST3 → CreativeCave → MS-20XXL** on the first Sound slot. Press button 4 to open PANEL.

For manual setup, extract the release ZIP, merge **Native Instruments** into the SD root and run **Setup.html** with your exported **Built-in/3.7.3**. Keep existing folders. Update shared PANEL to 1.0.3 or later for these controls. [Installation and backup guide](https://github.com/photogeen/creativecave-plugins/blob/main/INSTALL.md)



## PANEL reference

1. PLAY — PRESET, VOLUME, FILTER, FILTER DRIVE, HPF CUTOFF FREQUENCY, HPF PEAK, LPF CUTOFF FREQUENCY, LPF PEAK
2. OSCILLATORS — VCO 1 WAVE FORM, VCO 1 PW, VCO 1 SCALE, VCO 1 LEVEL, VCO 2 WAVE FORM, VCO 2 PITCH, VCO 2 SCALE, VCO 2 LEVEL
3. MODULATION — HPF MG/T.EXT, HPF EG2/EXT, LPF MG/T.EXT, LPF EG2/EXT, FREQ MOD MG/T.EXT, FREQ MOD EG1/EXT, PW MOD MG/EXT, PW MOD TO
4. MG / EG 1 — MG WAVE FORM, MG FREQUENCY, MG, MG SYNC, EG1 DELAY TIME, EG1 ATTACK TIME, EG1 RELEASE TIME, EG1 MODE
5. EG 2 — EG2 HOLD TIME, EG2 ATTACK TIME, EG2 DECAY TIME, EG2 SUSTAIN LEVEL, EG2 RELEASE TIME, KEY TRIGGER, VCA VELOCITY, LPF VELOCITY
6. PERFORM — MASTER TUNE, PORTAMENTO TIME, UNISON, UNISON DETUNE, VCO DRIFT, MOD WHEEL, PITCH, PEDAL
7. SEQUENCER — RUN, WITH TRANSPORT, SEQUENCE MODE, CLOCK SPEED, CLOCK SYNC, SWING, GATE, SEQUENCE LENGTH
8. ROUTING — CHANNEL A, CHANNEL B, CHANNEL C, PORTAMENTO A/B, PORTAMENTO C, S&H CLOCK (UNPATCHED), S&H INPUT (UNPATCHED), VCA MOD MG/EXT
9. PATCH 1 — MG TRI, MG RECT, EG1 OUT, EG1 REV, EG2 REV, EG2 OUT, KBD CV, TRIG OUT
10. PATCH 2 — S&H OUT, VCA OUT, PINK, WHITE, WHEEL, SWITCH, SIGNAL OUT, AMP OUT
11. PATCH 3 — BPF OUT, F-V CV OUT, ENV OUT, ESP TRIG, SEQ A, SEQ B, SEQ C, SEQ TRIG
12. PATCH 4 — VCO 1 OUT, VCO 2 OUT, VEL CV, AFTER CV, MOD WHEEL, PITCH BEND RANGE, KEY PRIORITY, PANIC
13. EXTERNAL — SIGNAL LEVEL, LOW CUT FREQ, HIGH CUT FREQ, CV ADJUST, THRESHOLD LEVEL, ANALOG NOISE, MANUAL CONTROL SWITCH, PAN

[All panel screenshots](screens) · [Browser artwork](screens/overview.png)

## Build and credits

Use Rust with the `x86_64-unknown-linux-gnu` target and Zig 0.14.1 on PATH. Run `sh build.sh` from the repository root. The resulting bundle is under `SD/Native Instruments/VST/`. The Rust dependencies are vendored. The included offline VST3 test host takes the path to the shared object and an optional `--all` flag. The [shared PANEL scripts](https://github.com/photogeen/creativecave-plugins/tree/main/panel) are maintained in the collection repository.

Thanks to **[L’Cronx / sunskiefer](https://github.com/sunskiefer/MS20XXL)** for the original instrument and to the Open MPC community. CreativeCave adapted the engine to VST3, mapped the controls and designed the Maschine+ panel and browser images. The [upstream revision](upstream/REVISION) identifies the original source. See [LICENSE](LICENSE) (GPL-3.0-or-later), [VST3 Rust binding notice](VST3-RS-LICENSE) and [font licence](artwork/OFL.txt). This independent project is unaffiliated with Native Instruments, Akai and the original hardware manufacturers.
