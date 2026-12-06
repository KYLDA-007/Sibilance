# Sibilance
 
A desktop app for DIY audio, written in C++ with Qt. It helps with speakers and speaker boxes and has a simple audio player.
 
This is my first C++ project. I'm learning Qt and C++ while building it.
 
## Usage
 
![Main page with tiles](screenshots/devlog3.png)
 
The main page has tiles for each section. Click a tile to open it and use **back** to return.
 
## Features
 
### Audio player
- **Open** – choose an audio file (mp3, wav, ogg, flac)
- **Play / Pause** – the button shows up after a file is loaded
### Speaker database

![Speaker database](screenshots/devlog3.1.png)

- **Add** – create a speaker from the form
- **Save** – update the selected speaker
- **Delete** – remove the selected speaker (with confirmation)
- **Parameters** – name, brand, impedance, power, sensitivity and Thiele-Small parameters Fs, Qts and Vas
- **Saved automatically** – the database is stored in a file and loaded again when the app starts
### Box calculator (closed box)

![Box calculator](screenshots/devlog3.3.png)

- **Speaker picker** – choose a speaker from the database and its Fs, Qts and Vas are filled in. When you change a value by hand, the picker switches to *--custom--*
- **Box volume (Vb)**, **resonance in the box (Fc)** and **F3** (how low the box plays) from a target Qtc
- **Box dimensions** – internal and external W × H × D using the golden ratio and wall thickness
- **Live calculation** – results update when you change any value
- **ⓘ tooltips** – hover over a label to see what the parameter means
- **Export PDF** – save the design (speaker, results and box size) as an A4 page for the workshop

### Bass reflex calculator

- **Speaker picker** – same as in the box calculator
- **Box volume (Vb)**, **port tuning (Fb)** and **F3** (how low the box plays)
- **Qts check** – speakers with Qts above 0.5 belong in a closed box and the app tells you
- **Port length** – from the port diameter and number of ports, with a warning when the port is too short or too long for the box
- **Box dimensions** – internal and external W × H × D
- **ⓘ tooltips** – explain every parameter

## How to run
 
You need Qt 6 (Widgets and Multimedia), CMake and a C++17 compiler.
 
On Debian / Ubuntu / Linux Mint:
 
```
sudo apt install qt6-base-dev qt6-multimedia-dev cmake g++
```
 
Build and run:
 
```
git clone <repo-url>
cd Sibilance
cmake -B build
cmake --build build
./build/Sibilance
```
 
## Planned
- Cutting list for the box panels
- PDF export for the bass reflex box
- Frequency response graph
- Amplifier and level conversion pages