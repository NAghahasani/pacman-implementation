
![Pac-Man](https://encrypted-tbn0.gstatic.com/images?q=tbn:ANd9GcSkg9QW_2uRrmo7vse9OrcpL__VGFXTLXEDsg&s)
# 🟡 Pac-Man (C++ / Qt)

## 🎮 Overview
Classic **Pac-Man** recreated in C++ using the **Qt Framework**. Navigate the maze, collect pellets, avoid ghosts, and aim for a high score!

## 🕹️ Controls
- `1` → ⬅️ Move Left
- `3` → ➡️ Move Right
- `2` → ⬇️ Move Down
- `5` → ⬆️ Move Up

## 🍽️ Objectives
- Eat all pellets on the map to win 🎉
- Avoid ghosts unless powered up with a **Power Pellet** ⚡
- Eat ghosts during panic mode for bonus points 👻

## 👻 Ghost AI Strategies
- **Red:** Directly chases Pac-Man's current position 🔴
- **Pink:** Predicts and targets 4 tiles ahead of Pac-Man's direction 🎀
- **Green:** Ambushes Pac-Man using the relative vector between Pac-Man and the Red ghost 💚
- **Yellow:** Chases Pac-Man from afar, but retreats when getting too close 💛

## 🏗️ Implementation & Structure
- `Game` — Manages the 2D grid map, timers, score, and win/lose states
- `Pacman` — Handles grid-aligned movement, sprite animations, and pellet consumption
- `Enemy` — Controls ghost movement, panic mode, and pluggable chasing strategies
- `GameObject` — Base `QGraphicsPixmapItem` class for walls, pellets, power-ups, and characters
- **Map & Assets:** Loaded dynamically from `map.txt` and embedded via `resources.qrc` 🗺️

## ⚡ Features
- Smooth grid-based movement and directional sprite animations
- Four ghosts with distinct pursuit and ambush behaviors
- Power-ups that temporarily switch ghosts into panic mode
- Real-time score tracking

## ▶️ How to Run
1. Clone the repository:
   ```bash
   git clone [https://github.com/NAghahasani/pacman-implementation.git](https://github.com/NAghahasani/pacman-implementation.git)
   ```
2. Open `Qt-pac-man.pro` in **Qt Creator** 🖥️
3. Configure your Desktop Qt kit, then **Build and Run** 🏃‍♂️
