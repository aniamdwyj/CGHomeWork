/*
This file was produced by 3D Exploration Plugin: CPP Export filter.

3D Exploration

Copyright (c) 1999-2000 X Dimension Software

WWW         http://www.xdsoft.com/explorer/
eMail       info@xdsoft.com
*/
#ifndef	_STANFORD_BUNNY_H_
#define	_STANFORD_BUNNY_H_

#ifdef _WIN32
#include <windows.h>
#endif

// 使用 GLAD 提供的 OpenGL 头文件
// 注意：确保在使用此头文件之前已经包含了 <glad/glad.h>
// 如果 GLAD 未定义，则包含它
#ifndef GLAD_VERSION_MAJOR
#include <glad/glad.h>
#endif


void DrawBunny();
void DrawBunnyWithTexture();


#endif	//_STANFORD_BUNNY_H_