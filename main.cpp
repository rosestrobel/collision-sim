#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <iostream>
#include <cmath>
#include <random>


GLFWwindow* StartGLFW();
void drawBall(float centerX, float centerY, float radius, float res);
void getDistance(float x1, float x2, float y1, float y2);

class Particle {
public:

    std::vector<float> position;
    std::vector<float> velocity;
    float radius;
    int res = 50;
    float screenHeight = 600.0f;
    float screenWidth = 800.0f;


    Particle(std::vector<float> position, std::vector<float> velocity, float radius) {
        this->position = position;
        this->velocity = velocity;
        this->radius = radius;
    }

    void accelerate(float x, float y) {
        this->velocity[0] += x;
        this->velocity[1] += y;
    }

    void updatePosition(float deltaTime) {
        this->position[0] += this->velocity[0] * deltaTime;
        this->position[1] += this->velocity[1] * deltaTime;
    }

    void checkBounds() {
        if (position[0] - radius < 0 || position[0] + radius > screenWidth) {
            velocity[0] *= -0.95;
        }
        if ( position[1] - radius < 0 || position[1] + radius > screenHeight) {
            velocity[1] *= -0.95;
        }

    }

    void drawBall() {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2d(position[0], position[1]);

    for (int i = 0; i <= res; i++) {
        float angle = 2.0f * 3.141592653589 * (static_cast<float>(i) / res);
        float x = position[0] + cos(angle) * radius;
        float y = position[1] + sin(angle) * radius;
        glVertex2d(x, y);
    }
    glEnd();
    }
};

int main() {
    
    double prevTime = glfwGetTime();
    GLFWwindow* window = StartGLFW();

    // std::vector<Particle> particles = {
    //     Particle(std::vector<float>{200.0f, 500.0f}, std::vector<float>{150.0f, -300.0f}, 10.0f),
    //     Particle(std::vector<float>{300.0f, 600.0f}, std::vector<float>{-150.0f, -300.0f}, 10.0f)
    // };

    // Randomize starting particle values
    std::random_device dev;
    std::mt19937 rng(dev());
    std::uniform_real_distribution<float> randX(20.0f, 780.0f);
    std::uniform_real_distribution<float> randY(20.0f, 580.0f);
    std::uniform_real_distribution<float> randVel(-200.0f, 200.0f);


    std::vector<Particle> particles;
    for (int i = 0; i < 50; i++) {
        particles.push_back(Particle({randX(rng), randY(rng)}, {randVel(rng), randVel(rng)}, 10.0f));
    }
    // Main window loop
    while(!glfwWindowShouldClose(window)) {
        if (!window) {
            glfwTerminate();
            return -1;
        }
        double currentTime = glfwGetTime();
        float deltaTime = currentTime - prevTime;
        prevTime = currentTime;
        
        glClear(GL_COLOR_BUFFER_BIT);

        for (auto& p : particles) {
            p.accelerate(0, -500.0f * deltaTime);
            p.updatePosition(deltaTime);
            p.checkBounds();
        }

            for (int i = 0; i < particles.size(); i++) {
                for (int j = i + 1; j < particles.size(); j++) {
                    Particle& a = particles[i];
                    Particle& b = particles[j];

                    float dx = b.position[0] - a.position[0];
                    float dy = b.position[1] - a.position[1];
                    float distance = std::sqrt(dx*dx + dy*dy);
                    
                    // Normalize vector
                    if (distance < a.radius + b.radius) {
                        float nx = dx / distance;
                        float ny = dy / distance;

                    
                        float overlapped = (a.radius + b.radius) - distance;
                        a.position[0] -= nx * overlapped * 0.5f;
                        a.position[1] -= ny * overlapped * 0.5f;
                        b.position[0] += nx * overlapped * 0.5f;
                        b.position[1] += ny * overlapped * 0.5f;

                        // swap velocities along collision axis
                        float aDot = a.velocity[0]*nx + a.velocity[1]*ny;
                        float bDot = b.velocity[0]*nx + b.velocity[1]*ny;
                        a.velocity[0] += (bDot - aDot) * nx;
                        a.velocity[1] += (bDot - aDot) * ny;
                        b.velocity[0] += (aDot - bDot) * nx;
                        b.velocity[1] += (aDot - bDot) * ny;
                }
            }
        }

        for (auto& p : particles) {
            p.drawBall();
        }


        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    return 0;
}

GLFWwindow* StartGLFW() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize glfw" <<std::endl;
        return nullptr;
    }
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    GLFWwindow* window = glfwCreateWindow(800.0f, 600.0f, "particle_sim", NULL, NULL);

    glfwMakeContextCurrent(window);
    glewInit();
    glMatrixMode(GL_PROJECTION); // Modifies the projection matrix 
    glLoadIdentity();
    glOrtho(0, 800, 0, 600, -1, 1); // Maps window pixel coords
    glMatrixMode(GL_MODELVIEW);
    return window;
}
