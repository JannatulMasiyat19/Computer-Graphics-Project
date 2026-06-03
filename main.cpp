#include <windows.h>
#include <GL/glut.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdio.h>


#define COLS        10
#define ROWS        20
#define CELL        26
#define BOARD_X     12
#define BOARD_Y     18
#define PANEL_X     292
#define WIN_W       460
#define WIN_H       580


#define FLASH_FRAMES 6


// 4 pieces x 4 rotations x 4 cells x (col,row) offset from pivot
int PIECES[4][4][4][2] = {
    // 0 = I
    {{{0,1},{1,1},{2,1},{3,1}},{{2,0},{2,1},{2,2},{2,3}},
     {{0,2},{1,2},{2,2},{3,2}},{{1,0},{1,1},{1,2},{1,3}}},
    // 1 = O
    {{{1,0},{2,0},{1,1},{2,1}},{{1,0},{2,0},{1,1},{2,1}},
     {{1,0},{2,0},{1,1},{2,1}},{{1,0},{2,0},{1,1},{2,1}}},
    // 2 = T
    {{{0,1},{1,1},{2,1},{1,0}},{{1,0},{1,1},{1,2},{2,1}},
     {{0,1},{1,1},{2,1},{1,2}},{{1,0},{1,1},{1,2},{0,1}}},
    // 3 = L
    {{{0,1},{1,1},{2,1},{2,0}},{{1,0},{1,1},{1,2},{2,2}},
     {{0,1},{1,1},{2,1},{0,2}},{{0,0},{1,0},{1,1},{1,2}}}
};


float COLORS[5][3] = {
    {0.95f, 0.25f, 0.25f},   // 1 = I  Red
    {0.25f, 0.90f, 0.30f},   // 2 = O  Green
    {0.30f, 0.50f, 1.00f},   // 3 = T  Blue
    {1.00f, 0.85f, 0.05f},   // 4 = L  Yellow
    {1.00f, 1.00f, 1.00f}    // 5 = flash white
};


int board[ROWS][COLS];
int flashBoard[ROWS][COLS];
int flashTimer  = 0;
int clearing    = 0;

int curPiece, curRot, curX, curY;
int nextPiece;
int score        = 0;
int level        = 1;
int gameOver     = 0;
int dropInterval = 500;


void spawnPiece() {
    curPiece = nextPiece;
    nextPiece = rand() % 4;
    curRot = 0; curX = 3; curY = 17;
}

int canPlace(int piece, int rot, int px, int py) {
    int i;
    for (i = 0; i < 4; i++) {
        int c = px + PIECES[piece][rot][i][0];
        int r = py - PIECES[piece][rot][i][1];
        if (c < 0 || c >= COLS || r < 0 || r >= ROWS) return 0;
        if (board[r][c] && board[r][c] != 5) return 0;
    }
    return 1;
}

void lockPiece() {
    int i;
    for (i = 0; i < 4; i++) {
        int c = curX + PIECES[curPiece][curRot][i][0];
        int r = curY - PIECES[curPiece][curRot][i][1];
        if (r >= 0 && r < ROWS && c >= 0 && c < COLS)
            board[r][c] = curPiece + 1;
    }
}




int markFullRows() {
    int r, c, found = 0;
    for (r = 0; r < ROWS; r++) {
        int full = 1;
        for (c = 0; c < COLS; c++)
            if (!board[r][c]) { full = 0; break; }
        if (full) {
            for (c = 0; c < COLS; c++) flashBoard[r][c] = 1;
            found = 1;
        }
    }
    return found;
}

int markColorMatch6() {
    int r, c, i, found = 0;


    for (r = 0; r < ROWS; r++) {
        c = 0;
        while (c < COLS) {
            int color = board[r][c];
            if (!color) { c++; continue; }
            int start = c;
            while (c < COLS && board[r][c] == color) c++;
            if (c - start >= 8) {
                for (i = start; i < c; i++) flashBoard[r][i] = 1;
                found = 1;
            }
        }
    }


    for (c = 0; c < COLS; c++) {
        r = 0;
        while (r < ROWS) {
            int color = board[r][c];
            if (!color) { r++; continue; }
            int start = r;
            while (r < ROWS && board[r][c] == color) r++;
            if (r - start >= 8) {
                for (i = start; i < r; i++) flashBoard[i][c] = 1;
                found = 1;
            }
        }
    }
    return found;
}


