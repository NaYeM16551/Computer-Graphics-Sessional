#define _USE_MATH_DEFINES
#include <bits/stdc++.h>
#include <GL/glut.h>
using namespace std;

// ——— Simulation globals ——————————————————————————————
const float dt = 0.016f;
const float gravity = -9.8f;
const float restitution = 0.8f;
const float ballRadius = 1.0f;
const float cubeHalf = 9.0f;
const float cubeHeight = 12.0f;

float initialSpeed = 15.0f;
bool simOn = false;
bool showArrow = false;

// Ball state
float ballPos[3], ballVel[3];
float ballRotAngle = 0.0f;
float ballRotAxis[3] = {0, 1, 0};
float camX = 0.0f;
float camY = -5.0f;
float camZ = -40.0f;
float yaw = 30.0f, pitch = 15.0f, roll = -0.0f; // pitch x,yaw y and roll z

const float MOVE_STEP = 0.3f;
const float ANGLE_STEP = 2.0f;

// ——— Forward declarations —————————————————————————————————
void resetBall();
void initGL();
void updateCamera();
void getDir(float &fx, float &fy, float &fz, float &rx, float &ry, float &rz);
void specialKeys(int key, int x, int y);
void keyboard(unsigned char key, int x, int y);
void drawFloor();
void drawWalls();
void drawBall();
void drawArrow();
void updatePhysics();
void timerFunc(int);
void display();
void reshape(int w, int h);

// ... [resetBall, initGL, updateCamera, getDir unchanged] ...
void resetBall()
{
  ballPos[0] = (rand() / float(RAND_MAX) * 2.0f - 1.0f) * (cubeHalf - ballRadius);
  ballPos[2] = (rand() / float(RAND_MAX) * 2.0f - 1.0f) * (cubeHalf - ballRadius);
  ballPos[1] = ballRadius; // Place the ball on the floor

  // random upward launch direction
  float θ = rand() / float(RAND_MAX) * 2.0f * M_PI;
  float φ = M_PI / 4.0f + rand() / float(RAND_MAX) * M_PI / 4.0f;
  float vx = cosf(θ) * cosf(φ),
        vz = sinf(θ) * cosf(φ),
        vy = sinf(φ);
  float len = sqrtf(vx * vx + vy * vy + vz * vz);
  ballVel[0] = vx / len * initialSpeed;
  ballVel[1] = vy / len * initialSpeed;
  ballVel[2] = vz / len * initialSpeed;
  ballRotAngle = 0.0f;
}

// ——— One‐time init ———————————————————————————————————————
void initGL()
{
  srand((unsigned)time(NULL));
  resetBall();
  glEnable(GL_DEPTH_TEST);                            // Turn on depth testing
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Clear both color and depth buffers

  glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
}

// pitch x,yaw y and roll z

// ——— Camera transform —————————————————————————————————————
void updateCamera()
{

  // 🎥 Apply camera transformation
  glLoadIdentity();
  glTranslatef(camX, camY, camZ);
  // yaw--;
  glRotatef(roll, 0, 0, 1);
  glRotatef(pitch, 1.0f, 0.0f, 0.0f);
  glRotatef(yaw, 0, 1, 0);
}
void specialKeys(int key, int x, int y)
{
  switch (key)
  {
  case GLUT_KEY_UP: // Move forward
    camZ += 0.1;
    break;
  case GLUT_KEY_DOWN: // Move backward
    camZ -= 0.1;
    break;
  case GLUT_KEY_LEFT: // Move left
    camX -= 0.1;
    break;
  case GLUT_KEY_RIGHT: // Move right
    camX += 0.1;
    break;
  case GLUT_KEY_PAGE_UP: // Move up
    camY += 0.1;
    break;
  case GLUT_KEY_PAGE_DOWN: // Move down
    camY -= 0.1;
    break;
  }
  glutPostRedisplay();
}

