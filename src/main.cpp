#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#define _USE_MATH_DEFINES
#include <cmath>
#include <chrono>

#ifndef M_PI
#define M_PI 3.14159265358979323849
#endif

using namespace std;

float screenWidth = 1280.0f;
float screenHeight = 720.0f;

GLFWwindow* StartGLFW();
void drawCircle(float centerX, float centerY, float radius, int res);

class Object {
    public:

    vector<float> position;
    vector<float> velocity;
    float radius;
    Object(vector<float> position, vector<float> velocity, float radius) {
        this->position = position;
        this->velocity = velocity;
        this->radius   = radius;
    }

    void accelerate(float x, float y) {
        this->velocity[0] += x;
        this->velocity[1] += y;
    };
    void updatePos() {
        this->position[0] += this->velocity[0];
        this->position[1] += this->velocity[1];
    };
};

int main() {

    GLFWwindow* window = StartGLFW();
    if (!window) return -1;

    float centerX = screenWidth / 2.0f;
    float centerY = screenHeight / 2.0f;
    float radius = 50.0f;
    int res = 100;

    vector<float> position = {screenWidth / 2.0f, screenHeight};
    vector<float> velocity = {0.0f, 0.0f};

    while(!glfwWindowShouldClose(window)) {

        // --- Rendering ---
        glClearColor(0.12f, 0.12f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // --- draw the circle with function and position vector
        drawCircle(position[0], position[1], 50.0f, 50);
        position[0] += velocity[0];
        position[1] += velocity[1];
        velocity[0] += 9.81 / 20.0f;
        velocity[1] += -9.81 / 20.0f;  
        // position[1] -= 1.0f;                             // { velocity = dx/dt } dx -> change in distance | dt -> change in time

        if (position[1] < 0 || position[1] > screenHeight) velocity[1] *= -0.95;
        if (position[0] < 0 || position[0] > screenWidth) velocity[0] *= -0.95;

        glfwSwapBuffers(window); // swap buffers front back
        glfwPollEvents();        // poll envents (inputs)

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, GLFW_TRUE);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

GLFWwindow* StartGLFW() {
    if (!glfwInit()) {
        cerr << "failed to initialize glfw";
        return nullptr;
    }

    GLFWwindow* window = glfwCreateWindow((int)screenWidth, (int)screenHeight, "gravity", NULL, NULL);
    if (!window) {
        cerr << "failed to create glfw window";
        glfwTerminate();
        return nullptr;
    }
    glfwMakeContextCurrent(window);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, screenWidth, 0, screenHeight, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    return window;
}

void drawCircle(float centerX, float centerY, float radius, int res) {
    // --- Draw a circle ---
    glColor3f(0.9f, 0.4f, 0.2f); // orange circle color
    glBegin(GL_TRIANGLE_FAN);
    glVertex2d(centerX, centerY);
    for (int i = 0; i <= res; ++i) {
        float angle = 2.0f * M_PI * (static_cast<float>(i) / res);
        float x = centerX + cos(angle) * radius;
        float y = centerY + sin(angle) * radius;
        glVertex2d(x, y);
    }
    glEnd();
}