int countFlaggedCells() {
    int r, c, n = 0;
    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++)
            if (flashBoard[r][c]) n++;
    return n;
}


void applyClears() {
    int r, c;

    for (r = 0; r < ROWS; r++) {

        int allFlagged = 1;
        for (c = 0; c < COLS; c++)
            if (!flashBoard[r][c]) { allFlagged = 0; break; }
        if (!allFlagged) {

            for (c = 0; c < COLS; c++)
                if (flashBoard[r][c]) board[r][c] = 0;
        }
    }

    r = 0;
    while (r < ROWS) {
        int allFlagged = 1;
        for (c = 0; c < COLS; c++)
            if (!flashBoard[r][c]) { allFlagged = 0; break; }
        if (allFlagged) {
            int rr;
            for (rr = r; rr < ROWS - 1; rr++) {
                memcpy(board[rr], board[rr+1], sizeof(int)*COLS);
                memcpy(flashBoard[rr], flashBoard[rr+1], sizeof(int)*COLS);
            }
            memset(board[ROWS-1], 0, sizeof(int)*COLS);
            memset(flashBoard[ROWS-1], 0, sizeof(int)*COLS);

        } else {
            r++;
        }
    }
}

void runClearChecks() {
    int r, c;
    memset(flashBoard, 0, sizeof(flashBoard));

    int rowsFound   = markFullRows();
    int matchFound  = markColorMatch6();

    if (!rowsFound && !matchFound) return;


    int cells = countFlaggedCells();
    score += cells * 50 * level;


    if (rowsFound) {
        int rowCount = 0, r2, c2;
        for (r2 = 0; r2 < ROWS; r2++) {
            int full = 1;
            for (c2 = 0; c2 < COLS; c2++) if (!flashBoard[r2][c2]) { full=0; break; }
            if (full) rowCount++;
        }
        score += rowCount * 200 * level;
    }

    level = 1 + score / 2000;
    dropInterval = 500 - (level-1)*40;
    if (dropInterval < 80) dropInterval = 80;


    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++)
            if (flashBoard[r][c]) board[r][c] = 5;

    clearing    = 1;
    flashTimer  = FLASH_FRAMES;
}


void stepClearAnimation() {
    flashTimer--;
    if (flashTimer <= 0) {

        applyClears();
        memset(flashBoard, 0, sizeof(flashBoard));
        clearing = 0;
        spawnPiece();
        if (!canPlace(curPiece, curRot, curX, curY)) {
            gameOver = 1;
            printf("GAME OVER! Score: %d  Level: %d\n", score, level);
        }
    } else {

        int r, c;
        for (r = 0; r < ROWS; r++)
            for (c = 0; c < COLS; c++)
                if (flashBoard[r][c])
                    board[r][c] = (board[r][c] == 5) ? 0 : 5;
    }
}


void drawCell(float wx, float wy, int colorIdx) {
    float m = 1.5f;
    float r = COLORS[colorIdx][0];
    float g = COLORS[colorIdx][1];
    float b = COLORS[colorIdx][2];

    glColor3f(r, g, b);
    glBegin(GL_QUADS);
        glVertex2f(wx+m,         wy+m);
        glVertex2f(wx+CELL-m,    wy+m);
        glVertex2f(wx+CELL-m,    wy+CELL-m);
        glVertex2f(wx+m,         wy+CELL-m);
    glEnd();

    glColor3f(r*0.55f, g*0.55f, b*0.55f);
    glBegin(GL_LINES);
        glVertex2f(wx+CELL-m, wy+m);       glVertex2f(wx+CELL-m, wy+CELL-m);
        glVertex2f(wx+m,      wy+m);       glVertex2f(wx+CELL-m, wy+m);
    glEnd();

    float hr = r*1.5f>1.f?1.f:r*1.5f;
    float hg = g*1.5f>1.f?1.f:g*1.5f;
    float hb = b*1.5f>1.f?1.f:b*1.5f;
    glColor3f(hr, hg, hb);
    glBegin(GL_LINES);
        glVertex2f(wx+m, wy+m);           glVertex2f(wx+m,      wy+CELL-m);
        glVertex2f(wx+m, wy+CELL-m);      glVertex2f(wx+CELL-m, wy+CELL-m);
    glEnd();
}