// ——— Keyboard: camera & sim controls ————————————————————————————
void keyboard(unsigned char key, int x, int y)
{
  float ANGLE_STEP = .50f;
  switch (key)
  {
  // camera rotate
  case '1':
    yaw -= ANGLE_STEP;
    camX += 0.15f;
    break;
  case '2':
    yaw += ANGLE_STEP;
    camX -= 0.15f;
    break;
  case '3':
    pitch -= 0.30f;
    camY -= 0.15f;
    break;
  case '4':
    pitch += 0.30f;
    camY += 0.15f;
    break;
  case '5':
    roll += ANGLE_STEP;
    break;
  case '6':
    roll -= ANGLE_STEP;
    break;
  case 'w':
    camZ -= MOVE_STEP;
    pitch += .20f;
    break;
  case 's':
    camZ += MOVE_STEP;
    if (camZ < -25.90)
      pitch -= .20f;
    else
      pitch -= .80f;
    break;
  // case 'y':
  //   yaw += ANGLE_STEP;
  //   break;
  //   case 'Y':
  //   yaw -= ANGLE_STEP;
  //   break;  
  // case 'x':
  //   pitch += ANGLE_STEP;
  //   break;
  // case 'X':
  //   pitch -= ANGLE_STEP;
  //   break;

  case 'c':
  camX=0.00f;
  camY=-3.1f;
  camZ=-17.2f;
  yaw=45.00f;
  pitch=33.2f;
  roll=-0.00f;
  break;

  // sim
  case ' ':
    cout << "camX: " << camX << endl;
    cout << "camZ: " << camZ << endl;
    cout << "camY: " << camY << endl;
    cout << "yaw: " << yaw << endl;
    cout << "pitch: " << pitch << endl;
    cout << "roll: " << roll << endl;
    simOn = !simOn;
    break;
  case 'r':
  case 'R':
    resetBall();
    simOn = false;
    break;
  case '+':
    if (!simOn)
      initialSpeed += 1.0f;
    break;
  case '-':
    if (!simOn && initialSpeed > 1.0f)
      initialSpeed -= 1.0f;
    break;
  case 'v':
  case 'V':
    showArrow = !showArrow;
    break;
  case 27:
    exit(0);
  }
  

  glutPostRedisplay();
}


// ——— Draw checkered floor at y=0 —————————————————————————————
void drawFloor()
{
  for (int i = -cubeHalf; i < cubeHalf; ++i)
  {
    for (int j = -cubeHalf; j < cubeHalf; ++j)
    {
      bool dark = ((i + j) & 1);
      glColor3f(dark ? 0.1f : 0.9f, dark ? 0.1f : 0.9f, dark ? 0.1f : 0.9f);
      glBegin(GL_QUADS);
      glVertex3f(i, 0, j + 1);
      glVertex3f(i + 1, 0, j + 1);
      glVertex3f(i + 1, 0, j);
      glVertex3f(i, 0, j);
      glEnd();
    }
  }
}

// ——— Draw cube walls & ceiling (front face commented out) —————————————————
void drawWalls()
{
  float h = cubeHeight, s = cubeHalf;
  // front
  glColor3f(0.2f, 0.7f, 0.2f);
  glBegin(GL_QUADS);
  glVertex3f(-s, 0, -s);
  glVertex3f(s, 0, -s);
  glVertex3f(s, h, -s);

  glVertex3f(-s, h, -s);

  glEnd();

  // back
  glColor3f(0.2f, 0.7f, 0.2f);
  glBegin(GL_QUADS);
  glVertex3f(-s, 0, s);
  glVertex3f(s, 0, s);
  glVertex3f(s, h, s);
  glVertex3f(-s, h, s);
  glEnd();
  // left
  glColor3f(0.2f, 0.2f, 0.7f);
  glBegin(GL_QUADS);
  glVertex3f(-s, 0, +s);
  glVertex3f(-s, 0, -s);
  glVertex3f(-s, h, -s);
  glVertex3f(-s, h, s);
  glEnd();
  // right
  glColor3f(0.7f, 0.7f, 0.2f);
  glBegin(GL_QUADS);
  glVertex3f(s, 0, s);
  glVertex3f(s, 0, -s);
  glVertex3f(s, h, -s);
  glVertex3f(s, h, s);
  glEnd();
  // ceiling
  glColor3f(0.7f, 0.2f, 0.7f);
  glBegin(GL_QUADS);
  glVertex3f(-s, h, s);
  glVertex3f(s, h, s);
  glVertex3f(s, h, -s);
  glVertex3f(-s, h, -s);
  glEnd();
}
void drawAlternatingRedSphere(float radius, int slices, int stacks)
{
  for (int i = 0; i < slices; ++i)
  {
    float theta1 = 2.0f * M_PI * i / slices;
    float theta2 = 2.0f * M_PI * (i + 1) / slices;

    // Alternate colors: red for even slices, gray for odd
    if (i % 2 == 0)
      glColor3f(0.7f, 0.2f, 0.2f); //  Red
    else
      glColor3f(0.2f, 0.7f, 0.2f); // green

    glBegin(GL_QUAD_STRIP);
    for (int j = 0; j <= stacks; ++j)
    {
      float phi = M_PI * (float)j / stacks - M_PI / 2.0f;
      float y = radius * sin(phi);
      float r = radius * cos(phi);

      float x1 = r * cos(theta1);
      float z1 = r * sin(theta1);
      float x2 = r * cos(theta2);
      float z2 = r * sin(theta2);

      glVertex3f(x1, y, z1);
      glVertex3f(x2, y, z2);
    }
    glEnd();
  }
}

