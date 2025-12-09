#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include "../EcgScreen.h"
#include "../Header/Util.h"
#include "../Arrow.h"
#include "../Clock.h"
#include "../Battery.h"

enum ScreenID {
    SCREEN_TIME = 0,
    SCREEN_HEART = 1,
    SCREEN_BATTERY = 2
};

ScreenID currentScreen = SCREEN_TIME;

int winW;
int winH;

//mouse position
double mouseX, mouseY;

//arrows
Arrow* leftArrow;
Arrow* rightArrow;

//callback for mouse button click
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "Kostur", monitor, NULL);
    if (window == NULL) return endProgram("Prozor nije uspeo da se kreira.");
    glfwMakeContextCurrent(window);

    if (glewInit() != GLEW_OK) return endProgram("GLEW nije uspeo da se inicijalizuje.");

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glClearColor(0.2f, 0.8f, 0.6f, 1.0f);

    winW = mode->width;
    winH = mode->height;

    glfwSetMouseButtonCallback(window, mouse_button_callback);

    unsigned int shader = createShader("basic.vert", "basic.frag");

    //arrows
    leftArrow = new Arrow("Resources/arrow_left.png", Vec2(-0.9f, 0.0f), Vec2(0.18f, 0.25f), false);
    rightArrow = new Arrow("Resources/arrow_right.png", Vec2(0.9f, 0.0f), Vec2(0.18f, 0.25f), true);

    //clock
    Clock clock = Clock();

    //ecg
    unsigned int ecgShader = createShader("ecg.vert", "basic.frag");
    unsigned int warningShader = createShader("basic.vert", "battery_outline.frag");
    unsigned int ecgTexture = loadImageToTexture("Resources/ecg_wave.jpg");

    ECGScreen ecgScreen(
        "Resources/ecg_wave.jpg",
        shader,
        ecgShader,
        shader,
        Vec2(0.0f, -0.1f),
        Vec2(1.6f, 0.6f)
    );


    //battery
    unsigned int batteryShader1 = createShader("battery.vert", "battery.frag");
    unsigned int batteryShader2 = createShader("battery_outline.vert", "battery_outline.frag");
    Battery battery(Vec2(0.08f, 0.0f), Vec2(0.5f, 0.25f));

    GLFWcursor* heartCursor = loadImageToCursor("Resources/heart.png");
    if (heartCursor)
    {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        glfwSetCursor(window, heartCursor);
    }

    //my name
    unsigned int nameTexture = loadImageToTexture("Resources/my_name.png");

    float nameVertices[] = {
        -0.5f, -0.5f, 0.0f, 0.0f,
         0.5f, -0.5f, 1.0f, 0.0f,
         0.5f,  0.5f, 1.0f, 1.0f,
        -0.5f, -0.5f, 0.0f, 0.0f,
         0.5f,  0.5f, 1.0f, 1.0f,
        -0.5f,  0.5f, 0.0f, 1.0f
    };

    unsigned int nameVAO, nameVBO;
    glGenVertexArrays(1, &nameVAO);
    glGenBuffers(1, &nameVBO);
    glBindVertexArray(nameVAO);
    glBindBuffer(GL_ARRAY_BUFFER, nameVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(nameVertices), nameVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
    unsigned int nameShader = createShader("basic.vert", "name.frag");


    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        //exit
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        //getting time
        double now = glfwGetTime();
        float delta = (float)(now - lastTime);
        lastTime = now;

        //clock update
        clock.update();

        //ecg update
        bool running = glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS;
        ecgScreen.update(delta, running);

        //battery update
        battery.update(now);


        //what to draw based on what screen we are on
        if (currentScreen == SCREEN_TIME)
        {
            glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            rightArrow->draw(shader);
            clock.draw(shader);
        }
        else if (currentScreen == SCREEN_HEART)
        {
            glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            leftArrow->draw(shader);
            rightArrow->draw(shader);
            ecgScreen.draw();
        }
        else if (currentScreen == SCREEN_BATTERY)
        {
            glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            leftArrow->draw(shader);
            battery.draw(batteryShader1, batteryShader2, shader);
        }


        glUseProgram(nameShader);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, nameTexture);
        glUniform1i(glGetUniformLocation(nameShader, "uTexture"), 0);
        glUniform1f(glGetUniformLocation(nameShader, "uAlpha"), 0.5f);
        glUniform2f(glGetUniformLocation(nameShader, "uPos"), 0.8f, -0.9f);
        glUniform2f(glGetUniformLocation(nameShader, "uSize"), 0.3f, 0.3f);

        glBindVertexArray(nameVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);



        glfwSwapBuffers(window);
        glfwPollEvents();
        glfwGetCursorPos(window, &mouseX, &mouseY);
    }

    if (heartCursor)
        glfwDestroyCursor(heartCursor);
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}


void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        if (rightArrow->isClicked(mouseX, mouseY, winW, winH))
        {
            if (currentScreen == SCREEN_TIME) currentScreen = SCREEN_HEART;
            else if (currentScreen == SCREEN_HEART) currentScreen = SCREEN_BATTERY;
        }

        if (leftArrow->isClicked(mouseX, mouseY, winW, winH))
        {
            if (currentScreen == SCREEN_BATTERY) currentScreen = SCREEN_HEART;
            else if (currentScreen == SCREEN_HEART) currentScreen = SCREEN_TIME;
        }
    }
}