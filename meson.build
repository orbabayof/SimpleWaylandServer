project(
  'SimpleWaylandServer',
  'cpp',
  version : '0.1',
  meson_version : '>= 1.3.0',
  default_options : ['warning_level=3', 'cpp_std=c++23'],
)

dependencies = [
  dependency('wlroots-0.20', version: ['>=0.20.0', '<0.21.0'], required: true),
  dependency('wayland-server'),
  dependency('xkbcommon'),
]

add_project_arguments('-DWLR_USE_UNSTABLE', language: 'cpp')

executable(
  'SimpleWaylandServer',
  'main.cpp',
  'globals.cpp',
  'output.cpp',
  install : true,
  dependencies : dependencies,
)

#-fsized-deallocation on Clang (plus -lstdc++_libbacktrace, of course, and maybe -no-pie).