// ——— Draw the ball ————————————————————————————————————————
void drawBall()
{
  glPushMatrix();
  glTranslatef(ballPos[0], ballPos[1], ballPos[2]);
  glRotatef(ballRotAngle, ballRotAxis[0], ballRotAxis[1], ballRotAxis[2]);
  glColor3f(0.8f, 0.3f, 0.3f);
  drawAlternatingRedSphere(ballRadius, 34, 32);
  glPopMatrix();
}

// ——— Draw velocity arrow ————————————————————————————————————
void drawArrow()
{
  if (!showArrow)
    return;
  float mag = sqrtf(ballVel[0] * ballVel[0] + ballVel[1] * ballVel[1] + ballVel[2] * ballVel[2]);
  if (mag < 1e-3f)
    return;
  float vx = ballVel[0] / mag, vy = ballVel[1] / mag, vz = ballVel[2] / mag;
  glColor3f(0.2f, 0.8f, 0.2f);
  glLineWidth(3.0f);
  glBegin(GL_LINES);
  glVertex3fv(ballPos);
  glVertex3f(ballPos[0] + vx * 2 * ballRadius,
             ballPos[1] + vy * 2 * ballRadius,
             ballPos[2] + vz * 2 * ballRadius);
  glEnd();
}

// ——— Physics step ————————————————————————————————————————
void updatePhysics()
{
  float oldX = ballPos[0], oldZ = ballPos[2];

  // gravity + Euler
  ballVel[1] += gravity * dt;
  for (int i = 0; i < 3; ++i)
    ballPos[i] += ballVel[i] * dt;

  // X walls
  if (ballPos[0] - ballRadius < -cubeHalf)
  {
    ballPos[0] = -cubeHalf + ballRadius;
    ballVel[0] *= -restitution;
  }
  else if (ballPos[0] + ballRadius > cubeHalf)
  {
    ballPos[0] = cubeHalf - ballRadius;
    ballVel[0] *= -restitution;
    if(ballVel[0] < 0.05f){
      ballVel[0] = 0;
    }
  }
  // Z walls
  if (ballPos[2] - ballRadius < -cubeHalf)
  {
    ballPos[2] = -cubeHalf + ballRadius;
    ballVel[2] *= -restitution;
    if(ballVel[2] < 0.05f){
      ballVel[2] = 0;
    }
  }
  else if (ballPos[2] + ballRadius > cubeHalf)
  {
    ballPos[2] = cubeHalf - ballRadius;
    ballVel[2] *= -restitution;
  }
  // floor/ceiling
  if (ballPos[1] - ballRadius < 0)
  {
    ballPos[1] = ballRadius;
    ballVel[1] *= -restitution;
    if (fabsf(ballVel[1]) < 0.2f){
      ballVel[1] = 0;
      
    }
  }
  else if (ballPos[1] + ballRadius > cubeHeight)
  {
    ballPos[1] = cubeHeight - ballRadius;
    ballVel[1] *= -restitution;
    if (fabsf(ballVel[1]) < 0.5f){
      ballVel[1] = 0;
      
    }
  }

  // rolling rotation
  float dx = ballPos[0] - oldX, dz = ballPos[2] - oldZ;
  float disp = sqrtf(dx * dx + dz * dz);
  if (disp > 1e-4f)
  {
    float ax = -dz, az = dx;
    float alen = sqrtf(ax * ax + az * az);
    ax /= alen;
    az /= alen;
    float deg = disp / ballRadius * 180.0f / M_PI;
    ballRotAxis[0] = ax;
    ballRotAxis[1] = 0;
    ballRotAxis[2] = az;
    ballRotAngle = fmodf(ballRotAngle + deg, 360.0f);
  }
}

// ——— Timer for physics & redraw —————————————————————————————
void timerFunc(int)
{
  if (simOn)
    updatePhysics();
  glutPostRedisplay();
  glutTimerFunc(16, timerFunc, 0);
}

// ——— Draw scene ————————————————————————————————————————
void display()
{
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  updateCamera();
  drawFloor();
  drawWalls();
  drawBall();
  drawArrow();
  glutSwapBuffers();
}

// ——— Window resize → projection —————————————————————————————
void reshape(int w, int h)
{
  if (h == 0)
    h = 1;
  glViewport(0, 0, w, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(60.0f, float(w) / h, 0.1f, 200.0f);
  glMatrixMode(GL_MODELVIEW);
}

// ——— Entry point ————————————————————————————————————————
int main(int argc, char **argv)
{
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(800, 600);
  glutCreateWindow("Free-Camera + Bouncing Ball (fixed)");

  initGL();
  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutSpecialFunc(specialKeys);
  glutKeyboardFunc(keyboard);
  glutTimerFunc(16, timerFunc, 0);

  glutMainLoop();
  return 0;
}
