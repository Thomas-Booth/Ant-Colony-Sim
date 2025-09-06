#include "ant_sim.h"
#include <math.h>
#include <time.h>
#include <omp.h>

// OpenGl Includes
#include <GLFW/glfw3.h>
#include <GL/gl.h>

// VALUES FOR CONTROLLING SIM BACKGROUND
#define WIDTH 1200
#define HEIGHT 800
#define GRID_SIZE 4
#define GRID_WIDTH WIDTH/GRID_SIZE
#define GRID_HEIGHT HEIGHT/GRID_SIZE
#define PI 3.1415923

// VALUES FOR CONTROLLING ANTS
#define ANT_COUNT 1000
#define ANT_SPEED 3.0f
#define VIEW_DIST 50.0f
#define RANDOMNESS_FACTOR 0.05f

// VALUES FOR CONTROLLING PHEROMONES
#define PHEROMONE_STRENGTH 10.0f
#define DECAY_RATE 0.99f  //TODO: Could alter this for different pheromone types
#define PHEROMONE_INFLUENCE 10.0f


// Defining grid maps for pheromone types
typedef struct {
    float FoodPheromone[GRID_WIDTH][GRID_HEIGHT];
    float HomePheromone[GRID_WIDTH][GRID_HEIGHT];
} PheromoneGrid;


// Create global list of ants and define nest
Ant ants[ANT_COUNT];
Nest nest;
FoodSource food;
PheromoneGrid pheromones;


// Define pheromone events
void deposit_pheromone(Ant *ant){
    // Find which pheromone grid the ant is in
    int grid_x = (int)(ant->x/GRID_SIZE);
    int grid_y = (int)(ant->y/GRID_SIZE);
    // Determine which type of pheromone to deposit
    if (ant->state == 1){
        pheromones.FoodPheromone[grid_x][grid_y] += PHEROMONE_STRENGTH;
        // Cap the pheromone level at 100
        if (pheromones.FoodPheromone[grid_x][grid_y] > 100.0f){
            pheromones.FoodPheromone[grid_x][grid_y] = 100;
        }
    } else {
        pheromones.HomePheromone[grid_x][grid_y] += PHEROMONE_STRENGTH;
        // Cap the pheromone level at 100
        if (pheromones.HomePheromone[grid_x][grid_y] > 100.0f){
            pheromones.HomePheromone[grid_x][grid_y] = 100;
        }
    }
}

// Return the level of pheromone in a grid
float check_pheromone(float x, float y, AntState pheromoneType){
    // Find which pheromone grid the ant is in
    int grid_x = (int)(x/GRID_SIZE);
    int grid_y = (int)(y/GRID_SIZE);
    // Check position is in bounds
    if (grid_x >= 0 && grid_x < GRID_WIDTH && grid_y >= 0 && grid_y < GRID_HEIGHT) {
        if (pheromoneType == 0){
            return pheromones.FoodPheromone[grid_x][grid_y];
        } else {
            return pheromones.HomePheromone[grid_x][grid_y];
        }
    } else {
        return 0.0f;
    }
}

// Decay the levels of pheromones by some rate
void decay_pheromone(){
    for (int i = 0; i < GRID_WIDTH; i++){
        for (int j = 0; j < GRID_HEIGHT; j++){
            if (pheromones.FoodPheromone[i][j] != 0.0f){
                pheromones.FoodPheromone[i][j] *= DECAY_RATE;
                // cleanup when pheromones are near negligible
                if (pheromones.FoodPheromone[i][j] < 0.01f){
                    pheromones.FoodPheromone[i][j] = 0;
                }
            }
            if (pheromones.HomePheromone[i][j] != 0){
                pheromones.HomePheromone[i][j] *= DECAY_RATE;
                if (pheromones.HomePheromone[i][j] < 0.01f){
                    pheromones.HomePheromone[i][j] = 0;
                }
            }
        }
    }
}

