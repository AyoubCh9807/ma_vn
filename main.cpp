#include "iostream"
#include "raylib.h"
#include "vector"

#include <algorithm>
#include <sstream>
#include <string>
#include <string_view>

constexpr int SCREEN_WIDTH = 800;
constexpr int SCREEN_HEIGHT = 600;

enum class Screen { MainMenu, Dialogue };

void DrawWrappedText(const std::string &text, Rectangle bounds, float pad_x,
                     float pad_y, int font_size, int line_spacing,
                     Color color) {
  float max_width = bounds.width - pad_x * 2.0f;
  if (max_width <= 0.0f)
    return;

  float cursor_x = bounds.x + pad_x;
  float cursor_y = bounds.y + pad_y;
  float line_step = static_cast<float>(font_size + line_spacing);

  std::istringstream paragraphs(text);
  std::string paragraph;

  while (std::getline(paragraphs, paragraph, '\n')) {
    std::istringstream words(paragraph);
    std::string word;
    std::string current_line;

    while (words >> word) {
      std::string candidate =
          current_line.empty() ? word : current_line + " " + word;
      int candidate_width = MeasureText(candidate.c_str(), font_size);

      if (candidate_width <= static_cast<int>(max_width)) {
        current_line = candidate;
      } else {
        if (!current_line.empty()) {
          DrawText(current_line.c_str(), static_cast<int>(cursor_x),
                   static_cast<int>(cursor_y), font_size, color);
          cursor_y += line_step;
        }
        current_line = word;
      }
    }

    if (!current_line.empty()) {
      DrawText(current_line.c_str(), static_cast<int>(cursor_x),
               static_cast<int>(cursor_y), font_size, color);
      cursor_y += line_step;
    }
  }
}

int main() {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "My VN");
  SetTargetFPS(60);

  Texture2D atlas = LoadTexture("atlas.png");
  Texture2D terry = LoadTexture("terry.png");

  Screen current_screen = Screen::MainMenu;

  constexpr Rectangle play_btn_src = {139, 86, 343, 171};
  constexpr Rectangle settings_btn_src = {149, 290, 381, 171};
  constexpr Rectangle dialog_btn_src = {610, 66, 576, 390};
  constexpr Rectangle background_src = {0, 800, 2048, 1244};
  constexpr Rectangle background_dest = {0.0f, 0.0f,
                                         static_cast<float>(SCREEN_WIDTH),
                                         static_cast<float>(SCREEN_HEIGHT)};

  float btn_width = 220.0f;
  float play_btn_height =
      btn_width * (play_btn_src.height / play_btn_src.width);
  float settings_btn_height =
      btn_width * (settings_btn_src.height / settings_btn_src.width);
  float btn_x = (SCREEN_WIDTH - btn_width) * 0.5f;
  Rectangle play_btn_dest = {btn_x, 180.0f, btn_width, play_btn_height};
  Rectangle settings_btn_dest = {btn_x, 300.0f, btn_width, settings_btn_height};

  float dialog_width = SCREEN_WIDTH * 0.52f;
  float dialog_height = SCREEN_HEIGHT * 0.45f;
  Rectangle dialog_box = {(SCREEN_WIDTH - dialog_width) * 0.5f,
                          SCREEN_HEIGHT * 0.5f, dialog_width, dialog_height};

  const char *continue_prompt = "PRESS [SPACE] to continue";
  int prompt_font_size = 12;
  int prompt_width = MeasureText(continue_prompt, prompt_font_size);
  int prompt_x = (SCREEN_WIDTH - prompt_width) / 2;
  int prompt_y = 16;

  float terry_size = std::min(static_cast<float>(SCREEN_WIDTH),
                              static_cast<float>(SCREEN_HEIGHT));
  float terry_x = (SCREEN_WIDTH - terry_size + 500) * 0.5f;
  float terry_y = SCREEN_HEIGHT - terry_size + 100;
  Rectangle terry_src = {0.0f, 0.0f, 2048.0f, 2048.0f};
  Rectangle terry_dest = {terry_x, terry_y, terry_size, terry_size};

  std::vector<std::string_view> dialogue_texts = {
      "Name's Terry. You're standing right outside Blackbriar Manor—place has "
      "more traps than a rhythm course.",
      "Yeah, it's haunted. Floorboards groan, shadows move on their own, and "
      "the spikes don't care if you're spooky.",
      "I made a truce with the ghosts here. I keep things moving, and they "
      "don't throw furniture at my head.",
      "Watch the timing when you step inside. Stay on beat, mind the gaps, and "
      "don't blink around the hallway."};

  int current_text_index = 0;
  std::string current_active_text =
      std::string(dialogue_texts[current_text_index % dialogue_texts.size()]);

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    if (current_screen == Screen::MainMenu) {
      Vector2 mouse_pos = GetMousePosition();
      if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
          CheckCollisionPointRec(mouse_pos, play_btn_dest)) {
        current_screen = Screen::Dialogue;
      }
    } else if (current_screen == Screen::Dialogue) {
      if (IsKeyPressed(KEY_SPACE)) {
        if (current_text_index < dialogue_texts.size() - 1) {
          current_text_index++;
          current_active_text = std::string(
              dialogue_texts[current_text_index % dialogue_texts.size()]);
        }
      }
    }

    switch (current_screen) {
    case Screen::MainMenu: {
      DrawTexturePro(atlas, background_src, background_dest, {0.f, 0.f}, 0.f,
                     WHITE);
      DrawTexturePro(atlas, play_btn_src, play_btn_dest, {0.f, 0.f}, 0.f,
                     WHITE);
      DrawTexturePro(atlas, settings_btn_src, settings_btn_dest, {0.f, 0.f},
                     0.f, WHITE);
      break;
    }
    case Screen::Dialogue: {
      DrawTexturePro(atlas, background_src, background_dest, {0.f, 0.f}, 0.f,
                     WHITE);
      DrawTexturePro(terry, terry_src, terry_dest, {0.f, 0.f}, 0.f, WHITE);
      DrawTexturePro(atlas, dialog_btn_src, dialog_box, {0.f, 0.f}, 0.f, WHITE);
      DrawWrappedText(current_active_text.c_str(), dialog_box, 28.0f, 24.0f, 18,
                      6, BLACK);
      if (current_text_index < dialogue_texts.size() - 1) {
        DrawText(continue_prompt, prompt_x, prompt_y, prompt_font_size, WHITE);
      }
      break;
    }
    }

    EndDrawing();
  }

  UnloadTexture(terry);
  UnloadTexture(atlas);
  CloseWindow();
  return 0;
}
