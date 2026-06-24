# Sonic Classic Heroes (OOP Project)

A C++/SFML platformer inspired by classic Sonic the Hedgehog games, built for the Object-Oriented Programming course project. Demonstrates inheritance, polymorphism, and modular class design across players, enemies, collectibles, and level systems.

## Story

South Island has been taken over by Dr. Robotnik's machines. Play as Sonic, Tails, or Knuckles — switch between them on the fly — to fight through three zones and a final boss to take the island back.

## Features

- Three playable characters with distinct abilities (Sonic's speed, Tails' flight, Knuckles' wall-breaking punch)
- Switch characters mid-game (`Z` key); shared health pool across the team
- Computer-controlled teammates that follow the active character
- 4 enemy types plus a final boss with its own attack pattern
- 3 levels + boss level, each with grid-based layouts, unique gravity/friction, and music
- Collectibles: rings, extra lives, and special boosts (speed/flight/invincibility)
- Hazards: bottomless pits, spikes, breakable walls
- Functional menu (New Game, Options with sound toggle)

## Architecture

Built around a class hierarchy following the submitted UML design (included as PDF):
- `Character` → `Player` → `Sonic` / `Tails` / `Knuckles`
- `Enemy` → `BatBrain` / `BeeBot` / `MotoBug` / `CrabMeat` / `EggStinger`
- `Collectible` → `Rings` / `ExtraLives` / `SpecialBoost`
- `Obstacle` → `Spikes`
- `Level`, `Menu`, `Game` tie everything together, with `Animation` and `Movement` as supporting helper classes

## Built With

- C++
- [SFML](https://www.sfml-dev.org/) (graphics, audio, window, system)

## Getting Started

### Prerequisites

- A C++ compiler (g++ / MSVC)
- SFML 3 installed and linked

### Build

```bash
cd Code
g++ main.cpp -o sonic -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
./sonic
```

(Windows users typically build via a Visual Studio project linked against SFML instead.)

### Controls

- Arrow keys: move / jump
- `Z`: switch active character
- `Esc`: quit

## Known Limitations

- Save/load and the high-score leaderboard (bonus features) are not implemented; the CONTINUE and STATS menu options are present but currently no-ops.
- `Data/Data/` contains a near-duplicate of the asset folder from an earlier export — kept as-is to avoid losing a slightly different sprite frame, but could be cleaned up.

## Course Context

Built for an Object-Oriented Programming course project. UML diagrams (initial and updated) are included as PDFs.
