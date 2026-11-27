# ma_vn

A small C++ visual novel built with **raylib**, featuring **Terry** outside **Blackbriar Manor**.

## About the Project

This started as a quick experiment in C++ and raylib—handling screen states (`MainMenu` and `Dialogue`), word-wrapped dialogue inside a custom text box, sprite slicing from a texture atlas, and stepping through story beats with `SPACE`.

Meet **Terry**: a laid-back, neon-striped powerhouse who struck a truce with the restless ghosts of **Blackbriar Manor**[cite: 1]. Between creaking floorboards, shifting shadows, and rhythm-style hazards, he keeps things moving and helps travelers watch their step.

## Controls

- **Main Menu:** Left-click the **Play** button to enter the dialogue screen (the **Settings** button is currently a placeholder).
- **Dialogue:** Press **`SPACE`** to advance through Terry's lines.

## Building & Running

Make sure you have **raylib** installed and keep `atlas.png` and `terry.png` in your working directory when launching the binary.

~~~bash
g++ main.cpp -o ma_vn -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./ma_vn
~~~

*(Adjust linker flags as needed for your OS and raylib setup.)*

## Assets & Credit Requirement

All character art (including **Terry**), sprites, and visual assets in this repository were created by **AyoubCh9807**[cite: 1].

- **Credit Required:** If you use, remix, share, or build upon **Terry**, the artwork, or any assets from this project, you **must** give clear credit to **AyoubCh9807** and link back to this repository (`[https://github.com/AyoubCh9807/ma_vn](https://github.com/AyoubCh9807/ma_vn)`).
- Please do not reupload the character or art assets as your own original work.
