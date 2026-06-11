# Simul-Effect 500 Research Notes

This project is an independent recreation target. It uses public parameter descriptions, period reviews, and listening notes as design input, not copied ROM data, scanned artwork, logos, or Yamaha trade dress.

## Sources Consulted

- Yamaha FX500 official owner manual PDF: https://data.yamaha.com/files/download/other_assets/4/320544/FX500E.pdf
- Sound On Sound review archived by mu:zines: https://www.muzines.co.uk/articles/yamaha-fx500/5776?theme=1
- TalkBass FX500 user thread: https://www.talkbass.com/threads/yamaha-fx500.292670/
- Reddit shoegaze/guitarpedals Soft Focus discussions, including reports that modern pedals often miss the FX500 delay/modulation complexity.
- KVR Soft Focus recreation discussion, including the crossfeed/crisscross delay interpretation.
- Fractal Audio Soft Focus recreation discussion.
- Catalinbread FX500 and Soft Focus background pages.
- JUCE CMake API documentation: https://github.com/juce-framework/JUCE/blob/master/docs/CMake%20API.md

## Architecture

The target architecture is a fixed simul-effect chain:

`Compressor -> Distortion -> Equalizer -> Modulation -> Reverb/Delay`

The MOD and REV stages can be swapped, and each stage can be bypassed independently. The first three stages are treated as a mono front end in authentic mode, with stereo width generated primarily by modulation and reverb/delay. A stereo-safe mode keeps left/right channels separate for modern workflows.

Memory is modeled as:

- Program 0: neutral initial data.
- Programs 1-60: ROM factory programs.
- Programs 61-90: user RAM slots.

The hardware reference is a 16-bit linear, 44.1 kHz digital processor with a stated 20 Hz-20 kHz response. This plugin exposes optional 16-bit quantization, low-level hiss, converter-style filtering, and bypass coloration as switchable behaviors.

## Parameter Ranges

Compressor:

- THR: -60 to 0 dB.
- RAT: 1/2, 1/4, 1/8, 1/infinity-style choices.
- ATK: 1.0 to 20 ms.
- LVL: -41 to +24 dB.

Distortion:

- DST: 0 to 100.
- TRG: -80 to -30 dB.
- LPF: 400 Hz to 16 kHz, plus THRU behavior.
- LVL: -41 to +6 dB.

Equalizer:

- LoG: -15 to +15 dB, low shelf near 280 Hz.
- MiG: -15 to +15 dB.
- MiF: 400 Hz to 6.3 kHz.
- HiG: -15 to +15 dB.
- LVL: -41 to +6 dB.

Modulation:

- Chorus, Flanger, Symphonic, Tremolo.
- Speed: 0.1 to 20 Hz.
- Depth/mix-style controls: 0 to 100%.
- Flanger delay: 0.2 to 15 ms.
- Tremolo phase parameter: -8 to +8.
- LVL: -41 to +6 dB.

Reverb/Delay:

- Four reverb algorithms, four early-reflection algorithms, delay, echo, and three delay/reverb combinations.
- Dedicated delay max: 740 ms per side.
- Echo max: 370 ms per side.
- Combination delay max: 380 ms per side.
- Reverb time: 0.3 to 40 s.

## Program 40 Soft Focus

Program 40 is implemented from the supplied manual appendix values:

- Distortion off.
- Stage order: Compressor -> EQ -> Delay-to-Reverb -> Symphonic.
- Compressor: THR -40 dB, RAT 1/2, ATK 1.1 ms, LVL +15 dB.
- EQ: LoG +1 dB, MiG -5 dB, MiF 1.0 kHz, HiG 0 dB, LVL 0 dB.
- Reverb/Delay: D->R, L-DLY 250 ms, R-DLY 380 ms, FB 72%, L/R centered, DMX 70%, RVT 3.4 s, RMX 100%, LVL 0 dB.
- Modulation: Symphonic, SPEED 1.6 Hz, DEP 75%, MIX 55%, LVL +5 dB.
- CTRL1 Volume, CTRL2 Sym:MIX.

The implementation treats the 250/380 ms pair as a crossfed stereo delay before reverb, then applies the Symphonic stereo widener.

## Factory Preset Transcription Status

All 60 factory program slots are now implemented as structured source data. The scanned manual appendix spans PDF pages 84-95 in this environment and was transcribed with OCR-assisted visual cleanup. Program 40 has the strongest verification status because its values were supplied separately and visually checked against the appendix image. The remaining programs are best-effort manual/OCR transcriptions with range validation in tests.

## User Experience Findings

Common source themes:

- The clean, modulation, reverb, and delay sections are the strongest parts of the unit.
- Symphonic is central to the deep stereo signature and should not be a generic chorus.
- The distortion is useful as a period-correct digital color, but reviews and users often describe it as harsh compared with dedicated analog drives.
- Users associate extreme settings with hiss, dated conversion, and a non-transparent front end.
- Original hardware bypass/preamp coloration is part of the experience but should be optional in a plugin.
- The original editing workflow is compact and authentic but awkward; this plugin therefore has a front-panel view plus a modern tabbed editor.

## Design Decisions And Approximations

- Product name and UI are neutral and original.
- DSP is implemented independently with custom stage classes and JUCE primitives.
- Program 40 remains the exact reference patch; the other factory patches are implemented from OCR-assisted manual appendix transcription.
- Authentic 44.1 kHz mode is currently modeled as converter/filter coloration. Full internal fixed-rate resampling is still a future quality pass.
- Reverbs use compact algorithmic structures with metallic/bright tuning rather than sampled or copied responses.
- User bank JSON import/export exists in the preset manager, but a full file-browser workflow is deferred.
