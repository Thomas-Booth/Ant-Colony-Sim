# Ant Colony Simulation

A real-time ant colony simulation written in C using OpenGL and GLFW, demonstrating emergent swarm behavior through pheromone-based pathfinding.
<div align="center">
  <img src="/ant_colony_demo.gif" width="250" height="250"/>
</div>

## Features

### Core Simulation 
- Dual Pheromone System: Separate trails for food-seeking and nest-returning behaviors
- Probabilistic Movement: Ants make decisions based on pheromone concentrations with built-in randomness
- Dynamic Food Sources: Food sources that deplete over time
- Real-time Visualization: Live pheromone trail rendering with color-coded intensities

### Visual Features 
- Pheromone Trail Visualization:
- Blue trails: Food pheromones (paths to food) 
- Red trails: Home pheromones (paths to nest)
- Purple/mixed: Overlapping trails
- Ant State Indicators: 
  - Black ants: Searching for food
  - Orange ants: Carrying food back to nest
  - White direction lines: Current movement direction
- Interactive Elements: Nest (brown circle) and food sources (green circles)

## Scientific Accuracy

This simulation models several key aspects of real ant colony behavior:

- Stigmergy: Indirect coordination through environmental modification (pheromone trails) 
- Foraging Behavior: Transition between exploration and exploitation phases
- Trail Formation: Positive feedback loops leading to efficient pathfinding
- Individual Variation: Realistic behavioral differences between colony members

## Installation

### Prerequisites
- C compiler (GCC, Clang, or MSVC)
- GLFW3 library
- OpenGL support

## Building

### Manual Compilation 
```bash 
gcc -g ant_sim.c -o ant_sim.exe -lglfw3 -lopengl32 -lgdi32 -luser32 -lkernel32 -lm   
```


## Usage

### Running the Simulation 
```bash
./ant_colony.exe
```

### Controls:
- ESC: Exit the simulation
- The simulation runs in real-time with no additional controls needed

### Configuration Key parameters can be modified at the top of `ant_sim.c`:

```c
#define ANT_COUNT 1000                  // Maximum number of ants
#define PHEROMONE_STRENGTH 10.0f        // Strength of pheromone deposits
#define DECAY_RATE 0.995f          // Pheromone evaporation rate
#define VIEW_DIST 15.0f                 // How far ants can sense pheromones
#define RANDOMNESS_FACTOR 0.3f          // Amount of random movement 
```

## How It Works

### Ant Behavior States
1. Searching (Black ants):
  - Random exploration with pheromone-guided movement
  - Follow food pheromone trails when available
  - Drop home pheromone trails for return navigation

2. Returning (Orange ants):
  - Follow home pheromone trails back to nest
  - Drop food pheromone trails for other ants to follow
  - More focused movement with less randomness

### Pheromone System 
- Grid-based storage: Screen divided into 4x4 pixel cells for efficient computation
- Dual trail types: Separate pheromone layers for different navigation needs
- Natural decay: Pheromones gradually evaporate, preventing outdated trails
- Positive feedback: Successful paths get reinforced by multiple ants

### Movement Algorithm
1. Sample pheromone concentrations in 7 directions around the ants set view-cone/line of sight (this covers 180degrees)
2. Calculate movement probabilities based on:
    - Pheromone strength
    - Random exploration factor
3. Use probabilistic selection to choose direction
4. Add individual random variation to prevent synchronization

## Customization

### Adding New Behaviors
The modular design makes it easy to extend:

- New ant types: Modify the Ant structure and update logic
- Additional pheromone types: Extend the PheromoneGrid structure
- Environmental obstacles: Add collision detection in movement updates
- Dynamic food spawning: Modify food source management

## Known Issues and Future Improvements

### Current Limitations
- Fixed window size (easily modifiable in constants)
- No save/load functionality
- Limited food source variety

### Planned Features
-   Interactive food placement with mouse
-   Multiple ant colonies with competition
-   Obstacle placement and navigation
-   Performance metrics and statistics display
-   Configuration file support
-   Trail strength visualization improvements
