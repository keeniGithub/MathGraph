default:
	g++ src/main.cpp -g -o build/build.exe icon.res -L lib -l SDL3 -l SDL3_ttf -l SDL3_Image -Iheader -Iinclude -Iinclude/InSDL
	build/build.exe