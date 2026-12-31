#pragma once
#include "screen.h"
#include "player_screen.h"
#include <string>
#include <vector>

class LocalScreen : public Screen {
public:
 LocalScreen(Fonts &fonts, Navigator &nav);
 void update(double dt, uint32_t pressed) override;
 void draw(Renderer &r) override;
private:
 struct Entry { std::string name, path; bool directory=false; };
 bool find_usb();
 void scan();
 Fonts &fonts_; Navigator &nav_;
 std::string current_, message_;
 std::vector<Entry> entries_;
 int selected_=0; float scroll_=0;
 double retry_timer_=0;
};
