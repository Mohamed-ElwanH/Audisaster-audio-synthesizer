# Audisaster

A cross-platform desktop audio player and playlist manager built with C++ and the [JUCE](https://juce.com/) framework. The application features a dual-deck layout, a built-in mixer, waveform visualization, session persistence, and audio metadata reading via TagLib.

<img width="1590" height="912" alt="image" src="https://github.com/user-attachments/assets/5235430a-3a29-4d7a-888a-ee67642737a9" />


---

## Features

- **Dual Deck System** — Run two independent audio players (Track A / Track B) side by side, each with its own playlist and controls
- **Built-in Mixer** — Individual volume sliders per deck and a master volume control for real-time mixing
- **Waveform Visualization** — Visual display of the loaded audio file's waveform with a draggable playback position
- **Playback Controls** — Play, pause, stop, rewind, fast-forward, skip to start, skip to end
- **Loop Controls** — Full-track loop and A-B segment loop with draggable loop points on the waveform
- **Playlist Management** — Load multiple files into a playlist, reorder, remove tracks, and navigate with next/previous buttons
- **Markers** — Add named markers at any point in a track and jump to them instantly via a dropdown
- **Playback Speed Control** — Adjust playback speed with a dedicated slider (via JUCE's `ResamplingAudioSource`)
- **Mute** — Per-deck mute with volume memory
- **Audio Metadata** — Displays song title, artist, format, bitrate, sample rate, and channel info (powered by TagLib)
- **Session Persistence** — Automatically saves and restores the last loaded file, position, and playlist state per deck (`Player1_Session.json` / `Player2_Session.json`)
- **Single/Dual View Toggle** — Switch between seeing both decks or focusing on one deck in fullscreen mode

---

## Tech Stack

| Component | Technology |
|---|---|
| Language | C++ (C++17) |
| Audio Framework | JUCE 7 |
| Metadata | TagLib |
| Build System | Projucer / Visual Studio 2022 |
| Target Platform | Windows (x64) |

---

## Project Structure

```
NewProject/
├── Source/
│   ├── Main.cpp              # App entry point
│   ├── MainComponent.h/.cpp  # Root component: dual-deck layout + mixer
│   ├── PlayerGUI.h/.cpp      # Per-deck UI: controls, waveform, playlist
│   └── PlayerAudio.h/.cpp    # Per-deck audio engine: playback, markers, session
├── Icons/                    # PNG icons for all buttons
├── JuceLibraryCode/          # Auto-generated JUCE module includes
├── taglib/headers/           # TagLib source headers
└── NewProject.jucer          # Projucer project file
```

---

## Getting Started

### Prerequisites

- [Visual Studio 2022](https://visualstudio.microsoft.com/) with C++ Desktop Development workload
- [JUCE 7](https://juce.com/get-juce/) installed and added to your Projucer paths
- [TagLib](https://taglib.org/) built and linked (see setup below)

### Setup

1. **Clone the repository**
   ```bash
   git clone https://github.com/your-username/audio-synthesizer.git
   cd audio-synthesizer
   ```

2. **Place the Icons folder**

   Copy the `Icons/` folder to your C drive root:
   ```
   C:\Icons\
   ```
   The app loads icons from this path at runtime.

3. **Set up TagLib**

   Build TagLib from source or install a pre-built version, then link it in the Visual Studio project properties:
   - Add the TagLib include path to **C/C++ → Additional Include Directories**
   - Add the `.lib` file to **Linker → Additional Dependencies**

4. **Open the solution**

   Open `NewProject/Builds/VisualStudio2022/NewProject.sln` in Visual Studio 2022.

5. **Build and run**

   Select the `x64 | Debug` or `x64 | Release` configuration and press **F5**.

---

## Usage

- Click the **load icon** to open a file picker and add audio files to the playlist
- Double-click a track in the playlist to load and play it
- Use the transport buttons to control playback
- Drag the **position slider** on the waveform to seek
- Drag the **loop handles** on the waveform to define an A-B loop segment, then enable segment loop
- Add a **marker** at the current position and use the dropdown to jump back to it
- Use the **volume sliders** in the mixer panel to balance the two decks and control master output
- Click the **toggle view** button to expand one deck to full width

---

## Supported Audio Formats

Supports all formats provided by JUCE's `AudioFormatManager`, including:

- WAV
- MP3
- AIFF
- FLAC
- OGG Vorbis

---

## License

This project is licensed under the terms in the [LICENSE](LICENSE) file.
