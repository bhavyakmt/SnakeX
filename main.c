#include "raylib.h"
#include <stdio.h>

//settings...
#define screenWIDTH 1280
#define screenHEIGHT 720

#define cellsize 40

#define gridColumns screenWIDTH/cellsize
#define gridRows screenHEIGHT/cellsize

#define initial_length 3
#define maxLENGTH 500
#define snake_speed 6

void SpawnApple(int *appleX, int *appleY, int snakeX[], int snakeY[], int snakeLength){
    int occupied;
    do {
        occupied = 0;

        *appleX = GetRandomValue(0, gridColumns - 1);
        *appleY = GetRandomValue(0, gridRows - 1);

        for(int i = 0; i < snakeLength; i++){
            if(*appleX == snakeX[i] && *appleY == snakeY[i]){
                occupied = 1;
                break;
            }
        }

    } while(occupied);
}

int main(){
    typedef enum
    {
        MENU,
        GAMING,
        GAME_OVER
    } GameState;

    InitWindow(screenWIDTH,screenHEIGHT,"SnakeX---prognokmt");
    InitAudioDevice();

    Sound eatSound = LoadSound("eat.wav");
    Sound boom = LoadSound("boom.wav");

    SetTargetFPS(60);

    int appleX, appleY;
    int snakeX[maxLENGTH];
    int snakeY[maxLENGTH];
    int snakeLength = initial_length;

    int directionX = 1;
    int directionY = 0;

    int canTurn = 1;

    float movementTimer = 0.0f;
    float movementInterval = 1.0f / snake_speed;


    //declaring oldtailX & oldtailY :-!!!!
    int oldtailX = 0;
    int oldtailY = 0;

    int moved=0;

    int score=0;
    int highscore=0;
    int newHighscore = 0;

    // Initial snake positions (grid coordinates)
    snakeX[0] = 10;
    snakeY[0] = 8;

    snakeX[1] = 9;
    snakeY[1] = 8;

    snakeX[2] = 8;
    snakeY[2] = 8;

    GameState currentState=MENU;

    SpawnApple(&appleX, &appleY, snakeX, snakeY, snakeLength);

    //score and high score:-
    FILE *fp;
    fp = fopen("highscore.txt","r");

    if(fp != NULL){
        if(fscanf(fp,"%d",&highscore) != 1){
            highscore = 0;
        }
        fclose(fp);
    }

    while (!WindowShouldClose()){
        BeginDrawing();
        ClearBackground(BLACK);        
        
    
        switch(currentState){

            case MENU:
                DrawText("Welcome To SnakeX!",800,100,40,WHITE);
                DrawText("Press Enter or Space key to START!",430,180,40,WHITE);
                DrawText(TextFormat("Current Highscore : %d",highscore),850,260,30,WHITE);
                if(IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)){
                    currentState=GAMING;
                }
                break;

            case GAMING:

                //vertical grid lines
                for(int x=0;x<=screenWIDTH;x+=cellsize){
                    DrawLine(x,0,x,screenHEIGHT,DARKGRAY);
                }
                //horizontal grid lines
                for(int y=0;y<=screenHEIGHT;y+=cellsize){
                    DrawLine(0,y,screenWIDTH,y,DARKGRAY);
                } 

                //DRAWING THE SNAKE (HEAD + BODY!!)
                
                for(int i=0;i<snakeLength;i++){

                    //snake eyes
                    int headX = snakeX[0] * cellsize;
                    int headY = snakeY[0] * cellsize;

                    if(directionX == 1){          // RIGHT
                        DrawCircle(headX + 28, headY + 10, 3, BLACK);
                        DrawCircle(headX + 28, headY + 28, 3, BLACK);
                    }
                    else if(directionX == -1){    // LEFT
                        DrawCircle(headX + 12, headY + 10, 3, BLACK);
                        DrawCircle(headX + 12, headY + 28, 3, BLACK);
                    }
                    else if(directionY == -1){    // UP
                        DrawCircle(headX + 10, headY + 12, 3, BLACK);
                        DrawCircle(headX + 28, headY + 12, 3, BLACK);
                    }
                    else{                         // DOWN
                        DrawCircle(headX + 10, headY + 28, 3, BLACK);
                        DrawCircle(headX + 28, headY + 28, 3, BLACK);
                    }
                    // Snake tongue

                    int centerX = snakeX[0] * cellsize + cellsize/2;
                    int centerY = snakeY[0] * cellsize + cellsize/2;

                    DrawLineEx(
                        (Vector2){centerX + directionX * 20, centerY + directionY * 20},
                        (Vector2){centerX + directionX * 30, centerY + directionY * 30},
                        3,
                        RED
                    );
                    DrawRectangle(snakeX[i]*cellsize,snakeY[i]*cellsize,
                        cellsize,cellsize,GREEN);
                }

                //game controls :-!
                if(IsKeyPressed(KEY_W)||IsKeyPressed(KEY_UP)){
                    if(directionY!=1 && canTurn){
                        directionX=0;
                        directionY=-1;
                        canTurn=0;
                    }
                }
                if(IsKeyPressed(KEY_A)||IsKeyPressed(KEY_LEFT)){
                    if(directionX!=1 && canTurn){
                        directionX=-1;
                        directionY=0;
                        canTurn=0;
                    }
                }
                if(IsKeyPressed(KEY_S)||IsKeyPressed(KEY_DOWN)){
                    if(directionY!=-1 && canTurn){
                        directionX=0;
                        directionY=1;
                        canTurn=0;
                    }
                }
                if(IsKeyPressed(KEY_D)||IsKeyPressed(KEY_RIGHT)){
                    if(directionX!=-1 && canTurn){
                        directionX=1;
                        directionY=0;
                        canTurn=0;
                    }
                }
                
                //MOVEMENT mech:-
                movementTimer += GetFrameTime();                
                moved = 0;
                if (movementTimer >= movementInterval){  

                    //we'll just add up the snake increased cell at its old tail
                    oldtailX=snakeX[snakeLength-1];
                    oldtailY=snakeY[snakeLength-1];

                    for(int i = snakeLength - 1; i > 0; i--){
                        snakeX[i] = snakeX[i-1];
                        snakeY[i] = snakeY[i-1];
                    }                    
                    snakeX[0] += directionX;
                    snakeY[0] += directionY;
                    moved = 1;

                    movementTimer = 0.0f;
                    canTurn=1;
                }

                //wall things:-
                for(int i=0;i<snakeLength;i++){
                    if(snakeX[i]>=gridColumns){
                        snakeX[i]-=gridColumns;
                    }
                    if(snakeY[i]>=gridRows){
                        snakeY[i]-=gridRows;
                    }
                    if(snakeX[i]<0){
                        snakeX[i]+=gridColumns;
                    }
                    if(snakeY[i]<0){
                        snakeY[i]+=gridRows;
                    }
                }
                

                //if snake's head collides with itself:-
                for(int i=1;i<snakeLength;i++){
                    if(snakeX[0]==snakeX[i] && snakeY[0]==snakeY[i]){
                        PlaySound(boom);
                        currentState=GAME_OVER;
                    }
                }
                
                
                
                
                //if snake head eats the apple:-
                if (moved && currentState == GAMING && snakeX[0] == appleX && snakeY[0] == appleY){
                    score++;
                    PlaySound(eatSound);
                    
                    if (snakeLength < maxLENGTH){
                        snakeX[snakeLength] = oldtailX;
                        snakeY[snakeLength] = oldtailY;
                        
                        snakeLength++;
                    }
                    
                    SpawnApple(&appleX, &appleY, snakeX, snakeY, snakeLength);
                }      
                
                //if score exceeds highscores, highscore=score
                if(score>highscore){
                    highscore=score;
                    newHighscore=1;
                    
                    fp=fopen("highscore.txt","w");
                    
                    if(fp != NULL){
                        fprintf(fp,"%d",highscore);
                        fclose(fp);
                    }
                }
                DrawRectangle(appleX*cellsize,appleY*cellsize,cellsize,cellsize,RED);
                
                DrawText(TextFormat("Score %d", score),10,10,40,WHITE);
                DrawText(TextFormat("Highscore : %d",highscore),10,70,25,WHITE);
                
                break;


            case GAME_OVER:                
                if(newHighscore){
                    DrawText("NEW HIGHSCORE!",300,200,100,GOLD);
                }
                DrawText("GAME ENDED!",500,screenHEIGHT/2,40,WHITE);
                DrawText(TextFormat("Score : %d",score),500,(screenHEIGHT/2)+70,40,WHITE);

                if(IsKeyPressed(KEY_SPACE)||IsKeyPressed(KEY_ENTER)){
                    CloseWindow();
                }
                break;
        }
        

        EndDrawing();
    }
    CloseWindow();
    
    return 0;
}
// from Progno to you <3