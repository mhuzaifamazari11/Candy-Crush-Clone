#include "util.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include<string>
#include<cmath> // for basic math functions such as cos, sin, sqrt
using namespace std;
const int width = 1040, height = 960; // i have set my window size to be 1040 x 960
// seed the random numbers generator by current time

//Function sets canvas size(drawing area) in pixels...

 * */
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1); // set the screen size to given width and height.
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
void drawStarsBg()
{
    int x, y;
    for (int x = 0; x < 1040; x++)
    {
        for (int y = 0; y < 940; y++)
        {
            int random = rand() % 5000;
            if (random == 5)
                DrawCircle(x, y, 1, colors[WHITE]);
        }
    }
}



void drawGrid()
{
    // Draw the grid
    glColor3f(1.0, 1.0, 1.0); // Set color to black
    glLineWidth(1.0); // Set line width
    // Define grid parameters
    int gridSize = 80; 
    int gridStartX = 160;
    int gridStartY = 160; 
    int gridEndX = 880; 
    int gridEndY = 800; 

    // Calculating the number of horizontal and vertical lines based on the specified region
    int numHorizontalLines = (gridEndY - gridStartY) / gridSize;
    int numVerticalLines = (gridEndX - gridStartX) / gridSize;

    // Draw horizontal lines
    for (int i = 0; i <= numHorizontalLines; ++i) {
        int y = gridStartY + i * gridSize;
        glBegin(GL_LINES);
        glVertex2f(gridStartX, y);
        glVertex2f(gridEndX, y);
        glEnd();
    }

    // Draw vertical lines
    for (int i = 0; i <= numVerticalLines; ++i) {
        int x = gridStartX + i * gridSize;
        glBegin(GL_LINES);
        glVertex2f(x, gridStartY);
        glVertex2f(x, gridEndY);
        glEnd();
    }
}



/*
 * Main Canvas drawing function.
 * */
 // Function to handle menu options
void name(string& n) {
    DrawString(50, 870, n, colors[RED]);
}
void GamePause() {
    DrawString(450, 600, "RESUME GAME", colors[RED]);
    DrawString(450, 550, "END GAME", colors[RED]);
}
void menu() {
    DrawString(450, 600, "   PLAY", colors[RED]);
    DrawString(450, 550, "   EXIT", colors[RED]);
}
void drawProgressBar(int progress) {
    glColor3f(1, 1, 1); // Set color to white
    glLineWidth(4.0); // Set line width
    glBegin(GL_LINES);
    glVertex2f(40, 900);
    glVertex2f(1000, 900);
    glEnd();
    glColor3f(1, 1, 1); // Set color to white
    glLineWidth(4.0); // Set line width
    glBegin(GL_LINES);
    glVertex2f(40, 940);
    glVertex2f(1000, 940);
    glEnd();
    glBegin(GL_LINES);
    glVertex2f(40, 940);
    glVertex2f(40, 900);
    glEnd();
    glBegin(GL_LINES);
    glVertex2f(1000, 940);
    glVertex2f(1000, 900);
    glEnd();
    glColor3f(0.0, 0.0, 1.0); // Set color to blue
    glBegin(GL_QUADS);
    glVertex2f(50, height - 50); // Bottom-left corner
    glVertex2f(50 + progress * 9.4, height - 50); // Bottom-right corner based on progress
    glVertex2f(50 + progress * 9.4, height - 30); // Top-right corner based on progress
    glVertex2f(50, height - 30); // Top-left corner
    glEnd();
}
void InitializeShapes(bool occupiedBlocks[][8], int shapeIndices[]) {
    for (int i = 0; i < 9; ++i) {
        for (int j = 0; j < 8; ++j) {
            occupiedBlocks[i][j] = false;
        }
    }

    // Fill the shape indices array with random values
    for (int i = 0; i < 72; ++i) {
        shapeIndices[i] = rand() % 7;
    }
}
// Function to draw shapes using the given shape indices
void DrawShapes(bool occupiedBlocks[][8], int shapeIndices[]) {
    int blockX, blockY;
    int shapeIndex = 0; // Index for accessing shapeIndices array
    for (int i = 0; i < 9; ++i) {
        for (int j = 0; j < 8; ++j) {
            if (!occupiedBlocks[i][j]) {
                if (shapeIndex >= 72) return; // Prevent accessing invalid index
                int selector = shapeIndices[shapeIndex];
                shapeIndex++;

                blockX = i;
                blockY = j;

                occupiedBlocks[blockX][blockY] = true;

                // Draw shapes based on the selector
                if (selector == 0)
                    DrawRoundRect(163 + 80 * blockX, 163 + 80 * blockY, 70, 70, colors[DARK_OLIVE_GREEN], 20);
                else if (selector == 1)
                    DrawRoundRect(163 + 80 * blockX, 163 + 80 * blockY, 70, 70, colors[DARK_BLUE], 20);
                else if (selector == 2)
                    DrawRoundRect(163 + 80 * blockX, 163 + 80 * blockY, 70, 70, colors[RED], 20);
                else if (selector == 3)
                    DrawRoundRect(163 + 80 * blockX, 163 + 80 * blockY, 70, 70, colors[ORANGE], 45);
                else if (selector == 4)
                    DrawRoundRect(163 + 80 * blockX, 163 + 80 * blockY, 70, 70, colors[MAGENTA], 20);
                else if (selector == 5)
                    DrawCircle((163 + 80 * blockX) + 37, (163 + 80 * blockY) + 37, 35, colors[SEA_GREEN]);
                else if (selector == 6) {
                    float pink[] = { 1.0f, 0.0f, 1.0f };
                    DrawTriangle(163 + 80 * blockX, 163 + 80 * blockY, 163 + 80 * blockX + 40, 163 + 80 * blockY + 75,
                        163 + 80 * blockX + 75, 163 + 80 * blockY, pink);
                }
            }
        }
    }
}

