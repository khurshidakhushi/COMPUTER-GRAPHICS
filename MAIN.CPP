
#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdio>
#include <string>
#include <sstream>

using namespace std;

const float PI = 3.14159265f;

const int WIDTH = 1000;
const int HEIGHT = 700;

float centerX = 360.0f;
float centerY = 350.0f;

float zoom = 0.85f;
float animationSpeed = 1.0f;

bool paused = false;
bool showOrbits = true;
bool showInfo = true;
bool reflectionMode = false;
bool shearMode = false;

int selectedPlanet = 2;

// Planet information
struct Planet {
    string name;
    float orbit;
    float radius;
    float angle;
    float rotation;
    float speed;
    float colorR, colorG, colorB;
};

Planet planets[8] = {
    {"Mercury", 55, 5, 0, 0, 4.1f, 0.65f, 0.62f, 0.58f},
    {"Venus", 85, 8, 45, 0, 1.6f, 0.90f, 0.65f, 0.25f},
    {"Earth", 120, 9, 120, 0, 1.0f, 0.15f, 0.45f, 0.95f},
    {"Mars", 155, 7, 200, 0, 0.75f, 0.90f, 0.25f, 0.15f},
    {"Jupiter", 205, 17, 250, 0, 0.43f, 0.85f, 0.62f, 0.35f},
    {"Saturn", 250, 14, 300, 0, 0.32f, 0.85f, 0.75f, 0.50f},
    {"Uranus", 285, 11, 30, 0, 0.23f, 0.35f, 0.80f, 0.85f},
    {"Neptune", 320, 11, 180, 0, 0.18f, 0.20f, 0.35f, 0.90f}
};

float moonAngle = 0;

// Draw text
void drawText(float x, float y, string text,
              void *font = GLUT_BITMAP_HELVETICA_12) {
    glRasterPos2f(x, y);

    for (int i = 0; i < (int)text.length(); i++) {
        glutBitmapCharacter(font, text[i]);
    }
}

// Draw circle
void drawCircle(float radius, float r, float g, float b) {
    glColor3f(r, g, b);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);

    for (int i = 0; i <= 100; i++) {
        float angle = 2 * PI * i / 100;

        glVertex2f(radius * cos(angle),
                   radius * sin(angle));
    }

    glEnd();
}

// Draw orbit
void drawOrbit(float radius) {
    glColor3f(0.25f, 0.30f, 0.40f);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 200; i++) {
        float angle = 2 * PI * i / 200;

        glVertex2f(radius * cos(angle),
                   radius * sin(angle));
    }

    glEnd();
}

// Draw stars
void drawStars() {
    glPointSize(2);

    glBegin(GL_POINTS);

    for (int i = 0; i < 180; i++) {
        float x = fmod(i * 127.7f + 23, 730);
        float y = fmod(i * 83.3f + 51, 700);

        glColor3f(0.55f, 0.60f, 0.75f);
        glVertex2f(x, y);
    }

    glEnd();
}

// Draw Sun
void drawSun() {
    glPushMatrix();

    glTranslatef(centerX, centerY, 0);

    drawCircle(39, 0.95f, 0.45f, 0.05f);
    drawCircle(32, 1.0f, 0.75f, 0.10f);
    drawCircle(24, 1.0f, 0.90f, 0.30f);

    glPopMatrix();

    drawText(centerX - 12, centerY - 53, "SUN");
}

// Draw one planet
void drawPlanet(int index) {
    Planet &p = planets[index];

    float angle = p.angle * PI / 180.0f;

    float x = p.orbit * cos(angle);
    float y = p.orbit * sin(angle);

    glPushMatrix();

    glTranslatef(centerX + x, centerY + y, 0);

    // Reflection demonstration
    if (index == selectedPlanet && reflectionMode) {
        glScalef(-1.0f, 1.0f, 1.0f);
    }

    // Shearing demonstration
    if (index == selectedPlanet && shearMode) {
        float shearMatrix[16] = {
            1, 0.35f, 0, 0,
            0, 1,     0, 0,
            0, 0,     1, 0,
            0, 0,     0, 1
        };

        glMultMatrixf(shearMatrix);
    }

    // Planet axial rotation
    glRotatef(p.rotation, 0, 0, 1);

    // Planet body
    drawCircle(p.radius,
               p.colorR, p.colorG, p.colorB);

    // Surface detail
    glColor3f(0.85f, 0.85f, 0.85f);

    glBegin(GL_LINES);
    glVertex2f(-p.radius * 0.5f, 0);
    glVertex2f(p.radius * 0.5f, 0);
    glEnd();

    // Saturn ring
    if (index == 5) {
        glColor3f(0.85f, 0.70f, 0.45f);

        glBegin(GL_LINE_LOOP);

        for (int i = 0; i < 100; i++) {
            float a = 2 * PI * i / 100;

            glVertex2f(22 * cos(a),
                       9 * sin(a));
        }

        glEnd();
    }

    // Selected planet highlight
    if (index == selectedPlanet) {
        glColor3f(1, 1, 1);

        glBegin(GL_LINE_LOOP);

        for (int i = 0; i < 100; i++) {
            float a = 2 * PI * i / 100;

            glVertex2f((p.radius + 4) * cos(a),
                       (p.radius + 4) * sin(a));
        }

        glEnd();
    }

    glPopMatrix();

    // Planet name
    drawText(centerX + x - 15,
             centerY + y - p.radius - 13,
             p.name);
}

