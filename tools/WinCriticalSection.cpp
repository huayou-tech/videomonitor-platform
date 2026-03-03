// WinCriticalSection.cpp: implementation of the WinCriticalSection class.
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "WinCriticalSection.h"


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
//=======================================
WinCriticalSection::WinCriticalSection()
{
	InitializeCriticalSection(&Section);
}
//=======================================
WinCriticalSection::~WinCriticalSection()
{
	DeleteCriticalSection(&Section);
}
//==========================================================
//==========================================================
