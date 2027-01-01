#include <raylib.h>

// Structures
typedef enum { UP, DOWN, LEFT, RIGHT, CENTER, NONE } PlayerPos;

typedef struct {
  double duration;
  double start_time;
  bool active;
  bool now;
} Timer;

typedef struct {
  short direction;
  short old_direction;
  short life;
  Vector2 pos;
  float radius;
  Color color;
} Player;

typedef struct {
  short direction;
  Vector2 startPos;
  Vector2 endPos;
  float thick;
  Color color;
} Line;

// Local Variables

// System Wide
static short WINDOW_WIDTH = 800;
static short WINDOW_HEIGHT = 600;

static bool win = false;

// Players
static Player player1 = {0};

static Player player2 = {0};

// Timers
static Timer player1_move_timer = {0};

static Timer player2_move_timer = {0};
static Timer player2_attack_timer = {0};
static bool p2ismoving = false;
static bool p2afk = false;
static double p2now = 1000;
static double p2_disapper_cooldown = 0.3;


// Extras
static Line player1line = {0};

// Functions Declaration
void whack_init(void);

void whack_draw(void);
static void draw_player1_line(void);
static void draw_life(void);

static void input(void);

static void attack(void);
static void player2_attack(void);

static void all_timers(void);

static void update_player1_move_timer(void);
static void activate_player1_move_timer(void);
static void deactivate_player1_move_timer(void);

static void update_player2_move_timer(void);
static void activate_player2_move_timer(void);
static void deactivate_player2_move_timer(void);

static void update_player2_attack_timer(void);
static void activate_player2_attack_timer(void);
static void deactivate_player2_attack_timer(void);

static void change_player2(void);
static void check_player2_afk(void);
static void check_win(void);

void whack_init() {
  player1.direction = NONE;
  player1.old_direction = NONE;
  player1.pos = (Vector2){WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2};
  player1.radius = 20;
  player1.color = BLUE;
  player1.life = 16;

  player1_move_timer.active = false;
  player1_move_timer.duration = 0.2;
  player1_move_timer.start_time = 0;

  player2.direction = NONE;
  player2.old_direction = NONE;
  player2.pos =
      (Vector2){(WINDOW_WIDTH / 2), (WINDOW_HEIGHT / 2) - (player1.radius * 4)};
  player2.radius = 20;
  player2.color = RED;
  player2.life = 16;

  player2_move_timer.active = false;
  player2_move_timer.duration = 0.2;
  player2_move_timer.start_time = 0;

  player2_attack_timer.active = false;
  player2_attack_timer.duration = 0.4;
  player2_attack_timer.start_time = 0;

  player1line.color = WHITE;
  player1line.thick = 3;
  player1line.direction = NONE;
}

static void check_win() {
  if (player1.life <= 0 || player2.life <= 0) {
    win = true;
  }
}
void whack_update() {
    if (!win) {
      input();
      all_timers();
    }
    check_win();
}

void whack_draw() {
  if (!win) {
    if (player2.direction != NONE) {
      DrawCircleV(player2.pos, player2.radius, player2.color);
    }
    DrawCircleV(player1.pos, player1.radius, player1.color);
    DrawLineEx(player1line.startPos, player1line.endPos, player1line.thick,
               player1line.color);
    draw_life();
  } else {
    if (player2.life <= 0) {
      int x = MeasureText("PLAYER 1 WINS!", 40);
      DrawText("PLAYER 1 WINS!", WINDOW_WIDTH / 2 - (x / 2),
               WINDOW_HEIGHT / 2 - 20, 40, player1.color);
    } else if (player1.life <= 0) {
      int x = MeasureText("PLAYER 2 WINS!", 40);
      DrawText("PLAYER 2 WINS!", WINDOW_WIDTH / 2 - (x / 2),
               WINDOW_HEIGHT / 2 - 20, 40, player2.color);
    }
  }
}

static void draw_life() {
  for (int i = 0; i < player1.life; i++) {
    DrawRectangleV((Vector2){20 + (20 * i), 20}, (Vector2){10, 20},
                   player1.color);
  }
  for (int i = 0; i < player2.life; i++) {
    DrawRectangleV((Vector2){(WINDOW_WIDTH - 20) - (20 * i), 20},
                   (Vector2){10, 20}, player2.color);
  }
}

static void draw_player1_line() {
  switch (player1.direction) {
  case UP:
    player1line.startPos =
        (Vector2){player1.pos.x, player1.pos.y - player1.radius};
    player1line.endPos =
        (Vector2){player1.pos.x, player1.pos.y - (player1.radius * 3)};
    player1line.direction = UP;
    break;
  case DOWN:
    player1line.startPos =
        (Vector2){player1.pos.x, player1.pos.y + player1.radius};
    player1line.endPos =
        (Vector2){player1.pos.x, player1.pos.y + player1.radius * 3};
    player1line.direction = DOWN;
    break;
  case RIGHT:
    player1line.startPos =
        (Vector2){player1.pos.x + player1.radius, player1.pos.y};
    player1line.endPos =
        (Vector2){player1.pos.x + player1.radius * 3, player1.pos.y};
    player1line.direction = RIGHT;
    break;
  case LEFT:
    player1line.startPos =
        (Vector2){player1.pos.x - player1.radius, player1.pos.y};
    player1line.endPos =
        (Vector2){player1.pos.x - player1.radius * 3, player1.pos.y};
    player1line.direction = LEFT;
    break;
  }
}