// Draw Moon around Earth
void drawMoon() {
    Planet &earth = planets[2];

    float earthAngle = earth.angle * PI / 180.0f;

    float ex = centerX + earth.orbit * cos(earthAngle);
    float ey = centerY + earth.orbit * sin(earthAngle);

    glPushMatrix();

    glTranslatef(ex, ey, 0);

    if (showOrbits) {
        drawOrbit(20);
    }

    float a = moonAngle * PI / 180.0f;

    glTranslatef(20 * cos(a), 20 * sin(a), 0);

    drawCircle(3.5f, 0.80f, 0.80f, 0.85f);

    glPopMatrix();
}

// Draw solar system
void drawSolarSystem() {
    glPushMatrix();

    glTranslatef(centerX, centerY, 0);
    glScalef(zoom, zoom, 1);
    glTranslatef(-centerX, -centerY, 0);

    if (showOrbits) {
        for (int i = 0; i < 8; i++) {
            drawOrbit(planets[i].orbit);
        }
    }

    drawSun();

    for (int i = 0; i < 8; i++) {
        drawPlanet(i);
    }

    drawMoon();

    glPopMatrix();
}

// Draw button
void drawButton(float x, float y,
                string label, bool active = false) {

    if (active) {
        glColor3f(0.15f, 0.50f, 0.75f);
    } else {
        glColor3f(0.16f, 0.19f, 0.27f);
    }

    glBegin(GL_QUADS);

    glVertex2f(x, y);
    glVertex2f(x + 200, y);
    glVertex2f(x + 200, y + 34);
    glVertex2f(x, y + 34);

    glEnd();

    glColor3f(1, 1, 1);

    drawText(x + 12, y + 12, label);
}

// Control panel
void drawPanel() {

    glColor3f(0.07f, 0.09f, 0.15f);

    glBegin(GL_QUADS);

    glVertex2f(750, 0);
    glVertex2f(1000, 0);
    glVertex2f(1000, 700);
    glVertex2f(750, 700);

    glEnd();

    glColor3f(0.3f, 0.7f, 1.0f);

    drawText(775, 660, "SOLAR SYSTEM",
             GLUT_BITMAP_HELVETICA_18);

    drawText(775, 635, "SIMULATION");

    drawText(775, 595, "CONTROL PANEL");

    drawButton(770, 535,
               paused ? "RESUME" : "PAUSE", paused);

    drawButton(770, 490, "RESET");

    drawButton(770, 445, "SPEED UP");

    drawButton(770, 400, "SPEED DOWN");

    drawButton(770, 355, "ZOOM IN");

    drawButton(770, 310, "ZOOM OUT");

    drawButton(770, 265, "TOGGLE ORBITS", showOrbits);

    drawButton(770, 220, "TOGGLE INFORMATION", showInfo);

    drawButton(770, 175, "REFLECTION", reflectionMode);

    drawButton(770, 130, "SHEARING", shearMode);

    // Speed information
    glColor3f(1, 1, 1);

    char buffer[100];

    sprintf(buffer, "Speed: %.2fx", animationSpeed);

    drawText(775, 95, buffer);

    sprintf(buffer, "Zoom: %.2fx", zoom);

    drawText(775, 75, buffer);

    drawText(775, 40, "Keys: 1-8 Select Planet");

    // Selected planet information
    if (showInfo) {

        drawText(775, 580, "SELECTED PLANET:");

        drawText(775, 555,
                 planets[selectedPlanet].name);
    }
}

// Main display
void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();

    drawStars();

    drawSolarSystem();

    drawPanel();

    glutSwapBuffers();
}

