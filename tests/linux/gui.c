/* GLFW test w/ FSL, in preparation of fsl-gui-lib */
#include <fsl.h>
#include <GLFW/glfw3.h>
#include <GL/gl.h>

typedef struct { int x, y; } _pos;

typedef _pos sz_t;
typedef _pos location_t;

typedef GLFWwindow *gui_window;

typedef struct 
{
    gui_window  window;
    u32         background;
    sz_t        size;
} _guiapp;

typedef _guiapp *gui_t;
typedef _guiapp App;

gui_t init_gui(int w, int h, string title)
{
    App a;
    memzero(&a, sizeof(App));
    if(!glfwInit())
        return NULL;

    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
    a.window = glfwCreateWindow(w, h, title, NULL, NULL);
    if(!a.window)
        return NULL;

    glfwMakeContextCurrent(a.window);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, w, h, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    return to_heap(&a, sizeof(_guiapp));;
}

void run_gui(gui_t app, void (*update)())
{
    while(!glfwWindowShouldClose(app->window))
    {
        update();

        glfwSwapBuffers(app->window);
        glfwPollEvents();
    }
}

void close_gui(gui_t app)
{
    glfwDestroyWindow(app->window);
    glfwTerminate();
}

// GUI Lib Above

void ClearColor(u32 color)
{
    float r = ((color >> 16) & 0xFF) / 255.0f;
    float g = ((color >>  8) & 0xFF) / 255.0f;
    float b = ( color        & 0xFF) / 255.0f;

    glClearColor(r, g, b, 1.0f);
}

void update_window()
{
    ClearColor(0x00353535);
    glClear(GL_COLOR_BUFFER_BIT);
}

int main()
{
    init_mem();
    gui_t a = init_gui(800, 500, "Hi");
    if(!a)
        return 1;

    run_gui(a, update_window);

    close_gui(a);
    return 0;
}