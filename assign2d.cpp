#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <vector>

struct Point {
    int x, y;
};

// Explicitly rounded integer vertices directly from Assignment-05
// p1=(7.5, 9.2) -> (8, 9)
// p2=(4.4, 5.4) -> (4, 5)
// p3=(4.4, 0.4) -> (4, 0)
// p4=(10.4, 0.4) -> (10, 0)
// p5=(10.4, 5.4) -> (10, 5)
const Point p1 = {8, 9};
const Point p2 = {4, 5};
const Point p3 = {4, 0};
const Point p4 = {10, 0};
const Point p5 = {10, 5};

void drawDDALine(Point start, Point end) {
    int dx = end.x - start.x;
    int dy = end.y - start.y;
    int steps = std::max(std::abs(dx), std::abs(dy));

    if (steps == 0) {
        glVertex2i(start.x, start.y);
        return;
    }

    float xInc = (float)dx / (float)steps;
    float yInc = (float)dy / (float)steps;

    float x = (float)start.x;
    float y = (float)start.y;

    for (int i = 0; i <= steps; i++) {
        // Adding 0.5f explicitly rounds floats to nearest int cleanly without std::round glitching
        glVertex2i((int)(x + 0.5f), (int)(y + 0.5f));
        x += xInc;
        y += yInc;
    }
}

void drawBresenhamLine(Point start, Point end) {
    int x1 = start.x;
    int y1 = start.y;
    int x2 = end.x;
    int y2 = end.y;

    int dx = std::abs(x2 - x1);
    int dy = std::abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int x = x1;
    int y = y1;

    if (dx > dy) {
        int p = 2 * dy - dx;
        for (int i = 0; i <= dx; i++) {
            glVertex2i(x, y);
            if (p >= 0) {
                y += sy;
                p -= 2 * dx;
            }
            x += sx;
            p += 2 * dy;
        }
    } else {
        int p = 2 * dx - dy;
        for (int i = 0; i <= dy; i++) {
            glVertex2i(x, y);
            if (p >= 0) {
                x += sx;
                p -= 2 * dy;
            }
            y += sy;
            p += 2 * dx;
        }
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    std::vector<std::pair<Point, Point>> edges = {
        {p1, p2}, {p2, p3}, {p3, p4}, {p4, p5}, {p5, p1}
    };

    // 1. Blue Line
    glColor3f(0.2f, 0.4f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    for (const auto& edge : edges) {
        glVertex2i(edge.first.x, edge.first.y);
        glVertex2i(edge.second.x, edge.second.y);
    }
    glEnd();

    // 2. Green DDA Squares
    glColor3f(0.0f, 1.0f, 0.0f);
    glPointSize(10.0f);
    glBegin(GL_POINTS);
    for (const auto& edge : edges) {
        drawDDALine(edge.first, edge.second);
    }
    glEnd();

    // 3. Red Bresenham Dots
    glColor3f(1.0f, 0.0f, 0.0f);
    glPointSize(4.0f);
    glBegin(GL_POINTS);
    for (const auto& edge : edges) {
        drawBresenhamLine(edge.first, edge.second);
    }
    glEnd();
}

int main() {
    if (!glfwInit()) return -1;

    GLFWwindow* window = glfwCreateWindow(700, 700, "Assignment 05 - Fixed", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    while (!glfwWindowShouldClose(window)) {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(-1.0, 12.0, -1.0, 11.0, -1.0, 1.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        display();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}