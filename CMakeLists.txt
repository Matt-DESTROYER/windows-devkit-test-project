cmake_minimum_required(VERSION 3.24)

project(ArcadeGame
	VERSION 0.1.0
	DESCRIPTION "A small 2D arcade game"
	LANGUAGES C
)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(SDL3 CONFIG REQUIRED COMPONENTS SDL3-static)
find_package(PNG REQUIRED)
find_package(Freetype REQUIRED)

add_executable(arcade-game
	src/main.c
	src/game.c
	src/player.c
	src/texture.c
	src/miniaudio.c
	src/font.c
	src/audio.c
)

target_include_directories(arcade-game
	PRIVATE
		${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(arcade-game
	PRIVATE
		SDL3::SDL3-static
		PNG::PNG
		Freetype::Freetype
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|CLANG")
	target_link_options(arcade-game PRIVATE
		-static
	)

	target_compile_options(arcade-game PRIVATE
		-Wall
		-Wextra
		-Wpedantic
		-O2
	)
endif()

# disable console
if(WIN32 AND CMAKE_C_COMPILER_ID STREQUAL "GNU")
#	target_link_options(arcade-game PRIVATE
#		-mwindows
#	)
endif()
