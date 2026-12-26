#include <raylib.h>

// Global Variables
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

// Functions pre-declaration
void draw();


int main(){
  InitWindow(WINDOW_WIDTH,WINDOW_HEIGHT,"Intro");
  while(!WindowShouldClose()){
    BeginDrawing();
    ClearBackground(BLACK);
    draw();
    EndDrawing();
  }
}


void draw(){
  int x = MeasureText("The Minimalist Split-Screen Game",40);
  DrawText("The Minimalist Split-Screen Game", WINDOW_WIDTH / 2 - (x / 2), 100, 40, WHITE);
  x = MeasureText("Start",40);
  DrawText("Start", WINDOW_WIDTH / 2 - (x / 2), WINDOW_HEIGHT - 150, 40, WHITE);


}
