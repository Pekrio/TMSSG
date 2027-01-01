#include <raylib.h>
#include <stdio.h>

// Global Variables
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

// Structures

typedef enum{
  START_SCREEN,
  CHOOSE_GAME_SCREEN
} GameScreen;
typedef struct{
  char *text;
  int size;
  int font_size;
  Vector2 position;
  Rectangle collision;
} Text;

typedef struct{
  Text title;
  Text start;
} ScreenLogic;

// Functions pre-declaration
void draw();
void collision();
void init_game();

static ScreenLogic screen = {0};


void init_game(){

  screen.title.text = "The Minimalist Split-Screen Game";
  screen.start.text = "Start";

  screen.title.font_size = 40;
  screen.start.font_size = 40;
  
  screen.title.size = MeasureText(screen.title.text,screen.title.font_size);
  screen.start.size = MeasureText(screen.start.text,screen.start.font_size);

  screen.title.position = (Vector2){WINDOW_WIDTH / 2 - (screen.title.size / 2),100};
  screen.start.position = (Vector2){WINDOW_WIDTH / 2 - (screen.start.size / 2),WINDOW_HEIGHT - 150};

  screen.title.collision = (Rectangle){screen.title.position.x,screen.title.position.y,screen.title.size,32};
  screen.start.collision = (Rectangle){screen.start.position.x,screen.start.position.y,screen.start.size,32};
}

int main(){
  InitWindow(WINDOW_WIDTH,WINDOW_HEIGHT,"Intro");
  init_game();
  while(!WindowShouldClose()){
    collision();
    BeginDrawing();
    ClearBackground(BLACK);
    draw();
    EndDrawing();
  }
}


void draw(){
  // Drawing
  DrawText(screen.title.text,screen.title.position.x,screen.title.position.y,screen.title.font_size, WHITE);
  DrawText(screen.start.text,screen.start.position.x,screen.start.position.y,screen.title.font_size, WHITE);
}

void collision(){

  Vector2 mouse_hitbox = GetMousePosition();

  // Start collision;
  if(CheckCollisionPointRec(mouse_hitbox,screen.start.collision)){
    if(IsMouseButtonPressed(0)){
      printf("oi\n");
    }
  };

  if(CheckCollisionPointRec(mouse_hitbox,screen.title.collision)){
  }
}
