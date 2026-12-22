cmake_minimum_required(VERSION 3.10)

project(linemt5dxpluscmake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include/)

add_library(linemt5dxplus SHARED main.cpp
audio.cpp
bana.cpp
camera.cpp
gl.cpp
hasp.cpp
input.cpp
mq.cpp
net.cpp
nuinput.cpp
window.cpp
touch.cpp
realbana.cpp
respatch.cpp

shared/config.cpp
shared/gspatch.cpp
shared/input.cpp
shared/line.cpp
)

target_link_libraries(linemt5dxplus ${CMAKE_SOURCE_DIR}/lib/libSDL2.dll.a z opengl32 gdi32)