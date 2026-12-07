#pragma once
#include <Windows.h>

//---------------------------------------
//	定数宣言.
//---------------------------------------
const int FPS = 60;		//FPS(基準).
const int PWND_W = 576;	//ウィンドウの幅.
const int PWND_H = 768;	//ウィンドウの高さ.
const int WND_W	 = 1024;
const int WND_H  = 768; 


//---------------------------------------
//	構造体.
//---------------------------------------
typedef struct _GameWindow
{
	HWND	hWnd;		//ウィンドウハンドル.
	HDC		hScreenDC;	//バックバッファ.
	SIZE	size;		//サイズ.
	DWORD	dwFPS;		//FPS( Frame Per Second: フレーム / 秒 ).
	BOOL	isWndClose;	//ウィンドウ閉じてるか確認用.
} GameWindow;