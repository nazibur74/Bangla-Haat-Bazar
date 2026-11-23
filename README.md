# 🏪 Bangla Haat Bazar
### A 2D Animated Bangladeshi Village Marketplace Using C++ and OpenGL

**Bangla Haat Bazar** is a 2D computer graphics project developed using **C++, OpenGL, and GLUT/FreeGLUT**. The project represents a traditional Bangladeshi rural marketplace (Haat Bazar), featuring colorful shops, villagers, boats, a football field, environmental animations, and interactive gameplay.

The main objective of this project is to demonstrate fundamental computer graphics concepts, including line-drawing algorithms, geometric transformations, animation, object rendering, and user interaction.

---

## Project Screenshot

### Main Environment

![Bangla Haat Bazar Screenshot](assets/Demo.jpg)

---

## Project Demonstration

Watch the complete project demonstration on YouTube:

[![Bangla Haat Bazar - OpenGL Project Demo](https://img.youtube.com/vi/AuRmpwA_nSM/maxresdefault.jpg)](https://youtu.be/AuRmpwA_nSM)

▶️ **[Watch the Full Project Demo](https://youtu.be/AuRmpwA_nSM)**

---

## Key Features

### Rural Marketplace Environment
- Traditional Bangladeshi village marketplace.
- Multiple colorful shops with individual signboards.
- Shopkeepers, customers, and villagers.
- Different marketplace stalls, including vegetable, clothing, fish, pottery, and grocery shops.
- Trees, buildings, roads, and natural scenery.
- Rickshaw and bullock cart representations.

### Dynamic Day and Night Cycle
- Automatic day-to-night transition.
- Dawn, daytime, dusk, and nighttime environments.
- Animated sun and moon.
- Stars and shooting star effects.
- Nighttime lanterns and decorative lights.
- Firefly particle effects.

### Environmental Effects
- Animated rainfall.
- Wind effects.
- Fog and atmospheric effects.
- Water ripples and reflections.
- Animated clouds and birds.

### Football Field Animation
- Dedicated football field scene.
- Multiple animated football players.
- Football movement and bouncing.
- Player movement and kicking animations.

### Interactive Thief-Catching Mini-Game
- A dog controlled by the player.
- Arrow-key movement.
- An automatically moving thief.
- Dog barking when approaching the thief.
- Watchman alert and chasing behavior.
- Win and game-over conditions.
- 20-second game time limit.

---

## Keyboard Controls

| Key | Function |
|---|---|
| `SPACE` | Pause or resume animation |
| `R` | Toggle rainfall |
| `N` | Switch to nighttime |
| `D` | Switch to daytime |
| `T` | Enable or disable automatic day-night cycle |
| `G` | Start or restart the mini-game |
| `ESC` | Exit the mini-game or close the application |
| `↑` | Move the dog upward during the game; otherwise increase animation speed |
| `↓` | Move the dog downward during the game; otherwise decrease animation speed |
| `←` | Move the dog left during the game |
| `→` | Move the dog right during the game |

**Note:** The animation speed can be adjusted between 0.25 and 5.0 outside the mini-game.

---

## Computer Graphics Algorithms

This project implements fundamental computer graphics algorithms to construct and render different objects.

### 1. DDA Line Drawing Algorithm
Used for drawing lines and geometric structures.

### 2. Bresenham's Line Drawing Algorithm
Used for rendering structural elements, wheels, and field components.

### 3. Midpoint Circle Drawing Algorithm
Used for drawing circular objects, wheels, stars, and other round elements.

---

## 2D Geometric Transformations

The project implements custom 2D transformation matrices using OpenGL.

| Transformation | Description |
|---|---|
| Translation | Moves objects from one position to another |
| Rotation | Rotates objects around a reference point |
| Scaling | Changes object dimensions |
| Reflection | Creates mirrored objects along the Y-axis |
| Shearing | Changes the shape or orientation of objects |

These transformations help create movement, animation, and different object orientations throughout the environment.

---

## Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core programming language |
| OpenGL | 2D graphics rendering |
| GLUT / FreeGLUT | Window management and input handling |
| Windows API | Windows-specific functionality |
| WinMM Library | Background audio playback |

### Graphics and Programming Concepts
- 2D object rendering
- Line and circle drawing algorithms
- Geometric transformations
- Double buffering
- Timer-based animation
- Keyboard interaction
- Particle effects
- Collision and distance checking
- Basic game logic and AI movement

---

## System Requirements

- Windows operating system
- C++ compiler (MinGW/G++)
- OpenGL development libraries
- GLUT or FreeGLUT
- Windows Multimedia Library (`winmm`)
- Visual Studio Code, Code::Blocks, or another C++ IDE

---

## Installation and Execution

### Step 1: Clone the Repository

```bash
git clone https://github.com/YOUR_USERNAME/Bangla-Haat-Bazar.git
```

### Step 2: Navigate to the Project Directory

```bash
cd Bangla-Haat-Bazar
```

### Step 3: Configure Dependencies

Make sure OpenGL and FreeGLUT are installed and properly configured in your C++ development environment.

### Step 4: Compile the Project

For a MinGW/G++ environment with FreeGLUT configured:

```bash
g++ Graphics_Project.cpp -o BanglaHaatBazar.exe -lfreeglut -lopengl32 -lglu32 -lwinmm
```

### Step 5: Run the Application

```bash
BanglaHaatBazar.exe
```

**Important:** Keep `bazar.wav` in the application's working directory for background music playback.

---

## Project Structure

```text
Bangla-Haat-Bazar/
│
├── Graphics_Project.cpp
├── bazar.wav
├── README.md
│
└── assets/
    └── bangla-haat-bazar.jpg
```

---

## Project Objectives and Learning Outcomes

Through this project, the following computer graphics concepts were explored and implemented:

- Understanding fundamental 2D graphics programming.
- Implementing DDA, Bresenham's, and Midpoint Circle algorithms.
- Applying geometric transformations using matrices.
- Creating animated environments with OpenGL.
- Implementing keyboard-controlled interactions.
- Developing basic game mechanics and character movement.
- Working with timer-based animation and double buffering.
- Representing traditional Bangladeshi culture through computer graphics.

---

## 👨‍💻 Author

**Md. Nazibur Rahman**

Computer Science and Engineering  
Daffodil International University

- GitHub: [nazibur74](https://github.com/nazibur74)
- Project Demo: [Bangla Haat Bazar on YouTube](https://youtu.be/AuRmpwA_nSM)

---

## License

This project was developed for academic and educational purposes as part of a Computer Graphics course.

Feel free to explore the implementation and learn from the graphics techniques used in this project.

---

<p align="center">
  <b>Bangla Haat Bazar — Bringing a Traditional Bangladeshi Marketplace to Life Through Computer Graphics.</b>
</p>