void drawGrid() {
    int i;
    glColor3f(0.22f, 0.22f, 0.22f);
    glLineWidth(0.5f);
    glBegin(GL_LINES);
    for (i = 0; i <= COLS; i++) {
        float x = BOARD_X + i*CELL;
        glVertex2f(x, BOARD_Y); glVertex2f(x, BOARD_Y+ROWS*CELL);
    }
    for (i = 0; i <= ROWS; i++) {
        float y = BOARD_Y + i*CELL;
        glVertex2f(BOARD_X, y); glVertex2f(BOARD_X+COLS*CELL, y);
    }
    glEnd();
    glColor3f(0.75f, 0.75f, 0.75f);
    glLineWidth(1.8f);
    glBegin(GL_LINE_STRIP);
        glVertex2f(BOARD_X,            BOARD_Y);
        glVertex2f(BOARD_X+COLS*CELL,  BOARD_Y);
        glVertex2f(BOARD_X+COLS*CELL,  BOARD_Y+ROWS*CELL);
        glVertex2f(BOARD_X,            BOARD_Y+ROWS*CELL);
        glVertex2f(BOARD_X,            BOARD_Y);
    glEnd();
}

void drawBoard() {
    int r, c;
    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++)
            if (board[r][c])
                drawCell(BOARD_X+c*CELL, BOARD_Y+r*CELL, board[r][c]-1);
}

void drawActivePiece() {
    int i;
    for (i = 0; i < 4; i++) {
        int c = curX + PIECES[curPiece][curRot][i][0];
        int r = curY - PIECES[curPiece][curRot][i][1];
        drawCell(BOARD_X+c*CELL, BOARD_Y+r*CELL, curPiece);
    }
}


