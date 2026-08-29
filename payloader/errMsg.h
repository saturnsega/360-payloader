#include "stdafx.h"
// error messages to be displayed

typedef struct _ERRMSG {
	LPCWSTR msgTitle;
	LPCWSTR msgText;
	DWORD btnNum;
	LPCWSTR* btnText;
	DWORD btnFocus;
	DWORD msgType;
} ERRMSG;

LPCWSTR* getBtnText(DWORD errNum);

DWORD showErrMsg(INT errCode);