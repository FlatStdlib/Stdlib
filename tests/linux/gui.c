/* GLFW test w/ FSL, in preparation of fsl-gui-lib */
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <fsl.h>
#include <GLFW/glfw3.h>
#include <GL/gl.h>
#include <math.h>

unsigned char *font_buffer;
stbtt_fontinfo font;

void load_font(const string path)
{
    FILE *f = fopen(path, "rb");

    if(!f)
    {
        printf("Failed to open font: %s\n", path);
        return;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);

    if(size <= 0)
    {
        printf("Invalid font file size\n");
        fclose(f);
        return;
    }

    font_buffer = malloc(size);

    if(!font_buffer)
    {
        printf("Font allocation failed\n");
        fclose(f);
        return;
    }

    size_t read = fread(font_buffer, 1, size, f);
    fclose(f);

    stbtt_InitFont(&font, font_buffer, 0);
}

#define FIRST_CHAR 32
#define CHAR_COUNT  96

unsigned char bitmap[512 * 512];

GLuint font_texture;

stbtt_bakedchar chars[CHAR_COUNT];
void create_font()
{
    stbtt_BakeFontBitmap(
        font_buffer, 0,
        24.0f,
        bitmap, 512, 512,
        FIRST_CHAR, CHAR_COUNT,
        chars
    );

    glGenTextures(1, &font_texture);
    glBindTexture(GL_TEXTURE_2D, font_texture);

    glTexImage2D(
        GL_TEXTURE_2D, 0, GL_ALPHA,
        512, 512, 0,
        GL_ALPHA, GL_UNSIGNED_BYTE, bitmap
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void gui_draw_text(const char *text, float x, float y)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, font_texture);

    glColor3f(1, 1, 1);

    glBegin(GL_QUADS);

    while(*text)
    {
        if(*text >= FIRST_CHAR && *text < FIRST_CHAR + CHAR_COUNT)
        {
            stbtt_aligned_quad q;

            stbtt_GetBakedQuad(
                chars, 512, 512,
                *text - FIRST_CHAR,
                &x, &y, &q, 1
            );

            glTexCoord2f(q.s0, q.t0);
            glVertex2f(q.x0, q.y0);

            glTexCoord2f(q.s1, q.t0);
            glVertex2f(q.x1, q.y0);

            glTexCoord2f(q.s1, q.t1);
            glVertex2f(q.x1, q.y1);

            glTexCoord2f(q.s0, q.t1);
            glVertex2f(q.x0, q.y1);
        }

        text++;
    }

    glEnd();

    glDisable(GL_TEXTURE_2D);
}

typedef GLFWwindow *gui_window;

void ClearColor(u32 color)
{
    float r = ((color >> 16) & 0xFF) / 255.0f;
    float g = ((color >>  8) & 0xFF) / 255.0f;
    float b = ( color        & 0xFF) / 255.0f;

    glClearColor(r, g, b, 1.0f);
}

typedef u32 rgb_t;

typedef enum
{
    fsl_null = 0,
    fsl_btn,
    fsl_textbox
} control_t;

typedef struct { int x, y; } _pos;

typedef _pos sz_t;
typedef _pos location_t;

typedef struct
{
    location_t  location;
    sz_t        size;
    rgb_t       background;

    int sig;
    string buffer;
} _button;

typedef _button btn;
typedef _button *btn_t;

btn create_btn(sz_t size, location_t position, rgb_t bg, int r)
{
    btn b;
    memzero(&b, sizeof(btn));

    b.location = position;
    b.size = size;
    b.background = bg;
    b.sig = 0;
    b.buffer = allocate(0, 1024);

    glColor3ub(
        (b.background >> 16) & 0xFF,
        (b.background >>  8) & 0xFF,
        b.background & 0xFF
    );

    int x = position.x;
    int y = position.y;
    if(r > 0)
    {
        if(r > b.size.x / 2) r = b.size.x / 2;
        if(r > b.size.y / 2) r = b.size.y / 2;

        const int segments = 12;

        float cx[] = { x+b.size.x-r, x+b.size.x-r, x+r,   x+r };
        float cy[] = { y+r,   y+b.size.y-r, y+b.size.y-r, y+r };
        float start[] = { -90, 0, 90, 180 };

        for(int corner = 0; corner < 4; corner++)
        {
            glBegin(GL_TRIANGLE_FAN);

                glVertex2f(cx[corner], cy[corner]);

                for(int i = 0; i <= segments; i++)
                {
                    float angle = (start[corner] + (90.0f * i / segments))
                                  * 3.14159265f / 180.0f;

                    glVertex2f(
                        cx[corner] + cosf(angle) * r,
                        cy[corner] + sinf(angle) * r
                    );
                }

            glEnd();
        }

        glBegin(GL_QUADS);
            glVertex2i(x+r, y);
            glVertex2i(x+b.size.x-r, y);
            glVertex2i(x+b.size.x-r, y+b.size.y);
            glVertex2i(x+r, y+b.size.y);

            glVertex2i(x, y+r);
            glVertex2i(x+b.size.x, y+r);
            glVertex2i(x+b.size.x, y+b.size.y-r);
            glVertex2i(x, y+b.size.y-r);
        glEnd();
    } else {
        glBegin(GL_QUADS);
            glVertex2i(position.x, position.y);
            glVertex2i(position.x + size.x, position.y);
            glVertex2i(position.x + size.x, position.y + size.y);
            glVertex2i(position.x, position.y + size.y);
        glEnd();
    }
    
    return b;
}

