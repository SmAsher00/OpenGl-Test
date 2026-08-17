#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <iostream>

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    float x1 = 2.8f, y1 = 1.1f;
    float x2 = 9.2f, y2 = 4.9f;

    // Draw continuous red line
    glColor3f(1.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    glEnd();

    // Calculate slope (m) and intercept (c)
    float m = (y2 - y1) / (x2 - x1);
    float c = y1 - m * x1;

    // Draw green discrete pixels along the line
    glColor3f(0.0f, 1.0f, 0.0f);
    glPointSize(8.0f);
    glBegin(GL_POINTS);
    for (int x = (int)std::round(x1); x <= (int)std::round(x2); x++) {
        float y = m * x + c;
        glVertex2i(x, (int)std::round(y));
    }
    glEnd();
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(500, 500, "Line Drawing with Pixels and Line", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Set 2D orthographic projection matching gluOrtho2D(0.0, 12.0, 0.0, 12.0)
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, 12.0, 0.0, 12.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);

    while (!glfwWindowShouldClose(window)) {
        display();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}