#include <bits/stdc++.h>
using namespace std;
#include <GL/glut.h>


// window size
const int WIDTH = 500;
const int HEIGHT = 500;

// clock radius
const float R = 0.6f;

// convert degrees to radians
inline float toRad(float deg)
{
    return deg * M_PI / 180.0f;
}

// draw a circle (clock face)
void drawCircle(float radius)
{
    glColor3f(1, 1, 1);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; ++i)
    {
        float theta = toRad(i);
        glVertex2f(radius * cos(theta), radius * sin(theta));
    }
    glEnd();
}

// draw the hour and minute tick marks
void drawMarkers()
{
    for (int i = 0; i < 60; ++i)
    {
        float angle = toRad(i * 6.0f);
        float xOuter = R * cos(angle);
        float yOuter = R * sin(angle);
        float len = (i % 5 == 0) ? 0.1f : 0.05f; // longer for hours

        float xInner = (R - len) * cos(angle);
        float yInner = (R - len) * sin(angle);

        glLineWidth((i % 5 == 0) ? 3.0f : 1.5f);
        glBegin(GL_LINES);
        glVertex2f(xInner, yInner);
        glVertex2f(xOuter, yOuter);
        glEnd();
    }
}

// draw a hand: length [0..1], width, angle in degrees, color
void drawHand(float length, float width, float angleDeg, float r, float g, float b)
{
    float angle = toRad(angleDeg);
    glLineWidth(width);
    glColor3f(r, g, b);
    float posX=length * cos(angle),posY=length * sin(angle);
    glBegin(GL_LINES);
    glVertex2f(0, 0);
    glVertex2f(posX, posY);
    glEnd();
    
    glColor3f(r, g, b);
    double quadPosX = R*cos(angle);
    double quadPosY = R*sin(angle);
    float increment = 0.02f;
    glBegin(GL_QUADS);
        glVertex2f(quadPosX-increment, increment+quadPosY);
        glVertex2f(quadPosX+increment, increment+quadPosY);
        glVertex2f(quadPosX + increment, -increment+quadPosY);
        glVertex2f(quadPosX -increment, -increment+quadPosY);
    glEnd();
}
void getTime(float &h, float &m, float &s)
{
    using namespace std::chrono;

    // 1) now with microsecond precision
    auto now    = system_clock::now();
    auto now_us = time_point_cast<microseconds>(now);
    auto epoch  = now_us.time_since_epoch();
    auto secs   = duration_cast<seconds>(epoch);
    auto micros = duration_cast<microseconds>(epoch - secs).count();

    // 2) broken‐down UTC time
    time_t tt = system_clock::to_time_t(now);
    std::tm tm_utc;
    #if defined(_WIN32) || defined(_WIN64)
        gmtime_s(&tm_utc, &tt);
    #else
        gmtime_r(&tt, &tm_utc);
    #endif

    // 3) apply Bangladesh offset (UTC+6)
    tm_utc.tm_hour = (tm_utc.tm_hour + 6) % 24;

    // 4) convert to 12-hour clock
    int raw_h = tm_utc.tm_hour;
    int hour12 = raw_h % 12;
    if (hour12 == 0) hour12 = 12;

    // 5) store into floats (s includes fractional micros)
    h = static_cast<float>(hour12);
    m = static_cast<float>(tm_utc.tm_min);
    s = static_cast<float>(tm_utc.tm_sec) + micros / 1'000'000.0f;
}

// display callback
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // draw clock face
    drawCircle(R);

    // draw markers
    drawMarkers();

    float h, m, s;
    getTime(h, m, s);
    // angles from 12 o'clock, clockwise, but OpenGL y+ is up so subtract 90°
    float secAngle = 90.0f - s * 6.0f;
    float minAngle = 90.0f - (m * 6.0f + s * 0.1f);
    float hourAngle = 90.0f - (h * 30.0f + m * 0.5f + 0.0083f * s);

    // draw hour hand (short, thick)
    drawHand(0.5f * R, 5.0f, hourAngle, 1.0f, 1.0f, 1.0f);

    // draw minute hand (longer, medium)
    drawHand(0.65f * R, 3.0f, minAngle, 1.0f, 1.0f, 1.0f);

    // draw second hand (thin, red)
    drawHand(0.75f * R, 1.50f, secAngle, 1.0f, 0.0f, 0.0f);

    glutSwapBuffers();
}

// timer callback: redraw every 1000ms
void timer(int)
{
    glutPostRedisplay();
    glutTimerFunc(10, timer, 0);
}

// reshape callback: maintain square viewport
void reshape(int w, int h)
{
    int size = min(w, h);
    glViewport((w - size) / 2, (h - size) / 2, size, size);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // coordinate system from -1 to +1 in both axes
    gluOrtho2D(-1, 1, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    // double buffering, RGB
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Real-Time Analog Clock");

    glClearColor(0, 0, 0, 0); // black backruond

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}
