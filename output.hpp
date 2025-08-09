#pragma once

#include "listen.hpp"
extern "C"
{
  #include <wlroots-0.20/wlr/types/wlr_output.h>
}
class Screen 
{
public:

  static void screenCreate(void* data);


  ~Screen();

  bool isOutputForDesktop();
  bool configureRender();
  void attachListeners();

  //signals
  void destroy(void* data);
  void frame(void* data);
  void requestState(void* data);

  void recordInServer();
  void unrecordInServer();

private:
  
  Screen(wlr_output* output);

  wlr_output* _output;
  Listener<Screen> _on_destroy;
};