// Find probabilities of directions for the ant and choose one
float determine_probability(Ant *ant){
    // Create arrays for directions to check and probabilities
    int samples = 7;
    float directions[] = {ant->direction, ant->direction+(PI), ant->direction+(PI/3), ant->direction+(PI/6), ant->direction-(PI), ant->direction-(PI/3), ant->direction-(PI/6)}; // Currently only sampling areas ant can see
    float probs[samples];
    // Values for holding total probs and max level found
    float total;
    float max_level = 0.0f;

    for (int i = 0; i < samples; i++){
        // Find where our sensors point to
        float check_x = ant->x + (cosf(directions[i])*VIEW_DIST);
        float check_y = ant->y + (sinf(directions[i])*VIEW_DIST);
        // Find the pheromone at these points
        float pheromone_level = check_pheromone(check_x, check_y, ant->state);
        // Update max level found if needed
        if (pheromone_level > max_level){
            max_level = pheromone_level;
        }
        // Give a baseline probability to each direction
        probs[i] = 1.0f + (pheromone_level*PHEROMONE_INFLUENCE);
        // Add to our total of probability values
        total += probs[i];
    }
    // If no strong pheromones are found, just ignore them
    if (max_level < 0.5f){
        return -1.0f;
    }
    // Choosing direction with weighted probs
    float random_value = (float)(rand() / RAND_MAX)*total;
    float cumulative = 0.0f;
    // Loop over probabilities and use Roulette Wheel Selection
    for (int i = 0; i < samples; i++){
        cumulative += probs[i];
        if (random_value <= cumulative){
            return directions[i];
        }
    }
    // If an issue occurs, just return the last direction
    return directions[samples - 1];
}

void food_emit(){

}

// Functions to run simulation
void init_sim(){
    // Set seed for randomness
    srand(time(NULL));

    // Set pheromone maps to 0s
    for (int i = 0; i < GRID_WIDTH; i++){
        for (int j = 0; j < GRID_HEIGHT; j++){
            pheromones.FoodPheromone[i][j] = 0.0f;
            pheromones.HomePheromone[i][j] = 0.0f;
        }
    }

    // Create nest
    nest.x = WIDTH/8.0f;
    nest.y = HEIGHT/2.0f;
    nest.radius = 75.0f;

    // Put ants on starting positions
    for (int i = 0; i < ANT_COUNT; i++){
        ants[i].x = nest.x + ((rand() % 40) - 20);
        ants[i].y = nest.y + ((rand() % 40) - 20);
        ants[i].direction = (float)(rand() % 360) * (PI/180.0f);
        ants[i].state = 0;
        ants[i].carrying = 0;
    }

    // Create food source
    food.x = WIDTH - (WIDTH/4.0f);
    food.y = HEIGHT/2.0f;
    food.radius = 100.0f;
    food.amount = 10000;
}

void update_sim(){
    // Apply decay to any pheromones
    decay_pheromone();

    //TODO: Food Scent Deposit - Put some pheromone near food source
    //food_emit();

    //TODO: GET MULTI-THREADING DONE

    // Logic for ant movement
    for (int i = 0; i < ANT_COUNT; i++){
        // Generate pointer to ant struct
        Ant *ant = &ants[i];
        // Deposit pheromone before moving to nest space
        deposit_pheromone(ant);
        // Find direction our ant should move next
        float new_direction = determine_probability(ant);
        // Move to next position - checking if pheromones will affect it
        if (new_direction != -1.0f){
            if (ant->state == 0){
                // Add some randomness to movement
                float randomness = ((rand() % 31) - 15) * (PI/180.0f) * RANDOMNESS_FACTOR;
                ant->direction = new_direction + randomness;
            } else {
                // Add less randomness when going home as ants are actually kinda smart
                float randomness = ((rand() % 41) - 20) * (PI/180.0f) * (RANDOMNESS_FACTOR*0.8f);
                ant->direction = new_direction + randomness;
            }
        } else {
            if (ant->state == 0){
                // Ant moves completely randomly within its vision cone
                ant->direction += ((rand() % 121) - 60) * (PI/180);
            } else {
                // If returning home with pheromones, it know roughly where home is but we add some randomness
                float dx = nest.x - ant->x;
                float dy = nest.y - ant->y;
                float new_direction = atan2(dy, dx);
                float randomness = ((rand() % 41) - 20) * (PI/180) * (RANDOMNESS_FACTOR*0.25f);
                ant->direction = new_direction + randomness;
            }
        }
        // Move the ant to new position
        ant->x += cosf(ant->direction) * ANT_SPEED;
        ant->y += sinf(ant->direction) * ANT_SPEED;

        // TODO: DECIDE HOW TO DEAL IF AN ANT WALKS OUT OF RANGE
        // Wrap around screen edges
        if (ant->x < 0){
            ant->x = 0.0f;
        }
        if (ant->x >= WIDTH){
            ant->x = WIDTH - 1;
        }
        if (ant->y < 0){
            ant->y = HEIGHT-1;
        }
        if (ant->y >= HEIGHT){
            ant->y = 0;
        }

        if (ant->state == 0){
            // Check if ant has reached food source
            float dx = food.x - ant->x;
            float dy = food.y - ant->y;
            float distance = sqrt((dx*dx) + (dy*dy));
            if (distance <= food.radius && food.amount > 0){
                ant->state = 1;
                ant->carrying = 1;
                food.amount--;
            }
        } else {
            // Check if ant has reached nest
            float dx = nest.x - ant->x;
            float dy = nest.y - ant->y;
            float distance = sqrt((dx*dx) + (dy*dy));
            if (distance <= nest.radius){
                ant->state = 0;
                ant->carrying = 0;
            }
        }
    }
}