static void change_player2() {
  switch (player2.old_direction) {
  case UP:
    player2.pos = (Vector2){(WINDOW_WIDTH / 2),
                            (WINDOW_HEIGHT / 2) - (player1.radius * 4)};
    player2.direction = UP;
    break;
  case DOWN:
    player2.pos = (Vector2){(WINDOW_WIDTH / 2),
                            (WINDOW_HEIGHT / 2) + (player1.radius * 4)};
    player2.direction = DOWN;
    break;
  case RIGHT:
    player2.pos =
        (Vector2){(WINDOW_WIDTH / 2) + player1.radius * 4, WINDOW_HEIGHT / 2};
    player2.direction = RIGHT;
    break;
  case LEFT:
    player2.pos =
        (Vector2){(WINDOW_WIDTH / 2) - player1.radius * 4, WINDOW_HEIGHT / 2};
    player2.direction = LEFT;
    break;
  case NONE:
  }
}

static void input() {

  bool player1_up_pressed = IsKeyPressed(KEY_UP);
  bool player1_down_pressed = IsKeyPressed(KEY_DOWN);
  bool player1_right_pressed = IsKeyPressed(KEY_RIGHT);
  bool player1_left_pressed = IsKeyPressed(KEY_LEFT);
  bool player2_up_pressed = IsKeyDown('W');
  bool player2_down_pressed = IsKeyDown('S');
  bool player2_right_pressed = IsKeyDown('D');
  bool player2_left_pressed = IsKeyDown('A');

  // player1 input
  if (player1_up_pressed) {
    player1.direction = UP;
    activate_player1_move_timer();
  } else if (player1_down_pressed) {
    player1.direction = DOWN;
    activate_player1_move_timer();
  } else if (player1_right_pressed) {
    player1.direction = RIGHT;
    activate_player1_move_timer();

  } else if (player1_left_pressed) {
    player1.direction = LEFT;
    activate_player1_move_timer();
  }
  // player2 input;
  if (player2_move_timer.active == false) {
    if (player2_up_pressed) {
      p2ismoving = true;
      player2.old_direction = UP;
      p2now = GetTime();
      activate_player2_move_timer();

    } else if (player2_down_pressed) {
      p2ismoving = true;
      player2.old_direction = DOWN;
      p2now = GetTime();
      activate_player2_move_timer();

    } else if (player2_right_pressed) {
      p2ismoving = true;
      player2.old_direction = RIGHT;
      p2now = GetTime();
      activate_player2_move_timer();

    } else if (player2_left_pressed) {
      p2ismoving = true;
      player2.old_direction = LEFT;
      p2now = GetTime();
      activate_player2_move_timer();
    } else {
      p2ismoving = false;
    }
  }
  attack();
}

static void player1_attack() {
  if (player1line.direction == player2.direction && IsKeyPressed(KEY_SPACE) &&
      player1line.direction != NONE) {
    player2.life -= 2;
  }
}

static void attack() {
  player1_attack();
  player2_attack();
}

static void all_timers() {
  update_player1_move_timer();
  update_player2_move_timer();
  update_player2_attack_timer();
  check_player2_afk();
}

static void activate_player1_move_timer() {
  player1_move_timer.active = true;
  player1_move_timer.start_time = GetTime();
}

static void deactivate_player1_move_timer() {
  player1_move_timer.active = false;
  player1_move_timer.start_time = 0;
}

static void update_player1_move_timer() {
  if (player1_move_timer.active) {
    if (GetTime() - player1_move_timer.start_time >=
        player1_move_timer.duration) {
      draw_player1_line();
      deactivate_player1_move_timer();
    }
  }
}

static void activate_player2_attack_timer() {
  player2_attack_timer.active = true;
  player2_attack_timer.start_time = GetTime();
}

static void deactivate_player2_attack_timer() {
  player2_attack_timer.active = false;
  player2_attack_timer.start_time = 0;
}

static void update_player2_attack_timer() {
  if (player2_attack_timer.active) {
    if (GetTime() - player2_attack_timer.start_time >=
        player2_attack_timer.duration) {
      player1.life--;
      deactivate_player2_attack_timer();
    }
  }
}

static void activate_player2_move_timer() {
  player2_move_timer.active = true;
  player2_move_timer.start_time = GetTime();
}

static void deactivate_player2_move_timer() {
  player2_move_timer.active = false;
  player2_move_timer.start_time = 0;
}

static void update_player2_move_timer() {
  if (player2_move_timer.active) {
    if (GetTime() - player2_move_timer.start_time >=
        player2_move_timer.duration) {
      change_player2();
      deactivate_player2_move_timer();
    }
  }
}

static void check_player2_afk() {
  if (GetTime() - p2now >= p2_disapper_cooldown) {
    player2.direction = NONE;
  }
}

static void player2_attack() {
  if (p2ismoving) {
    if (player2_attack_timer.active == false) {
      activate_player2_attack_timer();
    }
    if (player2.direction != player2.old_direction) {
      deactivate_player2_attack_timer();
    }
  } else {
    deactivate_player2_attack_timer();
  }
}
