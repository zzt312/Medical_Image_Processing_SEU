
// 11123270xxx.h: 11123270xxx 应用程序的主头文件
//
#pragma once

#ifndef __AFXWIN_H__
	#error "在包含此文件之前包含 'pch.h' 以生成 PCH"
#endif

#include "resource.h"       // 主符号


// CMy11123270xxxApp:
// 有关此类的实现，请参阅 11123270xxx.cpp
//

class CMy11123270xxxApp : public CWinApp
{
public:
	CMy11123270xxxApp() noexcept;


// 重写
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// 实现
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CMy11123270xxxApp theApp;
