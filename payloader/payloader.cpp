#include "stdafx.h"
#include "errMsg.h"

// My first 360 homebrew!

// Set config vars

BOOL noSignIn = 2; // skip sign-in prompt when signed out, 2 = invalid set when error
BOOL fallbackDefault = 2; // if chosen config is broken, attempt to load default config, 2 = invalid set when error
BOOL noWarn = 2; // suppress non-fatal errors, 2 = invalid set when error

INT configToLoad = 0; // 0: default, 1: A, 2: B, 3: X, 4: Y, 5: LB, 6: RB
INT mountDevice = 5; // 0: HDD, 1: USB, 2: MU0, 3: MU1, 4: Flash, 5: Invalid; some error has occured, 6: Current Directory
CHAR payloadPath[129]; // path w/o symlink
CHAR payloadXEX[133]; // full path w/ symlink, pass to XLaunchNewImage

INT fallbackDevice = 5; // default mountDevice when not loading default entry
CHAR fallbackPath[129]; // default payloadPath when not loading default entry

// Read config & set attributes

DWORD parsePath(LPSTR configBuf, DWORD filePtr, DWORD fileSize, BOOL isDefault) {
	INT mntDevice;
	CHAR path[129];
	
	if (filePtr + 5 < fileSize && strncmp(configBuf+filePtr, "Flash:", 6) == 0) mntDevice = 4;
	else if (filePtr + 3 < fileSize) {
		if (strncmp(configBuf+filePtr, "HDD:", 4) == 0) mntDevice = 0;
		else if (strncmp(configBuf+filePtr, "USB:", 4) == 0) mntDevice = 1;
		else if (strncmp(configBuf+filePtr, "MU0:", 4) == 0) mntDevice = 2;
		else if (strncmp(configBuf+filePtr, "MU1:", 4) == 0) mntDevice = 3;
		else if (strncmp(configBuf+filePtr, "CUR:", 4) == 0) mntDevice = 6;
		else mntDevice = 5;
	}
	else mntDevice = 5;

	if (mntDevice == 4) filePtr += 6;
	else if (mntDevice != 5) filePtr += 4;

	DWORD pathLen = 0;

	while (filePtr < fileSize && strncmp(configBuf+filePtr, "\n", 1) != 0) {
		pathLen += 1;
		filePtr += 1;
	}

	filePtr -= pathLen;
	if (pathLen > 128) pathLen = 0;

	memcpy(path, configBuf+filePtr, pathLen);
	path[pathLen] = '\0';
	if (pathLen != 0) {
		if (path[pathLen-1] == '\r') path[pathLen-1] = '\0';
	}

	if (isDefault && configToLoad != 0) {
		fallbackDevice = mntDevice;
		memcpy(fallbackPath, path, 129);
	}
	else {
		mountDevice = mntDevice;
		memcpy(payloadPath, path, 129);
	}

	filePtr += pathLen;

	return filePtr;
}

