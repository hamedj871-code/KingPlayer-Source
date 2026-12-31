// Platform layer: window + GPU context, controller input, time, files, logs.
// Implemented by platform_ps4.cpp (Piglet, scePad) and platform_desktop.cpp
// (SDL2 + OpenGL ES 2). Everything above this layer is shared.
#pragma once

#ifndef APP_VERSION
#define APP_VERSION "dev" // set from the VERSION file by CMake / Makefile.ps4
#endif

#include <cstdint>
#include <string>

namespace platform {

// Logical buttons (bit flags), mapped from the DualShock 4 or keyboard/gamepad.
enum Button : uint32_t {
	BUTTON_UP = 1u << 0,
	BUTTON_DOWN = 1u << 1,
	BUTTON_LEFT = 1u << 2,
	BUTTON_RIGHT = 1u << 3,
	BUTTON_ACCEPT = 1u << 4, // Cross / Enter
	BUTTON_BACK = 1u << 5,   // Circle / Escape
	BUTTON_OPTIONS = 1u << 6,
	BUTTON_L1 = 1u << 7,     // previous tab (keyboard: Q / Page Up)
	BUTTON_R1 = 1u << 8,     // next tab (keyboard: E / Page Down)
	BUTTON_TRIANGLE = 1u << 9, // secondary action (keyboard: T)
	BUTTON_SQUARE = 1u << 10,  // menus such as Discover's filters (keyboard: F)
	BUTTON_L2 = 1u << 11,      // left trigger
	BUTTON_R2 = 1u << 12,      // right trigger
	DIRECTIONS = BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT,
};

enum ControllerKey : int {
	KEY_UP = 0, KEY_DOWN, KEY_LEFT, KEY_RIGHT,
	KEY_CROSS, KEY_CIRCLE, KEY_OPTIONS, KEY_L1, KEY_R1,
	KEY_TRIANGLE, KEY_SQUARE, KEY_L2, KEY_R2, KEY_L3, KEY_R3,
	CONTROLLER_KEY_COUNT
};

void set_controller_mapping(int key, uint32_t action);
uint32_t controller_mapping(int key);
void reset_controller_mapping();

bool init(int width, int height);
bool poll(uint32_t &held);
void present();
double now();
std::string asset_path(const std::string &relative);
void viewport(int &x, int &y, int &w, int &h);
void log(const char *fmt, ...);
std::string data_dir();
int64_t unix_time();
bool read_file(const std::string &path, std::string &out);
bool write_file(const std::string &path, const std::string &data);
bool remove_file(const std::string &path);

#if defined(STREMIO_PS4)
// GoldHEN process-level jailbreak, required to access /mnt/usbN outside
// the normal application filesystem sandbox. It affects this process only.
bool enable_usb_access();

// Loads libSceGnmDriver (AvPlayer's H.264 decoder needs it).
bool load_gnm_driver();
#endif

unsigned int load_program(const char *vertex_name, const char *fragment_name);
bool should_quit();

} // namespace platform
