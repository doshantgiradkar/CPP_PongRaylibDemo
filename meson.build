project('rayl_game', 'cpp', version: '0.0.1', license: 'MIT')

raylib_dep = dependency('raylib')

if get_option('debug')
  add_project_arguments('-DDEBUG_MODE', language: 'cpp')
endif

executable(
  'test_game',
  'src/game/main.cpp',
  'src/platform/linux/main_linux.cpp',
  dependencies: [raylib_dep],
)
