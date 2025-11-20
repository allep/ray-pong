#include "raylib.h"

#include <cmath>

int main() {
    // Impostazioni finestra
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Pong - Raylib");
    SetTargetFPS(60);

    // Paddle sinistro
    Rectangle leftPaddle = {30, screenHeight/2 - 50, 15, 100};
    float leftSpeed = 0;
    
    // Paddle destro
    Rectangle rightPaddle = {screenWidth - 45, screenHeight/2 - 50, 15, 100};
    float rightSpeed = 0;
    
    // Palla
    Vector2 ballPos = {screenWidth/2.0f, screenHeight/2.0f};
    Vector2 ballSpeed = {300, 300};
    int ballRadius = 10;
    
    // Punteggi
    int leftScore = 0;
    int rightScore = 0;
    
    const float paddleSpeed = 400.0f;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        
        // Input paddle sinistro (W/S)
        leftSpeed = 0;
        if (IsKeyDown(KEY_W)) leftSpeed = -paddleSpeed;
        if (IsKeyDown(KEY_S)) leftSpeed = paddleSpeed;
        
        // Input paddle destro (Frecce)
        rightSpeed = 0;
        if (IsKeyDown(KEY_UP)) rightSpeed = -paddleSpeed;
        if (IsKeyDown(KEY_DOWN)) rightSpeed = paddleSpeed;
        
        // Muovi paddles
        leftPaddle.y += leftSpeed * dt;
        rightPaddle.y += rightSpeed * dt;
        
        // Limiti paddle
        if (leftPaddle.y < 0) leftPaddle.y = 0;
        if (leftPaddle.y > screenHeight - leftPaddle.height) 
            leftPaddle.y = screenHeight - leftPaddle.height;
        if (rightPaddle.y < 0) rightPaddle.y = 0;
        if (rightPaddle.y > screenHeight - rightPaddle.height) 
            rightPaddle.y = screenHeight - rightPaddle.height;
        
        // Muovi palla
        ballPos.x += ballSpeed.x * dt;
        ballPos.y += ballSpeed.y * dt;
        
        // Collisione bordi superiore/inferiore
        if (ballPos.y <= ballRadius || ballPos.y >= screenHeight - ballRadius) {
            ballSpeed.y *= -1;
        }
        
        // Collisione paddle sinistro
        if (CheckCollisionCircleRec(ballPos, ballRadius, leftPaddle)) {
            ballSpeed.x = fabs(ballSpeed.x);
            ballSpeed.y += leftSpeed * 0.3f;
        }
        
        // Collisione paddle destro
        if (CheckCollisionCircleRec(ballPos, ballRadius, rightPaddle)) {
            ballSpeed.x = -fabs(ballSpeed.x);
            ballSpeed.y += rightSpeed * 0.3f;
        }
        
        // Punteggio e reset
        if (ballPos.x < 0) {
            rightScore++;
            ballPos = {screenWidth/2.0f, screenHeight/2.0f};
            ballSpeed = {300, 300};
        }
        if (ballPos.x > screenWidth) {
            leftScore++;
            ballPos = {screenWidth/2.0f, screenHeight/2.0f};
            ballSpeed = {-300, 300};
        }
        
        // Rendering
        BeginDrawing();
        ClearBackground(BLACK);
        
        // Linea centrale
        DrawLine(screenWidth/2, 0, screenWidth/2, screenHeight, GRAY);
        
        // Paddles
        DrawRectangleRec(leftPaddle, WHITE);
        DrawRectangleRec(rightPaddle, WHITE);
        
        // Palla
        DrawCircleV(ballPos, ballRadius, WHITE);
        
        // Punteggi
        DrawText(TextFormat("%d", leftScore), screenWidth/4, 20, 40, WHITE);
        DrawText(TextFormat("%d", rightScore), 3*screenWidth/4, 20, 40, WHITE);
        
        // Controlli
        DrawText("W/S - Paddle Sinistro", 10, screenHeight - 30, 20, GRAY);
        DrawText("UP/DOWN - Paddle Destro", screenWidth - 250, screenHeight - 30, 20, GRAY);
        
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}
