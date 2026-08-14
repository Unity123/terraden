cmake_minimum_required(VERSION 3.23)

project(Terraden)

add_executable(TERRA)

target_sources(TERRA
	PRIVATE
		src/main.c
		src/video.c
		src/mouse.c
		src/raycast.c
		src/trig.c
		src/debug.c
		src/palette.c
		src/txr.c
	PUBLIC
		FILE_SET HEADERS
		BASE_DIRS
			include
		FILES
			include/video.h
			include/mouse.h
			include/fixed.h
			include/raycast.h
			include/player.h
			include/trig.h
			include/debug.h
			include/palette.h
			include/txr.h
			include/sprite.h
)

add_custom_target(Textures ALL ./finaglehelper.sh)