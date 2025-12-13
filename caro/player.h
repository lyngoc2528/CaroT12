#pragma once

#include <SDL.h>
#include <SDL_ttf.h>
#include <SDL_image.h>
#include <string>
#include <vector>

using std::string;
using std::vector;

#include "header.h"
extern SDL_Renderer* renderer;
extern int SCREEN_WIDTH;
extern int SCREEN_HEIGHT;

extern int playGameSelection; // 0 = PvP, 1 = PvE easy, 2 = PvE hard
extern int currentState;
extern const int STATE_PvP;
extern const int STATE_PvE_easy;
extern const int STATE_PvE_hard;

extern void initBoard();
extern int winner;

extern void renderText(const std::string& text, int x, int y, SDL_Color color, TTF_Font* font);

// ---------------- Data structures ----------------
struct PlayerAvatar {
    SDL_Texture* texture = nullptr; // nếu null -> vẽ placeholder circle
    string id;                      // chuỗi id hoặc đường dẫn file
    int idx = -1;                   // index trong catalog
};

struct PlayerInfo {
    string name;
    PlayerAvatar avatar;
};

// ---------------- Global vars module ----------------
extern PlayerInfo player1;
extern PlayerInfo player2;

extern int nameInputStep;         // 0 = nhập P1, 1 = nhập P2, 2 = chọn avatar P1, 3 = chọn avatar P2
extern string currentInputName;
extern int maxNameLen;

// Avatar catalog
extern vector<PlayerAvatar> avatarCatalog;
extern int avatarCursorIndex;     // con trỏ khi chọn avatar

// Fonts used by this module (load via loadPlayerInputResources)
extern TTF_Font* pif_fontTitle;
extern TTF_Font* pif_fontInput;
extern TTF_Font* pif_fontSmall;

// Name history
extern vector<string> nameHistory;

// ---------------- Public API ----------------
// Load necessary fonts + avatar list (avatarPaths có thể là đường dẫn ảnh pixel 32/64)
bool loadPlayerInputResources(const string& fontTitlePath,
    const string& fontInputPath,
    const string& fontSmallPath,
    const vector<string>& avatarPaths);

// Giải phóng tài nguyên
void freePlayerInputResources();

// Start/stop SDL text input (gọi khi vào/ra màn nhập)
void startNameInput();
void stopNameInput();

// Render + Event (gọi trong main loop)
void renderPlayerNameInput();
void handleNameInputEvent(SDL_Event& e);

// Reset state
void resetNameInput();

// Avatar helpers
void loadAvatarFromPaths(const vector<string>& avatarPaths);
void freeAvatarCatalog();

// Name history helpers (simple file save/load)
bool saveNameHistoryToFile(const string& path);
bool loadNameHistoryFromFile(const string& path);

// Utility: set names programmatically
void setPlayerNames(const string& p1, const string& p2);