void GameDisplay()/**/ {
    // set the background color using function glClearColor.
    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT);
    menu();
    drawStarsBg();
    glutSwapBuffers(); // do not modify this line..

}



void NonPrintableKeys(int key, int x, int y) {
    cout << key << endl;
    if (key
        == GLUT_KEY_LEFT /*GLUT_KEY_LEFT is constant and contains ASCII for left arrow key*/) {
 
    }
    else if (key
        == GLUT_KEY_RIGHT /*GLUT_KEY_RIGHT is constant and contains ASCII for right arrow key*/) {

    }
    else if (key
        == GLUT_KEY_UP/*GLUT_KEY_UP is constant and contains ASCII for up arrow key*/) {

    }

    else if (key
        == GLUT_KEY_DOWN/*GLUT_KEY_DOWN is constant and contains ASCII for down arrow key*/) {

    }



}

void PrintableKeys(unsigned char key, int x, int y) {
    if (key == 27/* Escape key ASCII*/) {
        exit(1); // exit the program when escape key is pressed.
    }

    if (key == 'b' || key == 'B') //Key for placing the bomb
    {
        //do something if b is pressed
        cout << "b pressed" << endl;

    }
    //glutPostRedisplay();
}


void Timer(int m) {

    // implement your functionality here

    // once again we tell the library to call our Timer function after next 1000/FPS
    glutTimerFunc(1000.0, Timer, 0);
}

void MouseMoved(int x, int y) {
    //cout << x << " " << y << endl;
    //glutPostRedisplay();
}

 * */
void MouseClicked(int button, int state, int x, int y) {
    cout << "X: " << x << " " << "Y: " << y << endl;
    static int count = 0;
    static int count1 = 2;
    static string playerName;
    static string temp;

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        if (count == 0 && y >= 336 && y <= 361) {
            glClearColor(0.0, 0.0, 0.0, 0);
            glClear(GL_COLOR_BUFFER_BIT);
            int progress = 70;
            bool occupiedBlocks[9][8];
            int shapeIndices[72];

            drawProgressBar(progress);
            drawGrid();
            InitializeShapes(occupiedBlocks, shapeIndices);
            DrawShapes(occupiedBlocks, shapeIndices);
            cout << "Enter the Name: ";
            cin >> playerName;
            name(playerName);
            count++;
        }
        else if (count == 0 && y >= 386 && y <= 415) {
            exit(0);
        }
        else if (count == 1 && y >= 336 && y <= 360) {
            cout << "Left Button Pressed" << endl;
            glClearColor(0.0, 0.0, 0.0, 0);
            glClear(GL_COLOR_BUFFER_BIT);
            int progress = 70;
            bool occupiedBlocks[9][8];
            int shapeIndices[72];
            drawProgressBar(progress);
            drawGrid();
            InitializeShapes(occupiedBlocks, shapeIndices);
            DrawShapes(occupiedBlocks, shapeIndices);
            name(temp);
            count1 = 2;
        }
        else if (count1 == 1 && y >= 386 && y <= 415) {
            exit(0);
        }
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        if (count == 1) {
            cout << "Right Button Pressed" << endl;
            glClearColor(0, 0, 0, 0);
            glClear(GL_COLOR_BUFFER_BIT);
            GamePause();
            temp = playerName;
            count1--;
        }
    }

    glutSwapBuffers();
}



/*
  main function
 * */
int main(int argc, char* argv[]) {

    InitRandomizer(); // seed the random number generator...
    glutInit(&argc, argv); // initialize the graphics library...
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA); // we will be using color display mode
    glutInitWindowPosition(50, 50); // set the initial position of our window
    glutInitWindowSize(width, height); // set the size of our window
    glutCreateWindow("The Candy Game"); // set the title of our game window
    SetCanvasSize(width, height); // set the number of pixels...



    glutDisplayFunc(GameDisplay); // tell library which function to call for drawing Canvas.
    glutSpecialFunc(NonPrintableKeys); // tell library which function to call for non-printable ASCII characters
    glutKeyboardFunc(PrintableKeys); // tell library which function to call for printable ASCII characters
    // This function tells the library to call our Timer function after 1000.0/FPS milliseconds...
    glutTimerFunc(1000.0, Timer, 0);

    glutMouseFunc(MouseClicked);
    glutPassiveMotionFunc(MouseMoved); // Mouse
    //glutMotionFunc(MousePressedAndMoved); // Mouse

    //glutCreateMenu(StartMenu);
    glutAddMenuEntry("Start Game", 1);
    glutAddMenuEntry("Exit Game", 2);
    glutAttachMenu(GLUT_RIGHT_BUTTON);

    // now handle the control to library and it will call our registered functions when
    // it deems necessary...
    glutMainLoop();
    return 1;
}
#endif /* AsteroidS_CPP_ */