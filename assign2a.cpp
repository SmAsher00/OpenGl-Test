#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>

// Endpoints given: p1 = (8.8, 0.8), p2 = (1.3, 4.0)
const float x1_val = 1.3f, y1_val = 4.0f;
const float x2_val = 8.8f, y2_val = 0.8f;

void drawDDA() {
    float dx = x2_val - x1_val; // 7.5
    float dy = y2_val - y1_val; // -3.2

    int steps = (int)std::round(std::max(std::abs(dx), std::abs(dy))); // 8 steps

    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;

    float x = x1_val;
    float y = y1_val;

    // Green Squares for DDA
    glColor3f(0.0f, 1.0f, 0.0f);
    glPointSize(10.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++) {
        glVertex2f((float)std::round(x), (float)std::round(y));
        x += xInc;
        y += yInc;
    }
    glEnd();
}

void drawBresenham() {
    // 1. Round inputs to integer grid points: (1,4) to (9,1)
    int x1 = (int)std::round(x1_val); 
    int y1 = (int)std::round(y1_val); 
    int x2 = (int)std::round(x2_val); 
    int y2 = (int)std::round(y2_val); 

    int dx = std::abs(x2 - x1); // 8
    int dy = -std::abs(y2 - y1); // -3 (negative for Bresenham error accumulator)

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int err = dx + dy; // 8 + (-3) = 5

    glColor3f(1.0f, 0.0f, 0.0f); // Red center points
    glPointSize(4.0f);
    glBegin(GL_POINTS);

    while (true) {
        glVertex2i(x1, y1);

        if (x1 == x2 && y1 == y2) break;

        int e2 = 2 * err;
        if (e2 >= dy) { 
            err += dy; 
            x1 += sx; 
        }
        if (e2 <= dx) { 
            err += dx; 
            y1 += sy; 
        }
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Continuous blue reference line
    glColor3f(0.2f, 0.4f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(x1_val, y1_val);
        glVertex2f(x2_val, y2_val);
    glEnd();

    drawDDA();
    drawBresenham();
}

int main() {
    if (!glfwInit()) return -1;

    GLFWwindow* window = glfwCreateWindow(600, 600, "Assignment 02 - Fixed", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    while (!glfwWindowShouldClose(window)) {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);

        // Setup Projection inside render loop to prevent matrix drift
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0.0, 10.0, 0.0, 10.0, -1.0, 1.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        display();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}