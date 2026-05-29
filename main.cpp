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

    glm::vec2 position;
    glm::vec2 velocity;
    float radius;
    int res = 50;
    float screenHeight = 600.0f;
    float screenWidth = 800.0f;


    Particle(glm::vec2 position, glm::vec2 velocity, float radius) {
        this->position = position;
        this->velocity = velocity;
        this->radius = radius;
    }

    void accelerate(float x, float y) {
        this->velocity.x += x;
        this->velocity.y += y;
    }

    void updatePosition(float deltaTime) {
        this->position.x += this->velocity.x * deltaTime;
        this->position.y += this->velocity.y * deltaTime;
    }

    void checkBounds() {
        if (position.x - radius < 0) {
            velocity.x *= -0.95f;
            position.x = radius;
        }
        else if (position.x + radius > screenWidth) {
            velocity.x *= -0.95f;
            position.x = screenWidth - radius;
        }

        if (position.y - radius < 0) {
            velocity.y *= -0.95f;
            position.y = radius;
        }
        else if (position.y + radius > screenHeight) {
            velocity.y *= -0.95f;
            position.y = screenHeight - radius;
        }
    }

    void drawBall() {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2d(position.x, position.y);

    for (int i = 0; i <= res; i++) {
        float angle = 2.0f * 3.141592653589 * (static_cast<float>(i) / res);
        float x = position.x + cos(angle) * radius;
        float y = position.y + sin(angle) * radius;
        glVertex2d(x, y);
    }
    glEnd();
    }
};

int main() {
    
    double prevTime = glfwGetTime();
    GLFWwindow* window = StartGLFW();
    bool shouldClearScreen = false;
    int n = 500;

    // std::vector<Particle> particles = {
    //     Particle(std::vector<float>{200.0f, 500.0f}, std::vector<float>{150.0f, -300.0f}, 10.0f),
    //     Particle(std::vector<float>{300.0f, 600.0f}, std::vector<float>{-150.0f, -300.0f}, 10.0f)
    // };

    // Randomize starting particle values
    std::random_device dev;
    std::mt19937 rng(dev());
    std::uniform_real_distribution<float> randX(20.0f, 780.0f);
    std::uniform_real_distribution<float> randY(20.0f, 580.0f);
    std::uniform_real_distribution<float> randVel(-100.0f, 100.0f);


    std::vector<Particle> particles;
    particles.reserve(n);
    for (int i = 0; i < n; i++) {
        particles.emplace_back(glm::vec2(randX(rng), randY(rng)), glm::vec2(randVel(rng), randVel(rng)), 5.0f);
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

                    float dx = b.position.x - a.position.x;
                    float dy = b.position.y - a.position.y;
                    float distance = std::sqrt(dx*dx + dy*dy);
                    
                    // Normalize vector
                    if (distance < a.radius + b.radius) {
                        if (distance == 0.0f) continue;

                        glm::vec2 normal = (b.position - a.position) / distance;

                        float overlapped = (a.radius + b.radius) - distance;
                        a.position -= normal * (overlapped * 0.5f);
                        b.position += normal * (overlapped * 0.5f);

                        // Scalar projections
                        float aDot = glm::dot(a.velocity, normal);
                        float bDot = glm::dot(b.velocity, normal);

                        a.velocity += (bDot - aDot) * normal;
                        b.velocity += (aDot - bDot) * normal;
                }
            }
        }

        for (auto& p : particles) {
            p.drawBall();
        }


        // if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
        //     shouldClearScreen = true;
        //     particles.clear();
        // }

        // if (shouldClearScreen) {
        //     shouldClearScreen = false;

        //     for (int i = 0; i < n; i++) {
        //         particles.push_back(Particle({randX(rng), randY(rng)}, {randVel(rng), randVel(rng)}, 10.0f));
        //     }
        // }

        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
            for (auto& p : particles) {
                p.position = glm::vec2(randX(rng), randY(rng));
            }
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
    glMatrixMode(GL_PROJECTION); 
    glLoadIdentity();
    glOrtho(0, 800, 0, 600, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    return window;
}