// OpenGL functions

// Draws a filled circle
void draw_circle(float x, float y, float radius, float r, float g, float b){
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    int segments = 20;
    for (int i = 0; i <= segments; i++){
        float angle = 2.0f * PI * i / segments;
        glVertex2f(x + cosf(angle) * radius, y + sinf(angle) * radius);
    }
    glEnd();
}

// Draws the simulation
void render(){
    glClear(GL_COLOR_BUFFER_BIT);

    // Set up 2D projection
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, WIDTH, HEIGHT, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Draw Pheromone trails
    for (int x = 0; x < GRID_WIDTH; x++){
        for (int y = 0; y < GRID_HEIGHT; y++){
            float food_strength = pheromones.FoodPheromone[x][y] / 50.0f;
            float home_strength = pheromones.HomePheromone[x][y] / 50.0f;

            if (food_strength > 0.02f || home_strength > 0.02f){
                float red = fmin(home_strength, 1.0f);
                float blue = fmin(food_strength, 1.0f);
                float green = fmin ((food_strength + home_strength) * 0.3f, 1.0f);

                glColor4f(red, green, blue, fmin(food_strength + home_strength, 0.6f));

                // Draw pheromone as small square
                float pixel_x = x * GRID_SIZE;
                float pixel_y = y * GRID_SIZE;

                glBegin(GL_QUADS);
                glVertex2f(pixel_x, pixel_y);
                glVertex2f(pixel_x + GRID_SIZE, pixel_y);
                glVertex2f(pixel_x + GRID_SIZE, pixel_y + GRID_SIZE);
                glVertex2f(pixel_x, pixel_y + GRID_SIZE);
                glEnd();
            }
        }
    }

    // Draw nest
    draw_circle(nest.x, nest.y, nest.radius, 0.6f, 0.4f, 0.2f);

    // Draw food source
    draw_circle(food.x, food.y, food.radius, 0.0f, food.amount/100.0f, 0.0f); // TODO: DRAW FOOD PROPORTIONAL TO AMOUNT LEFT

    // Draw ants
    for (int i = 0; i < ANT_COUNT; i++){
        Ant *ant = &ants[i];

        if (ant->carrying) {
            // Carrying food means ant will be yellow
            draw_circle(ant->x, ant->y, 4.0f, 1.0f, 0.7f, 0.0f);
        } else {
            // Searching ants will be black
            draw_circle(ant->x, ant->y, 3.0f, 0.1f, 0.1f, 0.1f);
        }

        // Draw direction indicator
        glColor3f(1.0f, 1.0f, 1.0f);
        glBegin(GL_LINES);
        glVertex2f(ant->x, ant->y);
        glVertex2f(ant->x + cosf(ant->direction) * 8, ant->y + sinf(ant->direction) * 8);
        glEnd();
    }
}

// GLFW Error callback
void error_callback(int error, const char* description){
    fprintf(stderr, "GLFW Error: %s\n", description);
}

// Handle Window Resizing
void framebuffer_size_callback(GLFWwindow* window, int width, int height){
    glViewport(0, 0, width, height);
}



int main(){
    // Initialise GLFW
    glfwSetErrorCallback(error_callback);

    if (!glfwInit()){
        fprintf(stderr, "Failed to initialise GLFW\n");
        return -1;
    }

    // Create Window
    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Ant Colony Simulation", NULL, NULL);

    if (!window){
        fprintf(stderr, "Failed to create window\n");
        glfwTerminate();
        return -1;
    }

    //Set up OpenGL context
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Enable V-Sync
    glfwSwapInterval(1);

    // Set Background Colour (Currently light grey)
    glClearColor(0.9f, 0.9f, 0.9f, 1.0f);

    //Enable blending for pheromone transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Initialise simulation
    init_sim();

    // Main Loop
    while (!glfwWindowShouldClose(window)){
        // Poll events
        glfwPollEvents();

        // Display how much food is left
        printf("\rFood left: %d   ", food.amount);
        fflush(stdout);  // force immediate printing

        // Update Simulation
        update_sim();

        // Render
        render();

        // Swap Buffers
        glfwSwapBuffers(window);

        // Exit on ESC
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
            glfwSetWindowShouldClose(window, GL_TRUE);
        }
    }

    // Cleanup
    glfwTerminate();
    return 0;
}