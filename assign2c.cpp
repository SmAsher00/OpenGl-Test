#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <chrono>

// Explicitly defined global values for Assignment 04
const float x1_val = 3.4f;
const float y1_val = 1.1f;
const float x2_val = 6.9f;
const float y2_val = 7.0f;

void drawDDA() {
    int x1 = (int)std::round(x1_val);
    int y1 = (int)std::round(y1_val);
    int x2 = (int)std::round(x2_val);
    int y2 = (int)std::round(y2_val);

    int dx = x2 - x1;
    int dy = y2 - y1;

    int steps = std::max(std::abs(dx), std::abs(dy));

    float xInc = (float)dx / (float)steps;
    float yInc = (float)dy / (float)steps;

    float x = (float)x1;
    float y = (float)y1;

    glColor3f(0.0f, 1.0f, 0.0f);
    glPointSize(10.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++) {
        glVertex2i((int)std::round(x), (int)std::round(y));
        x += xInc;
        y += yInc;
    }
    glEnd();
}

void drawBresenham() {
    int x1 = (int)std::round(x1_val);
    int y1 = (int)std::round(y1_val);
    int x2 = (int)std::round(x2_val);
    int y2 = (int)std::round(y2_val);

    int dx = std::abs(x2 - x1);
    int dy = std::abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int x = x1;
    int y = y1;

    glColor3f(1.0f, 0.0f, 0.0f);
    glPointSize(4.0f);
    glBegin(GL_POINTS);

    if (dy > dx) {
        int p = 2 * dx - dy;
        for (int i = 0; i <= dy; i++) {
            glVertex2i(x, y);
            y += sy;
            if (p >= 0) {
                x += sx;
                p += 2 * (dx - dy);
            } else {
                p += 2 * dx;
            }
        }
    } else {
        int p = 2 * dy - dx;
        for (int i = 0; i <= dx; i++) {
            glVertex2i(x, y);
            x += sx;
            if (p >= 0) {
                y += sy;
                p += 2 * (dy - dx);
            } else {
                p += 2 * dy;
            }
        }
    }

    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.2f, 0.4f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(x1_val, y1_val);
        glVertex2f(x2_val, y2_val);
    glEnd();

    drawDDA();
    drawBresenham();
}

void benchmarkFLOPS() {
    float dx = x2_val - x1_val;
    float dy = y2_val - y1_val;
    float steps = std::max(std::abs(dx), std::abs(dy));
    int total_steps = (int)std::round(steps);

    long long total_flops_per_exec = 7 + (4LL * (total_steps + 1));
    long long iterations = 10000000;

    float xInc = dx / steps;
    float yInc = dy / steps;

    auto start = std::chrono::high_resolution_clock::now();
    for (long long k = 0; k < iterations; k++) {
        float x = x1_val;
        float y = y1_val;
        for (int i = 0; i <= total_steps; i++) {
            float rx = std::round(x);
            float ry = std::round(y);
            x += xInc;
            y += yInc;
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;

    double total_flops = total_flops_per_exec * iterations;
    double gflops = (total_flops / diff.count()) / 1e9;

    std::cout << "\n==============================================" << std::endl;
    std::cout << "           FLOPS COMPUTATION RESULTS          " << std::endl;
    std::cout << "==============================================" << std::endl;
    std::cout << "Total Steps Per Line: " << total_steps << std::endl;
    std::cout << "Floating Point Ops Per Line Run: " << total_flops_per_exec << " FLOPs" << std::endl;
    std::cout << "Time Elapsed (10M Runs): " << diff.count() << " seconds" << std::endl;
    std::cout << "Calculated DDA Performance: " << gflops << " GFLOPS" << std::endl;
    std::cout << "Bresenham Performance: 0 FLOPs (Pure Integer Arithmetic)" << std::endl;
    std::cout << "==============================================\n" << std::endl;
}

int main() {
    if (!glfwInit()) return -1;

    GLFWwindow* window = glfwCreateWindow(600, 600, "Assignment 04 - DDA & Bresenham", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    benchmarkFLOPS();

    while (!glfwWindowShouldClose(window)) {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(-0.5, 10.5, -0.5, 10.5, -1.0, 1.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        display();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}