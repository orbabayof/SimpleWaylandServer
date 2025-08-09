#include "output.hpp"
#include "globals.hpp"
#include "listen.hpp"
#include <ctime>
#include <functional>
#include <print>


void Screen::screenCreate(void* data)
{
  std::println("new output created");
  auto* output { static_cast<wlr_output*>(data) };
  auto* screen { new Screen(output) };

  if(!screen)
  {
    std::println("failed to allocate memory");
    return;
  }
  else if(!screen->isOutputForDesktop())
  {
    return;
  }

  if(!screen->configureRender())
  {
    std::println("could not init output renderer");
    return;
  }

  screen->attachListeners();
  screen->recordInServer();

  auto& server { Server::getServer() };
  
  server.generateSceneOutput(output);

}

Screen::~Screen()
{
  std::println("destroying screen");
  unrecordInServer();
}

bool Screen::isOutputForDesktop() { return !_output->non_desktop; }

bool Screen::configureRender()
{
  auto& server = Server::getServer();
  if(!server.attachSubSystem(_output))
    return false;

  //flip the output state to enabled
  wlr_output_state state;
  wlr_output_state_init(&state);
  wlr_output_state_set_enabled(&state, true);
  
  //set prefred mode if the option exists
  if(wlr_output_mode* 
      mode = wlr_output_preferred_mode(_output))
    wlr_output_state_set_mode(&state, mode);

  wlr_output_commit_state(_output, &state);
  wlr_output_state_finish(&state);
  
  return true;
}

Screen::Screen(wlr_output* output): _output(output) 
{
  _on_destroy = Listener<Screen>{
    std::bind(&Screen::destroy, this, std::placeholders::_1),
      &_output->events.destroy };
}

void Screen::attachListeners()
{ 
  _on_destroy.activate();
}

void Screen::destroy(void*)
{
  std::println("output destroyed");
  delete this;
}

void Screen::frame(void*)
{
  std::println("Screen::frame");
  auto& server { Server::getServer() };
  wlr_scene_output* scene_output { server.getSceneOutputOf(_output) };

  // Render the scene if needed and commit the output 
  wlr_scene_output_commit(scene_output, NULL);

  std::timespec now;
  clock_gettime(CLOCK_MONOTONIC,&now);
  wlr_scene_output_send_frame_done(scene_output, &now);
}

void Screen::requestState(void* data)
{
  std::println("Screen::requestState");
  auto* event { static_cast<const wlr_output_event_request_state*>(data) };
  wlr_output_commit_state(_output, event->state);
}

void Screen::recordInServer()
{
  auto& server { Server::getServer() };
  server._screens.emplace_back(this);
}

void Screen::unrecordInServer()
{
  auto& server { Server::getServer() };
  server._screens.remove(this);
}

