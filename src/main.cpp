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

float screenWidth = 800.0f;
float screenHeight = 600.0f;



const float G = 6.6743e-11;

GLFWwindow* StartGLFW();

class Object {
    public:

    vector<float> position;
    vector<float> velocity;
    float radius;
    float mass;

    Object(vector<float> position, vector<float> velocity, float mass, float radius = 15.0f) {
        this->position = position;
        this->velocity = velocity;
        this->mass     = mass;
        this->radius   = radius;
    }

    void accelerate(float x, float y) {
        this->velocity[0] += x; // gravity in x | +x -> right | -x -> left
        this->velocity[1] += y; // gravity in y | +y -> up    | -y -> down
    };
    void updatePos() {
        this->position[0] += this->velocity[0] / 1000.0f;
        this->position[1] += this->velocity[1] / 1000.0f;
    };

    void drawCircle(float r = 0.9f, float g = 0.4f, float b = 0.2f, int res = 50) {
        // --- Draw a circle ---
        glColor3f(r, g, b); // orange circle color
        glBegin(GL_TRIANGLE_FAN);
        glVertex2d(this->position[0], this->position[1]);
        for (int i = 0; i <= res; ++i) {
            float angle = 2.0f * M_PI * (static_cast<float>(i) / res);
            float x = this->position[0] + cos(angle) * radius;
            float y = this->position[1] + sin(angle) * radius;
            glVertex2d(x, y);
        }
        glEnd();
    }
};

int main() {

    GLFWwindow* window = StartGLFW();
    if (!window) return -1;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, screenWidth, 0, screenHeight, -1, 1);

    vector<Object> objs = {
        Object(vector<float>{100.0f, 300.0f}, vector<float>{0.0f, 1500.0f}, 7.35e22), // mass of the moon -> 7.35x10e22
        Object(vector<float>{700.0f, 300.0f}, vector<float>{0.0f, -1500.0f}, 7.35e22)
    };

    while(!glfwWindowShouldClose(window)) {

        // --- Rendering ---
        glClearColor(0.09f, 0.09f, 0.09f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // --- Rendering Objects ---
        for (auto& obj : objs) {

            for (auto& obj2 : objs) {
                if (&obj2 == &obj) continue;
                float dx = obj2.position[0] - obj.position[0];
                float dy = obj2.position[1] - obj.position[1];
                float distance = sqrt(dx*dx+dy*dy);
                vector<float> direction = {dx / distance, dy / distance};
                distance *= 1000;

                float Gforce = (G * obj.mass * obj2.mass) / (distance*distance);
                float acc1 = Gforce / obj.mass;

                vector<float> acc = {acc1 * direction[0], acc1 * direction[1]};
                obj.accelerate(acc[0], acc[1]);
            }

            obj.updatePos();
            obj.drawCircle();

            if (obj.position[1] < 0 || obj.position[1] > screenHeight) obj.velocity[1] *= -0.95f;
            if (obj.position[0] < 0 || obj.position[0] > screenWidth) obj.velocity[0] *= -0.95f;
        }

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

    return window;
}