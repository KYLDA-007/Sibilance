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
### Box calculator (closed box)

![Box calculator](screenshots/devlog3.3.png)

- **Speaker picker** – choose a speaker from the database and its Fs, Qts and Vas are filled in
- **Box volume (Vb)** and **resonance in the box (Fc)** from a target Qtc
- **Box dimensions** – internal and external W × H × D using the golden ratio and wall thickness
- **Live calculation** – results update when you change any value
- **Help** – explains all parameters

![Box calculator help](screenshots/devlog3.4.png)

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
- Save the speaker database to a file (right now it is cleared when the app closes)
- Cutting list for the box panels and F3
- Ported (bass reflex) box
- Amplifier and level conversion pages