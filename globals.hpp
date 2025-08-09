#pragma once

#include "listen.hpp"
#include "output.hpp"
#include <functional>
#include <list>
#include <wayland-server-core.h>
#include <wayland-server.h>


extern "C"
{
  #include <wlroots-0.20/wlr/backend.h>
  #include <wlroots-0.20/wlr/types/wlr_output.h>
  #include <wlroots-0.20/wlr/render/allocator.h>
  #include <wlroots-0.20/wlr/types/wlr_xdg_shell.h>
  #include "wlr_scene_cpp.h"
}

class Server 
{
public:

  Server();
  ~Server();

  void createGlobals();
  void attachListeners();
  void start();

  wl_display* display;
  wl_event_loop* loop;

  static Server& getServer();

  bool attachSubSystem(wlr_output* output);
  wlr_scene_output* generateSceneOutput(wlr_output* output);
  wlr_scene_output* getSceneOutputOf(wlr_output* output);

private:

  wlr_backend* _backend;
  wlr_renderer* _renderer;
  wlr_allocator* _allocator;
  wlr_compositor* _compositor;
  wlr_xdg_shell* _xdg_shell;
  wlr_scene* _scene; 

  wlr_output_layout* _output_layout;

  //listeners
  Listener<Screen> _on_new_output;

  std::list<Screen*>_screens;
  
  static constexpr int wlr_compositor_version = 5;

  friend void Screen::recordInServer();
  friend void Screen::unrecordInServer();
};
