#include "globals.hpp"
#include "listen.hpp"
#include "output.hpp"

#include <algorithm>
#include <cassert>
#include <utility>
#include <cstdlib>
#include <functional>
#include <print>
#include <string_view>
#include <wayland-server-core.h>
#include <wayland-util.h>

extern "C"
{
  #include <wlroots-0.20/wlr/types/wlr_compositor.h>
  #include <wlroots-0.20/wlr/types/wlr_output_layout.h>
}


Server& Server::getServer()
{
  static Server server {};
  return server; 
}

Server::Server()
{
  display = wl_display_create();  
  assert(display);

  loop = wl_display_get_event_loop(display);

  _backend = wlr_backend_autocreate(loop, nullptr);
  _renderer = wlr_renderer_autocreate(_backend);
  wlr_renderer_init_wl_display(_renderer, display);
  
  _allocator = wlr_allocator_autocreate(_backend, _renderer);
  _compositor = wlr_compositor_create(display, wlr_compositor_version, _renderer);

  _on_new_output = { Screen::screenCreate  ,&_backend->events.new_output};

  _scene = wlr_scene_create();


  const char* socket { wl_display_add_socket_auto(display) };
  assert(socket);

  assert(wlr_backend_start(_backend));
  setenv("WAYLAND_DISPLAY", socket, true);

  std::println("running on socket {}", socket);
}

Server::~Server()
{
  wl_display_destroy(display);
  wlr_renderer_destroy(_renderer);
  wlr_allocator_destroy(_allocator);

  wlr_output_layout_destroy(_output_layout);
  wlr_scene_node_destroy(&_scene->tree.node);
}

void Server::start()
{
  wlr_backend_start(_backend);
  wl_display_run(display);
}

void Server::createGlobals()
{
    
}

void Server::attachListeners()
{
  // static wl_listener l { .notify = just_print };
  // wl_signal_add(&_backend->events.new_output, &l);
  _on_new_output.activate();
}


bool Server::attachSubSystem(wlr_output* output)
{
  return wlr_output_init_render(output, _allocator, _renderer);
}


wlr_scene_output* Server::generateSceneOutput(wlr_output* output)
{
  return wlr_scene_output_create(_scene, output);
}

wlr_scene_output* Server::getSceneOutputOf(wlr_output* output)
{
  return wlr_scene_get_scene_output(_scene, output);
}
