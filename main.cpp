#include "globals.hpp"
#include <wayland-server-core.h>

extern "C"
{
#include <wlroots-0.20/wlr/util/log.h>
}

int main()
{
  wlr_log_init(WLR_DEBUG, nullptr);
  auto& server { Server::getServer() };
  server.attachListeners();

  server.start();
}
