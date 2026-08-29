#include "stdafx.h"

// small payload launcher that runs payloader & allows for symlinks to be fully deleted

typedef struct _STRING {
	USHORT Length;
	USHORT MaximumLength;
	PCHAR Buffer;
} STRING;

// Vars

INT mountDevice;
CHAR payloadPath[129];
CHAR payloadXEX[133];


extern "C" VOID __stdcall RtlInitAnsiString(STRING*, LPCSTR);
extern "C" INT __stdcall ObCreateSymbolicLink(STRING*, STRING*);

VOID createSymLink() {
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

	ObCreateSymbolicLink(&targetPath, &originalDevice);

	wsprintf(payloadXEX, "XEX:%s", payloadPath);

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

DWORD parsePath(LPSTR configBuf, DWORD filePtr, DWORD fileSize, BOOL isDefault) {
	INT mntDevice;
	CHAR path[129];
	
	if (filePtr + 5 < fileSize && strncmp(configBuf+filePtr, "Flash:", 6) == 0) mntDevice = 4;
	else if (filePtr + 3 < fileSize) {
		if (strncmp(configBuf+filePtr, "HDD:", 4) == 0) mntDevice = 0;
		else if (strncmp(configBuf+filePtr, "USB:", 4) == 0) mntDevice = 1;
		else if (strncmp(configBuf+filePtr, "MU0:", 4) == 0) mntDevice = 2;
		else if (strncmp(configBuf+filePtr, "MU1:", 4) == 0) mntDevice = 3;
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

	mountDevice = mntDevice;
	memcpy(payloadPath, path, 129);

	filePtr += pathLen;

	return filePtr;
}

INT loadAndParseConfig() {
	HANDLE cfg = CreateFile("GAME:\\runnercfg.ini", GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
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

	// parse

	DWORD filePtr = 0;
	
	parsePath(configBuf, filePtr, fileSize, FALSE);

	return 0;
}

VOID __cdecl main()
{
	if (loadAndParseConfig() != 0 || mountDevice == 5) return;

	createSymLink();

	if (doesFileOrDirectoryExist(payloadXEX, FALSE)) XLaunchNewImage(payloadXEX, 0);

	XLaunchNewImage(XLAUNCH_KEYWORD_DASH, 0);
}