void drawScorePanel() {
    float bx = PANEL_X, by = WIN_H - 280;
    float bw = 148, bh = 110;
    glColor3f(0.13f, 0.13f, 0.16f);
    glBegin(GL_QUADS);
        glVertex2f(bx,    by);    glVertex2f(bx+bw, by);
        glVertex2f(bx+bw, by+bh); glVertex2f(bx,    by+bh);
    glEnd();
    glColor3f(0.55f, 0.55f, 0.55f);
    glLineWidth(1.2f);
    glBegin(GL_LINE_STRIP);
        glVertex2f(bx,    by);    glVertex2f(bx+bw, by);
        glVertex2f(bx+bw, by+bh); glVertex2f(bx,    by+bh);
        glVertex2f(bx,    by);
    glEnd();


    char buf[32];
    int k;

    glColor3f(0.70f, 0.70f, 0.70f);
    glRasterPos2f(bx+8, by+bh-14);
    for (k=0; "SCORE"[k]; k++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, "SCORE"[k]);

    glColor3f(1.0f, 0.85f, 0.15f);
    sprintf(buf, "%d", score);
    glRasterPos2f(bx+8, by+bh-32);
    for (k=0; buf[k]; k++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, buf[k]);

    glColor3f(0.70f, 0.70f, 0.70f);
    glRasterPos2f(bx+8, by+bh-58);
    for (k=0; "LEVEL"[k]; k++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, "LEVEL"[k]);

    glColor3f(0.45f, 0.85f, 1.00f);
    sprintf(buf, "%d", level);
    glRasterPos2f(bx+8, by+bh-76);
    for (k=0; buf[k]; k++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, buf[k]);

    // Score bar
    float barX = bx+8, barY = by+6, barW = bw-16, barH = 10;
    float fill = (float)score / (float)(level*2000+2000);
    if (fill > 1.f) fill = 1.f;
    glColor3f(0.20f, 0.20f, 0.20f);
    glBegin(GL_QUADS);
        glVertex2f(barX,       barY); glVertex2f(barX+barW,       barY);
        glVertex2f(barX+barW,  barY+barH); glVertex2f(barX, barY+barH);
    glEnd();
    glColor3f(0.10f+0.9f*(level-1)/10.f, 0.85f-0.5f*(level-1)/10.f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(barX,            barY); glVertex2f(barX+barW*fill,  barY);
        glVertex2f(barX+barW*fill,  barY+barH); glVertex2f(barX, barY+barH);
    glEnd();
    glColor3f(0.5f,0.5f,0.5f);
    glLineWidth(0.8f);
    glBegin(GL_LINE_STRIP);
        glVertex2f(barX,      barY); glVertex2f(barX+barW,  barY);
        glVertex2f(barX+barW, barY+barH); glVertex2f(barX, barY+barH);
        glVertex2f(barX,      barY);
    glEnd();
}

void drawText(float x, float y, const char *str, void *font) {
    glRasterPos2f(x, y);
    int k;
    for (k = 0; str[k]; k++)
        glutBitmapCharacter(font, str[k]);
}


void drawControlsPanel() {
    float bx = PANEL_X, by = 18;
    float bw = 148, bh = 140;
    glColor3f(0.13f, 0.13f, 0.16f);
    glBegin(GL_QUADS);
        glVertex2f(bx,    by);    glVertex2f(bx+bw, by);
        glVertex2f(bx+bw, by+bh); glVertex2f(bx,    by+bh);
    glEnd();
    glColor3f(0.55f, 0.55f, 0.55f);
    glLineWidth(1.2f);
    glBegin(GL_LINE_STRIP);
        glVertex2f(bx,    by);    glVertex2f(bx+bw, by);
        glVertex2f(bx+bw, by+bh); glVertex2f(bx,    by+bh);
        glVertex2f(bx,    by);
    glEnd();

    int k;
    // Title
    glColor3f(0.75f, 0.75f, 0.75f);
    glRasterPos2f(bx+8, by+bh-14);
    for (k=0;"CONTROLS"[k];k++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12,"CONTROLS"[k]);

    // Divider line
    glColor3f(0.35f,0.35f,0.35f);
    glLineWidth(0.7f);
    glBegin(GL_LINES);
        glVertex2f(bx+6, by+bh-20); glVertex2f(bx+bw-6, by+bh-20);
    glEnd();

     //control keys
    struct { const char *key; const char *desc; } keys[] = {
        {"A / D", "Move"},
        {"W    ", "Rotate"},
        {"S    ", "Soft Drop"},
        {"R    ", "Restart"}
    };
    int n = 4, i;
        for (i = 0; i < n; i++) {

        float ky = by + bh - 48 - i * 28;


        glColor3f(0.28f, 0.28f, 0.33f);
        glBegin(GL_QUADS);
            glVertex2f(bx + 8,  ky - 4);
            glVertex2f(bx + 55, ky - 4);
            glVertex2f(bx + 55, ky + 14);
            glVertex2f(bx + 8,  ky + 14);
        glEnd();


        glColor3f(0.55f, 0.55f, 0.65f);
        glLineWidth(1.0f);
        glBegin(GL_LINE_STRIP);
            glVertex2f(bx + 8,  ky - 4);
            glVertex2f(bx + 55, ky - 4);
            glVertex2f(bx + 55, ky + 14);
            glVertex2f(bx + 8,  ky + 14);
            glVertex2f(bx + 8,  ky - 4);
        glEnd();


        glColor3f(0.95f, 0.95f, 0.95f);
        drawText(bx + 14, ky + 2, keys[i].key, GLUT_BITMAP_HELVETICA_10);


        glColor3f(0.70f, 0.70f, 0.70f);
        drawText(bx + 62, ky + 2, keys[i].desc, GLUT_BITMAP_HELVETICA_10);
    }
}

int infoTimer = 0;
char infoMsg[64] = "";

void drawInfoStrip() {
    if (infoTimer <= 0) return;
    float bx = BOARD_X, by = BOARD_Y + ROWS*CELL + 3;
    glColor3f(0.15f, 0.40f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(bx,             by); glVertex2f(bx+COLS*CELL, by);
        glVertex2f(bx+COLS*CELL,   by+16); glVertex2f(bx, by+16);
    glEnd();
    glColor3f(0.5f,0.9f,0.5f);
    glRasterPos2f(bx+4, by+11);
    int k;
    for (k=0; infoMsg[k]; k++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, infoMsg[k]);
    infoTimer--;
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawGrid();
    drawBoard();
    if (!gameOver && !clearing) drawActivePiece();

    drawScorePanel();
    drawControlsPanel();
    drawInfoStrip();

    if (gameOver) {
        glColor3f(0.45f, 0.04f, 0.04f);
        glBegin(GL_QUADS);
            glVertex2f(BOARD_X,            BOARD_Y);
            glVertex2f(BOARD_X+COLS*CELL,  BOARD_Y);
            glVertex2f(BOARD_X+COLS*CELL,  BOARD_Y+ROWS*CELL);
            glVertex2f(BOARD_X,            BOARD_Y+ROWS*CELL);
        glEnd();
        glColor3f(1.f, 0.3f, 0.3f);
        glRasterPos2f(BOARD_X+28, BOARD_Y+ROWS*CELL/2+10);
        int k;
        for (k=0;"GAME OVER"[k];k++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,"GAME OVER"[k]);
        glColor3f(0.8f,0.8f,0.8f);
        glRasterPos2f(BOARD_X+34, BOARD_Y+ROWS*CELL/2-10);
        for (k=0;"Press R to restart"[k];k++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12,"Press R to restart"[k]);
    }

    glutSwapBuffers();
}

void update(int value) {
    if (gameOver) return;

    if (clearing) {
        stepClearAnimation();
        glutPostRedisplay();
        glutTimerFunc(80, update, 0);
        return;
    }

    if (canPlace(curPiece, curRot, curX, curY-1)) {
        curY--;
    } else {
        lockPiece();
        int prevScore = score;
        runClearChecks();
        if (clearing) {

            if (score - prevScore >= 400)
                sprintf(infoMsg, "+%d  MATCHED!", score - prevScore);
            else
                sprintf(infoMsg, "+%d  ROW CLEAR",   score - prevScore);
            infoTimer = 30;
            glutPostRedisplay();
            glutTimerFunc(80, update, 0);
            return;
        }
        spawnPiece();
        if (!canPlace(curPiece, curRot, curX, curY)) {
            gameOver = 1;
            printf("GAME OVER! Score: %d  Level: %d\n", score, level);
        }
    }

    glutPostRedisplay();
    glutTimerFunc(dropInterval, update, 0);
}

void handleKeypress(unsigned char key, int x, int y) {
    if (gameOver) {
        if (key=='r'||key=='R') {
            memset(board,0,sizeof(board));
            memset(flashBoard,0,sizeof(flashBoard));
            score=0; level=1; gameOver=0; clearing=0;
            dropInterval=500; infoTimer=0;
            nextPiece=rand()%4;
            spawnPiece();
            glutTimerFunc(dropInterval,update,0);
        }
        return;
    }
    if (clearing) return;
    switch(key) {

        case 'a': case 'A':
            if (canPlace(curPiece,curRot,curX-1,curY)) curX--; break;
        case 'd': case 'D':
            if (canPlace(curPiece,curRot,curX+1,curY)) curX++; break;
        case 's': case 'S':
            if (canPlace(curPiece,curRot,curX,curY-1)) curY--; break;
        case 'w': case 'W': case ' ': {
            int nr=(curRot+1)%4;
            if      (canPlace(curPiece,nr,curX,  curY))   curRot=nr;
            else if (canPlace(curPiece,nr,curX-1,curY)) { curRot=nr; curX--; }
            else if (canPlace(curPiece,nr,curX+1,curY)) { curRot=nr; curX++; }
            break;
        }
    }
    glutPostRedisplay();
}


int main(int argc, char** argv) {
    srand((unsigned)time(NULL));
    memset(board,0,sizeof(board));
    memset(flashBoard,0,sizeof(flashBoard));
    nextPiece=rand()%4;
    spawnPiece();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(120, 60);
    glutCreateWindow("Tetris By Group 6");

    glClearColor(0.07f, 0.07f, 0.09f, 1.0f);
    gluOrtho2D(0, WIN_W, 0, WIN_H);

    glutDisplayFunc(display);
    glutKeyboardFunc(handleKeypress);
    glutTimerFunc(dropInterval, update, 0);
    glutMainLoop();
    return 0;
}