INT loadAndParseConfig() {
	HANDLE cfg = CreateFile("GAME:\\payloadercfg.ini", GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (cfg == INVALID_HANDLE_VALUE) return -1;

	DWORD fileTooBig;
	DWORD fileSize = GetFileSize(cfg, &fileTooBig);
	if (fileSize == -1) return -2;
	if (fileSize >= 4096 || fileTooBig != 0) return -3;

	CHAR configBuf[4096];
	DWORD bytesRead;

	if (ReadFile(cfg, configBuf, fileSize, &bytesRead, NULL) == 0) return -4;
	if (bytesRead != fileSize) return -5;

	CloseHandle(cfg);

	// parse the file

	DWORD filePtr = 0;
	if (filePtr + 8 >= fileSize || strncmp(configBuf, "payloader", 9) != 0) return -6;

	filePtr += 9;

	while (filePtr < fileSize) {
		if (strncmp(configBuf+filePtr, "\n", 1) == 0) filePtr += 1;

		else if (strncmp(configBuf+filePtr, "#", 1) == 0) while (filePtr < fileSize && strncmp(configBuf+filePtr, "\n", 1) != 0) filePtr += 1;

		else {
			if (filePtr + 8 < fileSize && strncmp(configBuf+filePtr, "noSignin=", 9) == 0) {
				filePtr += 9;

				if (filePtr < fileSize) {
					if (strncmp(configBuf+filePtr, "0", 1) == 0) noSignIn = FALSE;
					else if (strncmp(configBuf+filePtr, "1", 1) == 0) noSignIn = TRUE;
					else noSignIn = 2;
				}

				filePtr += 1;
			}

			else if (filePtr + 15 < fileSize && strncmp(configBuf+filePtr, "fallbackDefault=", 16) == 0) {
				filePtr += 16;

				if (filePtr < fileSize) {
					if (strncmp(configBuf+filePtr, "0", 1) == 0) fallbackDefault = FALSE;
					else if (strncmp(configBuf+filePtr, "1", 1) == 0) fallbackDefault = TRUE;
					else fallbackDefault = 2;
				}

				filePtr += 1;
			}

			else if (filePtr + 6 < fileSize && strncmp(configBuf+filePtr, "noWarn=", 7) == 0) {
				filePtr += 7;

				if (filePtr < fileSize) {
					if (strncmp(configBuf+filePtr, "0", 1) == 0) noWarn = FALSE;
					else if (strncmp(configBuf+filePtr, "1", 1) == 0) noWarn = TRUE;
					else noWarn = 2;
				}

				filePtr += 1;
			}

			else if (filePtr + 7 < fileSize && strncmp(configBuf+filePtr, "default=", 8) == 0) filePtr = parsePath(configBuf, filePtr + 8, fileSize, TRUE);

			else if (filePtr + 1 < fileSize && strncmp(configBuf+filePtr, "A=", 2) == 0 && configToLoad == 1) filePtr = parsePath(configBuf, filePtr + 2, fileSize, FALSE);

			else if (filePtr + 1 < fileSize && strncmp(configBuf+filePtr, "B=", 2) == 0 && configToLoad == 2) filePtr = parsePath(configBuf, filePtr + 2, fileSize, FALSE);

			else if (filePtr + 1 < fileSize && strncmp(configBuf+filePtr, "X=", 2) == 0 && configToLoad == 3) filePtr = parsePath(configBuf, filePtr + 2, fileSize, FALSE);

			else if (filePtr + 1 < fileSize && strncmp(configBuf+filePtr, "Y=", 2) == 0 && configToLoad == 4) filePtr = parsePath(configBuf, filePtr + 2, fileSize, FALSE);

			else if (filePtr + 2 < fileSize && strncmp(configBuf+filePtr, "LB=", 3) == 0 && configToLoad == 5) filePtr = parsePath(configBuf, filePtr + 3, fileSize, FALSE);

			else if (filePtr + 2 < fileSize && strncmp(configBuf+filePtr, "RB=", 3) == 0 && configToLoad == 6) filePtr = parsePath(configBuf, filePtr + 3, fileSize, FALSE);

			else while (filePtr < fileSize && strncmp(configBuf+filePtr, "\n", 1) != 0) filePtr += 1; // i am the undisputed "else if" king.
		}
	}
	return 0;
}



typedef struct _STRING {
	USHORT Length;
	USHORT MaximumLength;
	LPSTR Buffer;
} STRING;

// thanks free60 wiki!

extern "C" VOID __stdcall RtlInitAnsiString(STRING*, LPCSTR);
extern "C" INT __stdcall ObCreateSymbolicLink(STRING*, STRING*);
extern "C" INT __stdcall ObDeleteSymbolicLink(STRING*);

VOID createSymLink() {
	if (mountDevice == 6) {
		wsprintf(payloadXEX, "GAME:%s", payloadPath);
		return;
	}

	STRING originalDevice;

	switch (mountDevice) {
	case 0:
		RtlInitAnsiString(&originalDevice, "\\Device\\Harddisk0\\Partition1");
		break;
	case 1:
		RtlInitAnsiString(&originalDevice, "\\Device\\Mass0");
		break;
	case 2:
		RtlInitAnsiString(&originalDevice, "\\Device\\Mu0");
		break;
	case 3:
		RtlInitAnsiString(&originalDevice, "\\Device\\Mu1");
		break;
	case 4:
		RtlInitAnsiString(&originalDevice, "\\Device\\Flash");
		break;
	}

	STRING targetPath;
	RtlInitAnsiString(&targetPath, "\\??\\XEX:");

	ObCreateSymbolicLink(&targetPath, &originalDevice); // why is this necessary?

	wsprintf(payloadXEX, "XEX:%s", payloadPath);

	return;
}

VOID deleteSymLink(LPCSTR link) {
	LPSTR* devicePath = (LPSTR*)malloc(sizeof(link) + 4);
	wsprintf(*devicePath, "\\??\\%s", link);
	
	STRING symLink;
	RtlInitAnsiString(&symLink, *devicePath);
	ObDeleteSymbolicLink(&symLink);

	free(devicePath);
}

VOID getInput() {
	XINPUT_STATE controller;

	if (XInputGetState(0, &controller) != ERROR_SUCCESS) return;

	WORD gamepad = controller.Gamepad.wButtons;

	if ((gamepad & XINPUT_GAMEPAD_A) != 0) configToLoad = 1;                    // A
	else if ((gamepad & XINPUT_GAMEPAD_B) != 0) configToLoad = 2;               // B
	else if ((gamepad & XINPUT_GAMEPAD_X) != 0) configToLoad = 3;               // X
	else if ((gamepad & XINPUT_GAMEPAD_Y) != 0) configToLoad = 4;               // Y
	else if ((gamepad & XINPUT_GAMEPAD_LEFT_SHOULDER) != 0) configToLoad = 5;   // LB
	else if ((gamepad & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0) configToLoad = 6;  // RB
	else if ((gamepad & XINPUT_GAMEPAD_DPAD_DOWN) != 0) configToLoad = 7;       // Emergency fallback
	else configToLoad = 0;                                                      // Default

	return;
}

BOOL doesFileOrDirectoryExist(LPCSTR path, BOOL isDirectory) {
	HANDLE test;

	if(isDirectory) test = CreateFile(path, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
	else test = CreateFile(path, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	if (test == INVALID_HANDLE_VALUE) return FALSE;
	
	CloseHandle(test);
	return TRUE;
}

VOID __cdecl main()
{
	deleteSymLink("PAYLOAD:"); // Bad Update cleanup
	deleteSymLink("XEX:");     // runner cleanup
	
	Sleep(1000); // give user time to input button

	// get inputs
	getInput();

	if (configToLoad == 7) {
		mountDevice = 1;
		strcpy(payloadPath, "\\payloader\\fallback.xex");

		createSymLink();

		if (doesFileOrDirectoryExist(payloadXEX, FALSE)) {
			if (showErrMsg(8) == 0) XLaunchNewImage(payloadXEX, 0);
			else {
				deleteSymLink("XEX:");
				XLaunchNewImage(XLAUNCH_KEYWORD_DEFAULT_APP, 0);
			}
		}

		showErrMsg(9);
		deleteSymLink("XEX:");
		XLaunchNewImage(XLAUNCH_KEYWORD_DEFAULT_APP, 0);
	}

	// parse cfg
	INT result = loadAndParseConfig();

	if (result != 0) {
		showErrMsg(result);
		XLaunchNewImage(XLAUNCH_KEYWORD_DEFAULT_APP, 0);
	}

	if (noSignIn == 2) {
		if (noWarn != TRUE) showErrMsg(1);
		noSignIn = FALSE;
	}
	if (fallbackDefault == 2) {
		if (noWarn != TRUE) showErrMsg(2);
		fallbackDefault = TRUE;
	}
	if (noWarn == 2) {
		showErrMsg(3);
		noWarn = FALSE;
	}

	if (!noSignIn) {
		if (XUserGetSigninState(0) == eXUserSigninState_NotSignedIn) {
			while (XUserGetSigninState(0) == eXUserSigninState_NotSignedIn) {
				Sleep(100);
				XShowSigninUI(1, 0);
			}
			Sleep(1000);
		}
	}

	// setup symlink

	if (mountDevice != 5) {
		createSymLink();

		if (doesFileOrDirectoryExist(payloadXEX, FALSE)) XLaunchNewImage(payloadXEX, 0);
	}

	// failure path

	if (!(fallbackDefault == FALSE || fallbackDevice == 5 || configToLoad == 0)) {
		mountDevice = fallbackDevice;
		memcpy(payloadPath, fallbackPath, 129);

		deleteSymLink("XEX:");
	
		createSymLink();

		if (doesFileOrDirectoryExist(payloadXEX, FALSE)) {
			if (noWarn == TRUE) XLaunchNewImage(payloadXEX, 0);
			else {
				if (showErrMsg(4) == 0) XLaunchNewImage(payloadXEX, 0);
				else {
					deleteSymLink("XEX:");
					XLaunchNewImage(XLAUNCH_KEYWORD_DEFAULT_APP, 0);
				}
			}
		}
	}

	if (fallbackDefault == FALSE && configToLoad != 0) showErrMsg(5); // show std err
	else if (configToLoad == 0) showErrMsg(6); // tried to load default and failed
	else showErrMsg(7); // tried to load something else, failed, and default failed

	deleteSymLink("XEX:");

	XLaunchNewImage(XLAUNCH_KEYWORD_DEFAULT_APP, 0);
}
