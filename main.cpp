// Lab01 - Bresenham line drawing algorithm + Midpoint circle drawing algorithm

#include <GLFW/glfw3.h>

#ifdef __APPLE__
#include <OpenGL/gl.h>
#else
#include <GL/gl.h>
#endif

#include <algorithm>
#include <cstdlib>

const int WIDTH  = 600;
const int HEIGHT = 450;

// Every plotted pixel goes through here. Called between glBegin/glEnd.
void setPixel(int x, int y)
{
    glVertex2i(x, y);
}

// ---------------------------------------------------------------------------
// Bresenham's line drawing algorithm
//   p0 = 2*dy - dx
//   p < 0  : plot (x+1, y),     p += 2*dy
//   p >= 0 : plot (x+1, y+-1),  p += 2*(dy - dx)
// ---------------------------------------------------------------------------
void bresenhamLine(int x0, int y0, int x1, int y1)
{
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    // Mirror about y = x so x is always the fast axis, then force left-to-right.
    // These two swaps are what make the algorithm work in all 8 octants.
    bool steep = dy > dx;
    if (steep) { std::swap(x0, y0); std::swap(x1, y1); std::swap(dx, dy); }
    if (x0 > x1) { std::swap(x0, x1); std::swap(y0, y1); }

    int ystep = (y1 > y0) ? 1 : -1;
    int p = 2 * dy - dx;
    int y = y0;

    for (int x = x0; x <= x1; x++)
    {
        if (steep) setPixel(y, x);   // undo the mirror
        else       setPixel(x, y);

        if (p >= 0) { y += ystep; p += 2 * (dy - dx); }
        else        {             p += 2 * dy;        }
    }
}

// ---------------------------------------------------------------------------
// Midpoint circle drawing algorithm
//   p0 = 1 - r
//   p < 0  : plot (x+1, y),     p += 2*x + 1
//   p >= 0 : plot (x+1, y-1),   p += 2*(x - y) + 1
// ---------------------------------------------------------------------------
void plot8(int xc, int yc, int x, int y)
{
    setPixel(xc + x, yc + y);
    setPixel(xc - x, yc + y);
    setPixel(xc + x, yc - y);
    setPixel(xc - x, yc - y);
    setPixel(xc + y, yc + x);
    setPixel(xc - y, yc + x);
    setPixel(xc + y, yc - x);
    setPixel(xc - y, yc - x);
}

void midpointCircle(int xc, int yc, int r)
{
    int x = 0;
    int y = r;
    int p = 1 - r;

    plot8(xc, yc, x, y);

    while (x < y)
    {
        x++;
        if (p < 0) { p += 2 * x + 1; }
        else       { y--; p += 2 * (x - y) + 1; }

        plot8(xc, yc, x, y);
    }
}

// ---------------------------------------------------------------------------

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_POINTS);

    bresenhamLine(50, 230, 240, 370);    // left line
    bresenhamLine(360, 370, 550, 230);   // right line
    midpointCircle(300, 120, 80);        // circle in between

    glEnd();
}

int main()
{
    if (!glfwInit()) return 1;

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT,
                                          "Lab01 - Bresenham Line & Circle",
                                          NULL, NULL);
    if (!window) { glfwTerminate(); return 1; }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glClearColor(0.05f, 0.05f, 0.05f, 1.0f);

    // Map OpenGL coordinates 1:1 to window pixels, origin at bottom-left.
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, WIDTH, 0, HEIGHT, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    while (!glfwWindowShouldClose(window))
    {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);

        int fbw, fbh;
        glfwGetFramebufferSize(window, &fbw, &fbh);
        glViewport(0, 0, fbw, fbh);

        display();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
