#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_SIZE 640
#define BOARD_SIZE 8
#define CELL_SIZE (WINDOW_SIZE / BOARD_SIZE)
#define RADIUS (CELL_SIZE / 2 - 5)

bool positionInBounds(int n, int row, int col) {
  return (row >= 0 && row < n && col >= 0 && col < n);
}

bool checkLegalInDirection(char board[][26], int n, int row, int col,
                           char colour, int dr, int dc) {
  char opponent = (colour == 'W') ? 'B' : 'W';
  int r = row + dr;
  int c = col + dc;
  if (!positionInBounds(n, r, c) || board[r][c] != opponent) return false;
  r += dr;
  c += dc;
  while (positionInBounds(n, r, c)) {
    if (board[r][c] == 'U') return false;
    if (board[r][c] == colour) return true;
    r += dr;
    c += dc;
  }
  return false;
}

bool validityofmove(char board[][26], int n, int row, int col, char colour) {
  if (board[row][col] != 'U') return false;
  for (int dr = -1; dr <= 1; dr++)
    for (int dc = -1; dc <= 1; dc++)
      if (!(dr == 0 && dc == 0))
        if (checkLegalInDirection(board, n, row, col, colour, dr, dc))
          return true;
  return false;
}

void drawCircle(SDL_Renderer* ren, int cx, int cy, int r) {
  for (int dy = -r; dy <= r; dy++) {
    int dx = (int)SDL_sqrt(r * r - dy * dy);
    SDL_RenderDrawLine(ren, cx - dx, cy + dy, cx + dx, cy + dy);
  }
}
void drawBoard(SDL_Renderer* ren) {
  SDL_SetRenderDrawColor(ren, 173, 216, 230, 255);  // light blue background
  SDL_RenderClear(ren);
  SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);  // white grid lines
  for (int i = 0; i <= BOARD_SIZE; i++) {
    int pos = i * CELL_SIZE;
    SDL_RenderDrawLine(ren, pos, 0, pos, WINDOW_SIZE);
    SDL_RenderDrawLine(ren, 0, pos, WINDOW_SIZE, pos);
  }
}

void drawPiece(SDL_Renderer* ren, int row, int col, char color) {
  int cx = col * CELL_SIZE + CELL_SIZE / 2;
  int cy = row * CELL_SIZE + CELL_SIZE / 2;
  if (color == 'W')
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);  // white piece
  else
    SDL_SetRenderDrawColor(ren, 0, 0, 139, 255);  // dark blue piece
  drawCircle(ren, cx, cy, RADIUS);
}

void drawAllPieces(SDL_Renderer* ren, char board[][26], int n) {
  for (int r = 0; r < n; r++)
    for (int c = 0; c < n; c++)
      if (board[r][c] == 'W' || board[r][c] == 'B')
        drawPiece(ren, r, c, board[r][c]);
}

int main(int argc, char* argv[]) {
  int n = 8;
  char board[26][26];
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++) board[i][j] = 'U';

  board[3][3] = 'W';
  board[4][4] = 'W';
  board[3][4] = 'B';
  board[4][3] = 'B';

  char turn = 'B';

  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    printf("SDL_Init error: %s\n", SDL_GetError());
    return 1;
  }

  SDL_Window* win =
      SDL_CreateWindow("Reversi", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, WINDOW_SIZE, WINDOW_SIZE, 0);

  SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);

  int running = 1;
  SDL_Event e;

  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT) running = 0;
      if (e.type == SDL_MOUSEBUTTONDOWN) {
        int col = e.button.x / CELL_SIZE;
        int row = e.button.y / CELL_SIZE;
        if (validityofmove(board, n, row, col, turn)) {
          board[row][col] = turn;
          for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -1; dc <= 1; dc++) {
              if (dr == 0 && dc == 0) continue;
              if (checkLegalInDirection(board, n, row, col, turn, dr, dc)) {
                int r = row + dr;
                int c = col + dc;
                while (board[r][c] != turn) {
                  board[r][c] = turn;
                  r += dr;
                  c += dc;
                }
              }
            }
          }
          turn = (turn == 'B') ? 'W' : 'B';
        }
      }
    }
    drawBoard(ren);
    drawAllPieces(ren, board, n);
    SDL_RenderPresent(ren);
  }

  SDL_DestroyRenderer(ren);
  SDL_DestroyWindow(win);
  SDL_Quit();
  return 0;
}