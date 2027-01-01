#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <settings.h>
#include <whack.h>

// Global Variables
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

// Structures

typedef enum{
  START_SCREEN,
  CHOOSE_GAME_SCREEN,
  WHACK_SCREEN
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
  Text *games;
  GameScreen logic;
  int number_of_games;
} ScreenLogic;

// Functions pre-declaration
void init_game();

void start_screen_draw();
void start_screen_collision();

void choose_game_draw();
void choose_game_collision();

static ScreenLogic screen = {0};

int main(){
  InitWindow(WINDOW_WIDTH,WINDOW_HEIGHT,"Intro");
  init_game();
  whack_init();

  while(!WindowShouldClose()){
    Vector2 mouse_hitbox = GetMousePosition();

    switch(screen.logic){
      case START_SCREEN:
      start_screen_collision(mouse_hitbox);
      break;

      case CHOOSE_GAME_SCREEN:
      choose_game_collision(mouse_hitbox);
      break;

      case WHACK_SCREEN:
      whack_update();
      break;
    }
    BeginDrawing();
    ClearBackground(BLACK);

    switch(screen.logic){
      case START_SCREEN:
      start_screen_draw();
      break;

      case CHOOSE_GAME_SCREEN:
      choose_game_draw();
      break;

      case WHACK_SCREEN:
      whack_draw();
      break;
    }

    
    EndDrawing();
  }
}

void init_game(){

  screen.logic = START_SCREEN;

  screen.title.text = "The Minimalist Split-Screen Game";
  screen.start.text = "Start";

  screen.games = malloc(number_of_games * sizeof(Text));

  // TODO: When I have the patience, i finish this. Probably when i manage to finish at least 3 games.It is working for 2 games btw.
  for(int i = 0; i < number_of_games; i++){
    screen.games[i].text = games_name[i];
    screen.games[i].font_size = 40;
    screen.games[i].size = MeasureText(screen.games[i].text,screen.games[i].font_size);
    if(i&1){
      int to_right = (WINDOW_WIDTH / (2 * number_of_games)) + (screen.games[i].size / 2);
      screen.games[i].position = (Vector2){WINDOW_WIDTH - to_right,WINDOW_HEIGHT / (2)};
    }
    else{
      int to_left = (WINDOW_WIDTH / (2 * number_of_games) - (screen.games[i].size / 2));
      screen.games[i].position = (Vector2){to_left,WINDOW_HEIGHT / (2)};
    }
    screen.games[i].collision = (Rectangle){screen.games[i].position.x,screen.games[i].position.y,screen.games[i].size,32};

  }

  screen.title.font_size = 40;
  screen.start.font_size = 40;
  
  screen.title.size = MeasureText(screen.title.text,screen.title.font_size);
  screen.start.size = MeasureText(screen.start.text,screen.start.font_size);

  screen.title.position = (Vector2){WINDOW_WIDTH / 2 - (screen.title.size / 2),100};
  screen.start.position = (Vector2){WINDOW_WIDTH / 2 - (screen.start.size / 2),WINDOW_HEIGHT - 150};

  screen.title.collision = (Rectangle){screen.title.position.x,screen.title.position.y,screen.title.size,32};
  screen.start.collision = (Rectangle){screen.start.position.x,screen.start.position.y,screen.start.size,32};
}


void start_screen_draw(){
  DrawText(screen.title.text,screen.title.position.x,screen.title.position.y,screen.title.font_size, WHITE);
  DrawText(screen.start.text,screen.start.position.x,screen.start.position.y,screen.title.font_size, WHITE);
}


void choose_game_draw(){
  for(int i = 0; i < number_of_games;i++){
    DrawText(screen.games[i].text,screen.games[i].position.x,screen.games[i].position.y,40,WHITE);
  }
}

void start_screen_collision(Vector2 mouse){
  if(CheckCollisionPointRec(mouse,screen.start.collision)){
    if(IsMouseButtonPressed(0)){
      screen.logic = CHOOSE_GAME_SCREEN;
    }
  };

  if(CheckCollisionPointRec(mouse,screen.title.collision)){
  }
}

void choose_game_collision(Vector2 mouse){
  for(int i = 0; i < number_of_games; i++){
    if(CheckCollisionPointRec(mouse,screen.games[i].collision)){
      if(IsMouseButtonPressed(0)){
        if(!(strcmp(screen.games[i].text,"Whack"))){
          screen.logic = WHACK_SCREEN;
        }
      }
    }
  }
}
