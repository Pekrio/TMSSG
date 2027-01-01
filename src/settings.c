char games_name[][20] = {"Whack","Ping-Pong"};
int number_of_games = sizeof(games_name) / sizeof(games_name[0]);

int int_max(int a, int b){
  if(a > b){
    return a;
  }
  else{
    return b;
  }
}
