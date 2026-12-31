#include "local_screen.h"
#include "settings_screen.h"
#include "../platform/platform.h"
#include "theme.h"
#include <algorithm>
#include <cctype>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

namespace {
bool video_file(const std::string &name) {
 auto p=name.find_last_of('.');
 if(p==std::string::npos) return false;
 std::string ext=name.substr(p);
 for(char &c:ext) c=(char)std::tolower((unsigned char)c);
 return ext==".mp4" || ext==".mkv" || ext==".avi" || ext==".mpg" || ext==".mpeg" || ext==".m2ts" || ext==".mts" || ext==".ts" || ext==".m2t" || ext==".vob";
}
}

LocalScreen::LocalScreen(Fonts &fonts, Navigator &nav):fonts_(fonts),nav_(nav) {
 if(find_usb()) scan();
 else message_="USB drive not found. Connect a USB storage device.";
}

bool LocalScreen::find_usb() {
 // Discover USB mount points dynamically instead of assuming usb0 is present.
 DIR *mnt=opendir("/mnt");
 if(!mnt) {
  platform::log("KingPlayer: cannot open /mnt");
  return false;
 }
 struct dirent *de;
 while((de=readdir(mnt))) {
  std::string name=de->d_name;
  if(name.size()<3 || name.compare(0,3,"usb")!=0) continue;
  std::string path="/mnt/"+name;
  DIR *probe=opendir(path.c_str());
  if(probe) {
   closedir(probe);
   current_=path;
   closedir(mnt);
   platform::log("KingPlayer: USB mount found at %s",current_.c_str());
   return true;
  }
 }
 closedir(mnt);
 return false;
}

void LocalScreen::scan() {
 entries_.clear(); selected_=0; scroll_=0;
 DIR *d=opendir(current_.c_str());
 if(!d) {
  platform::log("KingPlayer: cannot open USB folder %s",current_.c_str());
  current_.clear();
  message_="USB drive not found. Reconnect the USB drive.";
  return;
 }
 message_.clear();
 struct dirent *de;
 while((de=readdir(d))) {
  std::string n=de->d_name;
  if(n=="." || n=="..") continue;
  std::string p=current_+"/"+n; struct stat st;
  if(stat(p.c_str(),&st)!=0) continue;
  if(S_ISDIR(st.st_mode) || (S_ISREG(st.st_mode)&&video_file(n)))
   entries_.push_back({n,p,S_ISDIR(st.st_mode)});
 }
 closedir(d);
 std::sort(entries_.begin(),entries_.end(),[](const Entry&a,const Entry&b){
  if(a.directory!=b.directory) return a.directory>b.directory;
  return a.name<b.name;
 });
 if(entries_.empty()) message_="No video files or folders found here.";
}

void LocalScreen::update(double dt, uint32_t pressed) {
 // Keep looking while no drive is mounted; this also handles USB insertion
 // after KingPlayer has already started.
 if(current_.empty()) {
  retry_timer_+=dt;
  if(retry_timer_>=1.5) {
   retry_timer_=0;
   if(find_usb()) scan();
  }
  if(pressed & platform::BUTTON_TRIANGLE) {
   if(find_usb()) scan();
  }
  if(pressed & platform::BUTTON_OPTIONS) {
   nav_.push(std::unique_ptr<Screen>(new SettingsScreen(fonts_,nav_)));
  }
  return;
 }

 if(pressed & platform::BUTTON_BACK) {
  if(current_.find("/mnt/usb")==0) {
   size_t pos=current_.find_last_of('/');
   std::string parent=current_.substr(0,pos);
   if(parent=="/mnt") {
    current_.clear();
    if(find_usb()) scan();
    else message_="USB drive not found. Reconnect the USB drive.";
   } else {current_=parent;scan();}
  }
  return;
 }
 if(pressed & platform::BUTTON_TRIANGLE) {
  scan();
  return;
 }
 if(pressed & platform::BUTTON_OPTIONS) {
  nav_.push(std::unique_ptr<Screen>(new SettingsScreen(fonts_,nav_)));
  return;
 }
 if(pressed & platform::BUTTON_UP) selected_=std::max(0,selected_-1);
 if(pressed & platform::BUTTON_DOWN) selected_=std::min((int)entries_.size()-1,selected_+1);
 if((pressed & platform::BUTTON_ACCEPT) && selected_>=0 && selected_<(int)entries_.size()) {
  Entry e=entries_[selected_];
  if(e.directory) {current_=e.path;scan();}
  else {
   PlayerScreen::Args a;
   a.local_file=true; a.local_path=e.path; a.title=e.name;
   for(const Entry &item:entries_) if(!item.directory) a.local_playlist.push_back(item.path);
   for(int i=0;i<(int)a.local_playlist.size();++i) if(a.local_playlist[i]==e.path) {a.local_index=i;break;}
   nav_.push(std::unique_ptr<Screen>(new PlayerScreen(fonts_,nav_,a)));
  }
 }
}

void LocalScreen::draw(Renderer &r) {
 const float W=1920;
 r.rect(0,0,W,1080,theme::BASE_100);
 r.text(fonts_.page_header,"KING PLAYER",100,105,theme::PRIMARY);
 r.text(fonts_.section,"USB VIDEO LIBRARY",100,175,theme::BASE_CONTENT);
 r.text(fonts_.small,current_.empty()?"USB storage":current_,100,225,theme::BASE_CONTENT_MUTED);
 if(!message_.empty()) r.text(fonts_.body,message_,100,330,theme::WARNING);
 const int visible=9;
 if(selected_>=visible) scroll_=(float)(selected_-visible+1);
 else if(selected_<scroll_) scroll_=(float)selected_;
 for(int i=0;i<(int)entries_.size();i++) {
  int row=i-(int)scroll_; if(row<0||row>=visible) continue;
  float y=270+row*78;
  bool active=i==selected_;
  r.rounded_rect(100,y-42,1720,62,14,active?theme::BASE_300:theme::BASE_200);
  std::string label=(entries_[i].directory?"▣  ":"▶  ")+entries_[i].name;
  const Color item_color = entries_[i].directory ? rgb(0xC77DFF) : (active ? theme::BASE_CONTENT : theme::BASE_CONTENT_MUTED);
  r.text(fonts_.body,fonts_.body.ellipsize(label,1640),135,y,item_color);
 }
 r.text(fonts_.small,"UP / DOWN   •   X Open   •   O Back   •   △ Refresh   •   OPTIONS Settings",100,1010,theme::BASE_CONTENT_MUTED);
}