// Animation update
void update(int value) {

    if (!paused) {

        for (int i = 0; i < 8; i++) {

            planets[i].angle +=
                planets[i].speed * animationSpeed * 0.15f;

            planets[i].rotation +=
                (1.0f + i * 0.2f) * animationSpeed;

            if (planets[i].angle >= 360) {
                planets[i].angle -= 360;
            }

            if (planets[i].rotation >= 360) {
                planets[i].rotation -= 360;
            }
        }

        moonAngle += 2.5f * animationSpeed;

        if (moonAngle >= 360) {
            moonAngle -= 360;
        }
    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

// Reset simulation
void resetSimulation() {

    for (int i = 0; i < 8; i++) {
        planets[i].angle = 0;
        planets[i].rotation = 0;
    }

    moonAngle = 0;
    zoom = 0.85f;
    animationSpeed = 1.0f;

    paused = false;
    showOrbits = true;
    showInfo = true;

    reflectionMode = false;
    shearMode = false;

    selectedPlanet = 2;
}

// Keyboard controls
void keyboard(unsigned char key, int x, int y) {

    switch (key) {

        case 27:
            exit(0);
            break;

        case ' ':
            paused = !paused;
            break;

        case '+':
        case '=':
            animationSpeed += 0.2f;
            if (animationSpeed > 5.0f)
                animationSpeed = 5.0f;
            break;

        case '-':
        case '_':
            animationSpeed -= 0.2f;
            if (animationSpeed < 0.1f)
                animationSpeed = 0.1f;
            break;

        case 'w':
        case 'W':
            zoom += 0.05f;
            if (zoom > 1.5f) zoom = 1.5f;
            break;

        case 's':
        case 'S':
            shearMode = !shearMode;
            break;

        case 'f':
        case 'F':
            reflectionMode = !reflectionMode;
            break;

        case 'o':
        case 'O':
            showOrbits = !showOrbits;
            break;

        case 'i':
        case 'I':
            showInfo = !showInfo;
            break;

        case 'r':
        case 'R':
            resetSimulation();
            break;

        case '1': selectedPlanet = 0; break;
        case '2': selectedPlanet = 1; break;
        case '3': selectedPlanet = 2; break;
        case '4': selectedPlanet = 3; break;
        case '5': selectedPlanet = 4; break;
        case '6': selectedPlanet = 5; break;
        case '7': selectedPlanet = 6; break;
        case '8': selectedPlanet = 7; break;
    }

    glutPostRedisplay();
}

// Special keyboard
void specialKeys(int key, int x, int y) {

    if (key == GLUT_KEY_UP) {
        zoom += 0.05f;
        if (zoom > 1.5f) zoom = 1.5f;
    }

    if (key == GLUT_KEY_DOWN) {
        zoom -= 0.05f;
        if (zoom < 0.4f) zoom = 0.4f;
    }

    glutPostRedisplay();
}

// Mouse control panel
void mouse(int button, int state, int x, int y) {

    if (button != GLUT_LEFT_BUTTON ||
        state != GLUT_DOWN) {
        return;
    }

    int worldY = HEIGHT - y;

    if (x < 770 || x > 970) return;

    if (worldY >= 535 && worldY <= 569) {
        paused = !paused;
    }

    else if (worldY >= 490 && worldY <= 524) {
        resetSimulation();
    }

    else if (worldY >= 445 && worldY <= 479) {
        animationSpeed += 0.2f;
        if (animationSpeed > 5.0f)
            animationSpeed = 5.0f;
    }

    else if (worldY >= 400 && worldY <= 434) {
        animationSpeed -= 0.2f;
        if (animationSpeed < 0.1f)
            animationSpeed = 0.1f;
    }

    else if (worldY >= 355 && worldY <= 389) {
        zoom += 0.05f;
        if (zoom > 1.5f) zoom = 1.5f;
    }

    else if (worldY >= 310 && worldY <= 344) {
        zoom -= 0.05f;
        if (zoom < 0.4f) zoom = 0.4f;
    }

    else if (worldY >= 265 && worldY <= 299) {
        showOrbits = !showOrbits;
    }

    else if (worldY >= 220 && worldY <= 254) {
        showInfo = !showInfo;
    }

    else if (worldY >= 175 && worldY <= 209) {
        reflectionMode = !reflectionMode;
        shearMode = false;
    }

    else if (worldY >= 130 && worldY <= 164) {
        shearMode = !shearMode;
        reflectionMode = false;
    }

    glutPostRedisplay();
}

// Initialize OpenGL
void init() {

    glClearColor(0.015f, 0.02f, 0.07f, 1.0f);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(0, WIDTH, 0, HEIGHT);

    glMatrixMode(GL_MODELVIEW);

    glLoadIdentity();
}

// Main function
int main(int argc, char** argv) {

    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB
    );

    glutInitWindowSize(WIDTH, HEIGHT);

    glutInitWindowPosition(100, 50);

    glutCreateWindow(
        "2D Solar System Simulation - Computer Graphics"
    );

    init();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    glutSpecialFunc(specialKeys);

    glutMouseFunc(mouse);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
