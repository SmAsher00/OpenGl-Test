#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <chrono>

// Given Endpoints: p1 = (2.8, 1.1), p2 = (9.2, 4.9)
const float x1_val = 2.8f, y1_val = 1.1f;
const float x2_val = 9.2f, y2_val = 4.9f;

void drawDDA() {
    float dx = x2_val - x1_val; // 6.4
    float dy = y2_val - y1_val; // 3.8

    int steps = (int)std::round(std::max(std::abs(dx), std::abs(dy))); // 6 steps

    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;

    float x = x1_val;
    float y = y1_val;

    // Green Squares for DDA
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
    // Integer rounded endpoints: p1 -> (3, 1), p2 -> (9, 5)
    int x1 = (int)std::round(x1_val); 
    int y1 = (int)std::round(y1_val); 
    int x2 = (int)std::round(x2_val); 
    int y2 = (int)std::round(y2_val); 

    int dx = std::abs(x2 - x1); // 6
    int dy = -std::abs(y2 - y1); // -4

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int err = dx + dy; // 6 + (-4) = 2

    // Red Center Dots for Bresenham
    glColor3f(1.0f, 0.0f, 0.0f);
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

void benchmarkFLOPS() {
    float dx = x2_val - x1_val;
    float dy = y2_val - y1_val;
    float steps = std::max(std::abs(dx), std::abs(dy));
    int total_steps = (int)std::round(steps);

    // Setup: 2 subtractions, 2 abs calls, 1 max, 2 divisions = 7 FLOPs
    // Per Loop Iteration: 2 additions, 2 round calls = 4 FLOPs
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
    std::cout << "Bresenham Performance: 0 Floating-Point Ops (Pure Integer Arithmetic)" << std::endl;
    std::cout << "==============================================\n" << std::endl;
}

int main() {
    if (!glfwInit()) return -1;

    GLFWwindow* window = glfwCreateWindow(600, 600, "Assignment 03 - DDA & Bresenham", NULL, NULL);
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
        glOrtho(0.0, 12.0, 0.0, 12.0, -1.0, 1.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        display();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}