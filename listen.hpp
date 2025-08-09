#pragma once

#include <functional>
#include <wayland-server-core.h>
#include <wayland-server.h>
#include <wayland-util.h>
template<typename T>

class Listener 
{
public:

  Listener(std::function<void(void* data)> func, wl_signal* sig): _func(func), _sig(sig)
  {
    _wl.notify = &listen_helper;
  }

  // Listener(Listener&& other)
  // {
  //   _wl = other._wl;
  //   _sig = other._sig;
  //
  //   wl_list_init(&other._wl.link);
  // }
  //
  // Listener& operator=(Listener&& other)
  // {
  //   _wl = other._wl;
  //   _sig = other._sig;
  //
  //   wl_list_init(&other._wl.link);
  //
  //   return *this;
  // }

  Listener() = default;
  
  void activate()
  {
    wl_list_init(&_wl.link);
    wl_signal_add(_sig, &_wl);
  }

  ~Listener()
  {
    wl_list_remove(&_wl.link);
  }

  
     
private:
  
  std::function<void(void* data)> _func;
  wl_signal* _sig;
  wl_listener _wl;
  
  static void listen_helper(wl_listener* wl, void* data);
};

template<typename T>
void Listener<T>::listen_helper(wl_listener* wl_listener, void* data)
{
  Listener<T>* listener { wl_container_of(wl_listener, listener, _wl) };
  listener->_func(data);
}
