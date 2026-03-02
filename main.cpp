#include<raylib.h>
#include<raymath.h>

enum GameState{
    MENU,
    GAME,
    PAUSE
};

struct Platform{
    Rectangle rect;
};

struct Enemy{
    Vector2 position;
    float speed;
    int health;
    bool isAlive;
};

struct Boss{
    Vector2 position;
    int health;
    bool isAlive;
    bool isActive;
};

int main(){
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth,screenHeight,"Trile");
    SetWindowState(FLAG_WINDOW_RESIZABLE);

    Camera2D camera = {0};
    camera.target = {0,0};
    camera.offset = {screenWidth/2.0f,screenHeight/2.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    Texture2D character = LoadTexture("resources/character.png");
    const int numFrames = 6;
    int frameWidth = character.width/numFrames;
    int frameHeight = character.height;

    int currentFrame = 0;
    float frameTime = 0.1f; //seconds per frame
    float timer = 0.0f;

    Vector2 pos = {screenWidth/4.0f,static_cast<float>(screenHeight-frameHeight-50)};
    Vector2 velocity = {0.0f,0.0f};
    const float moveSpeed = 250.0f; //horizontal movement 

    const float gravity = 800.0f;
    const float jumpForce = -400.0f;
    bool isOnGround = false;

    bool isAttacking = false;
    float attackTimer = 0.0f;
    float attackDuration = 0.2f;

    Platform ground = {{-1000.0f,500.0f,4500.0f,100.0f}};
    Platform platform1 = {{300.0f,400.0f,200.0f,20.0f}};
    Platform platform2 = {{600.0f,350.0f,150.0f,20.0f}};

    const int MAX_ENEMIES = 10;
    Enemy enemies[MAX_ENEMIES];

    for(int i = 0;i<MAX_ENEMIES;i++){
        enemies[i].position = {800.0f+i*120.0f,460.0f};
        enemies[i].speed = 40.0f;
        enemies[i].health = 2;
        enemies[i].isAlive = true;
    }

    Enemy slime = {{600.0f,460.0f},50.0f,3,true};

    Boss boss1 = {{2000,420},20,true,false};
    Boss boss2 = {{3500,420},30,true,false};

    GameState currentState = MENU;

    SetTargetFPS(60);

    while(!WindowShouldClose()){
        float deltaTime = GetFrameTime();

        BeginDrawing();
        ClearBackground(RAYWHITE);

            if(currentState == MENU){
                DrawText("Trile",screenWidth/2-100,100,40,ORANGE);

                Rectangle startButton = {screenWidth/2 -100,250,200,50};
                Rectangle quitButton = {screenWidth/2 - 100,350,200,50};

                DrawRectangleRec(startButton,YELLOW);
                DrawRectangleRec(quitButton,YELLOW);

                DrawText("Start Game",startButton.x+35,startButton.y+10,20,BLACK);
                DrawText("Quit",quitButton.x+70,quitButton.y+10,20,BLACK);

                if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                    Vector2 mousePos = GetMousePosition();
                    if(CheckCollisionPointRec(mousePos,startButton)){
                        currentState = GAME;
                    }
                    if(CheckCollisionPointRec(mousePos,quitButton)){
                        break;
                    }
                }
            }
            else if(currentState == GAME){
                //input
                if(IsKeyDown(KEY_D)){
                    velocity.x = moveSpeed;
                }
                else if(IsKeyDown(KEY_A)){
                    velocity.x = -moveSpeed;
                }
                else{
                    velocity.x = 0;
                }

                if(IsKeyPressed(KEY_SPACE) && isOnGround){
                    velocity.y = jumpForce;
                    isOnGround = false;
                }

                if(IsKeyPressed(KEY_F) && !isAttacking){
                    isAttacking = true;
                    attackTimer = attackDuration;
                }

                //physics
                velocity.y += gravity*deltaTime;

                pos.x += velocity.x*deltaTime;
                pos.y += velocity.y*deltaTime;

                //collision
                Rectangle playerRect = {pos.x,pos.y,(float)frameWidth,(float)frameHeight};

                    //ground
                    if(CheckCollisionRecs(playerRect,ground.rect)){
                        pos.y = ground.rect.y  - frameHeight;
                        velocity.y = 0;
                        isOnGround = true;
                    }
                
                //boss activation
                if(pos.x > 1800 && !boss1.isActive){
                    boss1.isActive = true;
                }
                if(pos.x > 2500 && !boss2.isActive){
                    boss2.isActive = true;
                }

                //boss ai
                if(boss1.isActive && boss1.isAlive){
                    if(boss1.position.x > pos.x){
                        boss1.position.x -= 60*deltaTime;
                    }
                    else{
                        boss1.position.x += 60*deltaTime;
                    }
                }

                if(boss2.isActive && boss2.isAlive){
                    if(boss2.position.x > pos.x){
                        boss2.position.x -= 60*deltaTime;
                    }
                    else{
                        boss2.position.x += 60*deltaTime;
                    }
                }

                //attack timer
                if(isAttacking){
                    attackTimer -= deltaTime;
                    if(attackTimer<=0){
                        isAttacking = false;
                    }
                }

                //combat 
                if(isAttacking){
                    Rectangle attackHitbox = {pos.x+frameWidth,pos.y+10,40,(float)frameHeight - 20};

                    //boss collision
                    Rectangle boss1Rect = {boss1.position.x,boss1.position.y,120,120};
                    Rectangle boss2Rect = {boss2.position.x,boss2.position.y,120,120};

                    if(boss1.isAlive && CheckCollisionRecs(attackHitbox,boss1Rect)){
                        boss1.health--;
                        isAttacking = false;

                        if(boss1.health <= 0){
                            boss1.isAlive = false;
                        }
                    }
                    if(boss2.isAlive && CheckCollisionRecs(attackHitbox,boss2Rect)){
                        boss2.health--;
                        isAttacking = false;

                        if(boss2.health <= 0){
                            boss2.isAlive = false;
                        }
                    }

                    //enemy array collision
                    for(int i = 0;i<MAX_ENEMIES;i++){
                        if(enemies[i].isAlive){
                            Rectangle enemyRect = {enemies[i].position.x,enemies[i].position.y,40,40};

                            if(CheckCollisionRecs(attackHitbox,enemyRect)){
                                enemies[i].health--;
                                isAttacking = false;

                                if(enemies[i].health <= 0){
                                    enemies[i].isAlive = false;
                                }
                            }
                        }
                    }
                }

                //enemy movement 
                for(int i = 0;i<MAX_ENEMIES;i++){
                    if(enemies[i].isAlive){
                        if(enemies[i].position.x > pos.x){
                            enemies[i].position.x -= enemies[i].speed*deltaTime;
                        }
                        else{
                            enemies[i].position.x += enemies[i].speed*deltaTime;
                        }
                    }
                }

                //animation
                timer += deltaTime;
                if(timer >= frameTime){
                    currentFrame++;
                    if(currentFrame>=numFrames){
                        currentFrame = 0;
                    }
                    timer = 0;
                }

                //camera update
                camera.offset = {GetScreenWidth()/2.0f,GetScreenHeight()/2.0f};
                camera.target = {pos.x+frameWidth/2.0f,pos.y+frameHeight/2.0f};

                //draw
                BeginMode2D(camera);

                    DrawRectangleRec(ground.rect,BROWN);
                    DrawRectangleRec(platform1.rect,GREEN);
                    DrawRectangleRec(platform2.rect,GREEN);

                    //drawin enemies
                    for(int i = 0;i<MAX_ENEMIES;i++){
                        if(enemies[i].isAlive){
                            DrawRectangle(enemies[i].position.x,enemies[i].position.y,40,40,BLACK);
                        }
                    }

                    //drawin bosses
                    if(boss1.isAlive){
                        DrawRectangle(boss1.position.x,boss1.position.y,120,120,PURPLE);
                    }
                    if(boss2.isAlive){
                        DrawRectangle(boss2.position.x,boss2.position.y,120,120,BLUE);
                    }

                    //attack debuf
                    if(isAttacking){
                        Rectangle attackHitbox = {pos.x+frameWidth,pos.y+10,40,(float)frameHeight - 20};
                        DrawRectangleRec(attackHitbox,RED);
                    }

                    //player
                    Rectangle player = {(float)(currentFrame*frameWidth),0,(float)frameWidth,(float)frameHeight};
                    DrawTextureRec(character,player,pos,WHITE);
                
                EndMode2D();

                DrawText("A/D = MOVE | SPACE = JUMP | ATTACK = F | P = PAUSE",10,10,20,DARKGRAY);

                if(IsKeyPressed(KEY_P)){
                    currentState = PAUSE;
                }
            }
            else if(currentState == PAUSE){
                DrawText("Paused",screenWidth/2-60,200,40,DARKGRAY);

                Rectangle resumeButton = {screenWidth/2 - 100,300,200,50};
                Rectangle quitButton = {screenWidth/2 - 100,400,200,50};

                DrawRectangleRec(resumeButton,LIGHTGRAY);
                DrawRectangleRec(quitButton,LIGHTGRAY);

                DrawText("Resume",resumeButton.x + 50,resumeButton.y + 10,20,BLACK);
                DrawText("Quit",quitButton.x + 70,quitButton.y + 10,20,BLACK);

                if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                    Vector2 mousePos = GetMousePosition();
                    if(CheckCollisionPointRec(mousePos,resumeButton)){
                        currentState = GAME;
                    }
                    if(CheckCollisionPointRec(mousePos,quitButton)){
                        currentState = MENU;
                    }
                }

            }
        EndDrawing();
    }

    UnloadTexture(character);
    CloseWindow();

    return 0;
}