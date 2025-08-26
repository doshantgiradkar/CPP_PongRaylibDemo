project('rayl_game', 'cpp', version: '0.0.1', license: 'MIT')

game_sources = [
  'src/game/main.cpp',
]

raylib_dep = dependency('raylib', fallback: ['raylib', 'raylib_dep'])

executable(
  'test_game',
  'src/game/main.cpp',
  'src/platform/linux/main_linux.cpp',
  dependencies: [raylib_dep],
)
