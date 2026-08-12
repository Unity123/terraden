cmake_minimum_required(VERSION 3.23)

project(Terraden)

add_executable(TERRA)

target_sources(TERRA
	PRIVATE
		src/main.c
		src/video.c
		src/mouse.c
	PUBLIC
		FILE_SET HEADERS
		BASE_DIRS
			include
		FILES
			include/video.h
			include/mouse.h
)