typedef struct 
{
    gui_window  window;
    rgb_t       background;
    sz_t        size;
    location_t  location;
} _guiapp;

typedef _guiapp *gui_t;
typedef _guiapp App;

gui_t init_gui(int w, int h, const string title, u32 bg)
{
    App a;
    memzero(&a, sizeof(_guiapp));
    if(!glfwInit())
        return NULL;

    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
    a.window = glfwCreateWindow(w, h, title, NULL, NULL);
    if(!a.window)
        return NULL;

    glfwMakeContextCurrent(a.window);
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, w, h, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    a.size.x = w;
    a.size.y = h;
    a.background = bg;

    load_font("arial.ttf");
    create_font();

    return to_heap(&a, sizeof(_guiapp));;
}

void run_gui(gui_t app, void (*update)())
{
    while(!glfwWindowShouldClose(app->window))
    {
        update(app);

        glfwSwapBuffers(app->window);
        glfwPollEvents();
    }
}

void close_gui(gui_t app)
{
    glfwDestroyWindow(app->window);
    glfwTerminate();
    _pfree(app);
}

// GUI Lib Above

int KEYBIND_COOLDOWN = 0;
int CLICK_COOLDOWN = 0;

void update_window(gui_t app)
{
    ClearColor(app->background);
    glClear(GL_COLOR_BUFFER_BIT);

    double x, y;
    glfwGetCursorPos(app->window, &x, &y);

    u64 xx = (u64)x, yy = (u64)y;
    // _printf("Current Pos: %d:%d\n", &xx, &yy);

    btn b = create_btn((sz_t){app->size.x - 20, 30}, (location_t){10, 50}, 0x00505050, 0);
    create_btn((sz_t){b.size.x, 5}, (location_t){b.location.x, b.location.y}, 0x00FF0000, 3);
    create_btn((sz_t){5, b.size.y}, (location_t){b.location.x, b.location.y}, 0x00FF0000, 3);
    create_btn((sz_t){5, b.size.y}, (location_t){b.location.x + b.size.x - 5, b.location.y}, 0x00FF0000, 3);
    create_btn((sz_t){b.size.x, 5}, (location_t){b.location.x, b.location.y + b.size.y - 2}, 0x00FF0000, 3);
    gui_draw_text("USERNAME", 20, b.location.y + 25);

    btn box = create_btn((sz_t){b.size.x, b.size.y}, (location_t){b.location.x, b.location.y + b.size.y + 10}, 0x00505050, 0);
    create_btn((sz_t){b.size.x, 5}, (location_t){box.location.x, box.location.y}, 0x00FF0000, 3);
    create_btn((sz_t){5, b.size.y}, (location_t){box.location.x, box.location.y}, 0x00FF0000, 3);
    create_btn((sz_t){5, b.size.y}, (location_t){box.location.x + box.size.x - 5, box.location.y}, 0x00FF0000, 3);
    create_btn((sz_t){b.size.x, 5}, (location_t){box.location.x, box.location.y + box.size.y - 2}, 0x00FF0000, 3);
    gui_draw_text("PASSWORD", 20, box.location.y + 25);

    btn gay = create_btn((sz_t){b.size.x - 50, b.size.y}, (location_t){b.location.x + 20, box.location.y + box.size.y + 10}, 0x00505050, 8);
    gui_draw_text("LOGIN", 120, gay.location.y + 23);

    if(!CLICK_COOLDOWN && xx > b.location.x && xx < b.location.x + b.size.x && yy > b.location.y && yy < b.location.y + b.size.y)
        println("Hovering Username");

    if(!CLICK_COOLDOWN && xx > box.location.x && xx < box.location.x + box.size.x && yy > box.location.y && yy < box.location.y + box.size.y)
        println("Hovering Password");

    if(!CLICK_COOLDOWN && xx > gay.location.x && xx < gay.location.x + gay.size.x && yy > gay.location.y && yy < gay.location.y + gay.size.y)
        println("Hovering Login btn");

    if(KEYBIND_COOLDOWN >= 20)
        KEYBIND_COOLDOWN = 0;

    if(!KEYBIND_COOLDOWN && glfwGetKey(app->window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS && glfwGetKey(app->window, GLFW_KEY_S) == GLFW_PRESS)
        println("CTRL + S");
        KEYBIND_COOLDOWN++;

    _usleep(40000);
}

int main()
{
    init_mem();
    gui_t a = init_gui(300, 200, "My App | Some Login Bs", 0x00171717);
    if(!a)
        return 1;

    run_gui(a, update_window);

    close_gui(a);
    return 0;
}