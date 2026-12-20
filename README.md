# Sibilance
 
A desktop app for DIY audio, written in C++ with Qt. It helps with speakers and speaker boxes.
 
This is my first C++ project. I'm learning Qt and C++ while building it.
 
## Usage

Everything is in one window. Pick a tool in the **Tools** panel on the left and the page opens on the right. The panel can be moved, floated or hidden (**View → Tools**).
 
## Features

### Speaker database

![Speaker database](screenshots/speakerdatabase.png)

- **Add** – create a speaker from the form
- **Save** – update the selected speaker
- **Delete** – remove the selected speaker (with confirmation)
- **Parameters** – name, brand, impedance, power, sensitivity and Thiele-Small parameters Fs, Qts and Vas

### Box calculator (closed box)

![Box calculator](screenshots/closedbox.png)

- **Speaker picker** – choose a speaker from the database and its Fs, Qts and Vas are filled in
- **Box volume (Vb)** and **resonance in the box (Fc)** from a target Qtc
- **Box dimensions** – internal and external W × H × D using the golden ratio and wall thickness
- **Live calculation** – results update when you change any value
- **Cutting list** – sizes of all six panels, ready for the saw 
- **Frequency responce graph** – the closed box curve compared with a bass reflex box for the same speaker 
- **Help** – explains all parameters

### Bass reflex calculator 

![Bass reflex calculator](screenshots/bassreflex.png)

- **Port length** - from the port diameter and number of ports
- **tooltips** - hover over a label to see what the parameter means
- **Export PDF** - save the design (speaker, result and box size) as an A4 page for the workshop
- **frequency responce graph** – shows how the box plays in the bass

### Amplifier 

![Amplifier](screenshots/amplifier.png)

- **Speaker picker** – choose a speaker from the database and its sensitivity and impedance are filled in. When you change a value by hand, the picker switches to *--custom--*
- **Max loudness** – how loud the speaker play at full power at your distance 
- **ⓘ tooltips** – explain every parameter

### Crossover

![Crossover](screenshots/crossover.png)

- **Speaker picker** - fills in the impedance of the woofer and the tweeter from the database.
- **Schematic** - shows the circurit with the calculated values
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

- L-pad and second-order crossover
- Saved box designs 
- Room models - calculate the bass resonances of your room from its size
- Bandpass box - a new box type next to closed box and bass reflex 
