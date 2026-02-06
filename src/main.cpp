#include "Ball.h"
#include "Pong.h"
#include "constants.h"
#include <raylib.h>
#include <raymath.h>

void handleCollision(Ball &ball1, Ball &ball2);

Pong leftPong = Pong(false, {120, 425, 20, 100}, {{0, 0}, 10, BLACK, 130, 425},
                     {{0, 0}, 10, BLACK, 130, 475}, 0);
Pong rightPong =
    Pong(true, {1460, 425, 20, 100}, {{0, 0}, 10, BLACK, 1470, 425},
         {{0, 0}, 10, BLACK, 1470, 475}, 0);
Ball ball = Ball(
    {500, 250}, 15, BLACK,
    (constants::mainBox.y + constants::mainBox.height - constants::mainBox.y) /
        2,
    constants::screenHeight / 2);

int main() {

  SetConfigFlags(FLAG_MSAA_4X_HINT);
  InitWindow(constants::screenWidth, constants::screenHeight, constants::title);
  SetWindowState(FLAG_WINDOW_RESIZABLE);
  SetTargetFPS(60);

  RenderTexture2D renderTexture =
      LoadRenderTexture(constants::screenWidth, constants::screenHeight);
  SetTextureFilter(renderTexture.texture, TEXTURE_FILTER_BILINEAR);
  while (!WindowShouldClose()) {
    float dt = GetFrameTime();

    if (IsKeyPressed(KEY_F)) {
      ToggleBorderlessWindowed();
    }
    if (IsKeyDown(KEY_W)) {
      leftPong.speed = -800;
    } else if (IsKeyDown(KEY_S)) {
      leftPong.speed = 800;
    } else {
      leftPong.speed = 0;
    }

    if (IsKeyDown(KEY_UP)) {
      rightPong.speed = -800;
    } else if (IsKeyDown(KEY_DOWN)) {
      rightPong.speed = 800;
    } else {
      rightPong.speed = 0;
    }

    if ((CheckCollisionCircleRec({ball.x, ball.y}, ball.radius,
                                 leftPong.rectangle))) {
      ball.speed.x *= -1.0;
    } else if (CheckCollisionCircles({ball.x, ball.y}, ball.radius,
                                     {leftPong.topBall.x, leftPong.topBall.y},
                                     leftPong.topBall.radius)) {
      handleCollision(leftPong.topBall, ball);

    } else if (CheckCollisionCircles(
                   {ball.x, ball.y}, ball.radius,
                   {leftPong.bottomBall.x, leftPong.bottomBall.y},
                   leftPong.bottomBall.radius)) {
      handleCollision(leftPong.bottomBall, ball);
    }

    if ((CheckCollisionCircleRec({ball.x, ball.y}, ball.radius,
                                 rightPong.rectangle))) {
      ball.speed.x *= -1.0f;
    } else if (CheckCollisionCircles({ball.x, ball.y}, ball.radius,
                                     {rightPong.topBall.x, rightPong.topBall.y},
                                     rightPong.topBall.radius)) {
      handleCollision(rightPong.topBall, ball);

    } else if (CheckCollisionCircles(
                   {ball.x, ball.y}, ball.radius,
                   {rightPong.bottomBall.x, rightPong.bottomBall.y},
                   rightPong.bottomBall.radius)) {
      handleCollision(rightPong.bottomBall, ball);
    }
    BeginTextureMode(renderTexture);
    ClearBackground(RAYWHITE);
    DrawRectangleLinesEx(constants::mainBox, 10, BLACK);

    ball.update(dt);
    leftPong.update(dt);
    rightPong.update(dt);
    EndTextureMode();

    BeginDrawing();
    ClearBackground(BLACK);
    DrawTexturePro(renderTexture.texture,
                   Rectangle{0, 0,
                             static_cast<float>(renderTexture.texture.width),
                             -static_cast<float>(renderTexture.texture.height)},
                   Rectangle{0, 0, static_cast<float>(GetScreenWidth()),
                             static_cast<float>(GetScreenHeight())},
                   Vector2{0, 0}, 0, WHITE);
    EndDrawing();
  }
  UnloadRenderTexture(renderTexture);
  CloseWindow();
  return 0;
}

void handleCollision(Ball &ball1, Ball &ball2) {
  Vector2 delta = Vector2Subtract(ball2.position, ball1.position);
  float dist = Vector2Length(delta);
  float minDist = ball1.radius + ball2.radius;

  // No collision
  if (dist >= minDist)
    return;

  // Prevent divide by zero
  if (dist < 0.0001f) {
    delta.x = 1.0f;
    delta.y = 0.0f;
    dist = 0.0001f;
  }

  Vector2 n = Vector2Scale(delta, 1.0f / dist); // normalize

  // Relative velocity (ball2 relative to ball1)
  Vector2 relVel = Vector2Subtract(ball2.speed, ball1.speed);
  float vDotN = Vector2DotProduct(relVel, n);

  // Moving apart already
  if (vDotN >= 0.0f)
    return;

  // Elastic collision response (assuming ball1 is static/very heavy)
  ball2.speed = Vector2Subtract(ball2.speed, Vector2Scale(n, 2.0f * vDotN));

  // Guaranteed separation: push completely out
  float penetration = minDist - dist;
  ball2.position =
      Vector2Add(ball2.position, Vector2Scale(n, penetration + 0.1f));
}
