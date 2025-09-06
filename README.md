# Ant Colony Simulation

A real-time ant colony simulation written in C using OpenGL and GLFW, demonstrating emergent swarm behavior through pheromone-based pathfinding.

Demo video/GIF showing ants finding food and creating trails would go here

## Features

### Core Simulation 
- Dual Pheromone System: Separate trails for food-seeking and nest-returning behaviors
- Individual Ant Characteristics: Each ant has unique speed, randomness, and pheromone sensitivity
- Probabilistic Movement: Ants make decisions based on pheromone concentrations with built-in randomness
- Dynamic Food Sources: Multiple food sources that deplete over time
- Real-time Visualization: Live pheromone trail rendering with color-coded intensities

### Visual Features 
- Pheromone Trail Visualization:
- Blue trails: Food pheromones (paths to food) 
- Red trails: Home pheromones (paths to nest)
- Purple/mixed: Overlapping trails
- Ant State Indicators: 
  - Black ants: Searching for food
  - Orange/yellow ants: Carrying food back to nest
  - White direction lines: Current movement direction
- Interactive Elements: Nest (brown circle) and food sources (green circles)

Screenshot showing the full simulation interface with pheromone trails would go here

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
```[bash] gcc -o ant_colony main.c -lglfw -lGL -lm```


## Usage

### Running the Simulation 
`bash`
```./ant_colony```

### Controls:
- ESC: Exit the simulation
- The simulation runs in real-time with no additional controls needed

### Configuration Key parameters can be modified at the top of `ant_sim.c`:

c #define MAX_ANTS 100              // Maximum number of ants #define MAX_FOOD_SOURCES 10       // Maximum food sources #define PHEROMONE_STRENGTH 10.0f  // Strength of pheromone deposits #define PHEROMONE_DECAY 0.995f    // Pheromone evaporation rate #define SENSING_DISTANCE 15.0f    // How far ants can sense pheromones #define RANDOM_WALK_STRENGTH 0.3f // Amount of random movement 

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

### Pheromone System - Grid-based storage: Screen divided into 4x4 pixel cells for efficient computation - Dual trail types: Separate pheromone layers for different navigation needs - Natural decay: Pheromones gradually evaporate, preventing outdated trails - Positive feedback: Successful paths get reinforced by multiple ants

### Movement Algorithm
1. Sample pheromone concentrations in 16 directions around the ant
2. Calculate movement probabilities based on:
- Pheromone strength (weighted by individual sensitivity)
- Random exploration factor
- Momentum (tendency to continue current direction)
3. Use probabilistic selection to choose direction
4. Add individual random variation to prevent synchronization

Diagram showing pheromone sampling and decision making process would go here

## Technical Details

### Performance Optimizations - Spatial grid: O(1) pheromone lookups using grid-based storage - Efficient rendering: Batch rendering of pheromone trails - Bounded arrays: Fixed-size arrays for predictable memory usage - Individual RNG: Each ant has its own random number generator to prevent synchronization

### Architecture  main.c ├── Simulation Core │   ├── Ant behavior logic │   ├── Pheromone management │   └── Physics updates ├── Rendering System │   ├── OpenGL visualization │   ├── Pheromone trail drawing │   └── Ant/environment rendering └── Window Management     ├── GLFW integration     └── Input handling 

## Customization

### Adding New Behaviors
The modular design makes it easy to extend:

- New ant types: Modify the Ant structure and update logic - Additional pheromone types: Extend the PheromoneGrid structure - Environmental obstacles: Add collision detection in movement updates - Dynamic food spawning: Modify food source management

### Parameter Tuning
Experiment with these values for different behaviors:

- High randomness (0.8+): More exploratory, chaotic movement - Low decay (0.98-): Longer-lasting trails, more highway formation - High pheromone influence (5.0+): Stronger trail-following behavior - Variable sensing distance: Affects how far ants can detect trails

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

## Contributing

Contributions are welcome! Areas for improvement:

1. Performance optimization: Better spatial data structures, multithreading 2. Visual enhancements: Better graphics, animation smoothing 3. Behavioral complexity: More sophisticated ant AI, environmental factors 4. User interface: GUI controls, parameter adjustment 5. Documentation: Code comments, algorithm explanations

### Development Setup 1. Fork the repository 2. Create a feature branch: git checkout -b feature-name 3. Make changes and test thoroughly 4. Submit a pull request with detailed description

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## References and Further Reading

- Ant Colony Optimization - Stigmergy in Social Insects - Swarm Intelligence: From Natural to Artificial Systems - The Ant Colony Optimization Meta-Heuristic

## Acknowledgments

- GLFW team for the excellent windowing library
- OpenGL community for graphics programming resources
- Biological research on ant colony behavior that inspired this simulation

---

Note: This simulation is for educational and research purposes. While based on real ant behavior, it's a simplified model focusing on core concepts rather than complete biological accuracy.

