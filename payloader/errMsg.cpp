#include "stdafx.h"
#include "errMsg.h"

// this file sucks, but im tired and just need this to work rn.

enum {
	CLICK_HERE,
	OK,
	CONTINUE,
	DEFAULT_DASH2, // 2 = 2 buttons
	FALLBACK_DASH2
} errBtn;

// Errors:

ERRMSG config_not_found = { // definitely a better way to do this...
	L"Fatal: Config file not found",
	L"Failed to load \"payloadercfg.ini\".\n\n"
	L"Please ensure the config file is "
	L"in the same directory as the payloader "
	L"XEX. This is usually \"BadUpdatePayload\" if "
	L"being launched from Bad Update.",
	1,
	NULL,
	0,
	XMB_ERRORICON
};

ERRMSG no_file_size = {
	L"Fatal: Config size unknown",
	L"Failed to retrieve file size of\n\"payloadercfg.ini\".\n\n"
	L"This error is most likely caused by "
	L"a corrupt file. Please replace the "
	L"file with a fresh one.",
	1,
	NULL,
	0,
	XMB_ERRORICON
};

ERRMSG file_too_big = {
	L"Fatal: Config too large",
	L"The file \"payloadercfg.ini\" is too large.\n\n"
	L"The configuration file must be under 4KB in "
	L"size to load properly. Please replace the file "
	L"with a smaller one.",
	1,
	NULL,
	0,
	XMB_ERRORICON
};

ERRMSG file_read_error = {
	L"Fatal: Can't read config",
	L"Failed to read \"payloadercfg.ini\".\n\n"
	L"This error is most likely caused by "
	L"a corrupt file. Please replace the "
	L"file with a fresh one.",
	1,
	NULL,
	0,
	XMB_ERRORICON
};

ERRMSG filesize_not_equal = {
	L"Fatal: Filesize doesn't match",
	L"The filesize of \"payloadercfg.ini\" does not match the amount of bytes read from it.\n\n"
	L"This error is most likely caused by "
	L"a corrupt file. Please replace the "
	L"file with a fresh one.",
	1,
	NULL,
	0,
	XMB_ERRORICON
};

ERRMSG config_file_wrong = {
	L"Fatal: Config file wrong",
	L"The provided \"payloadercfg.ini\" is wrong.\n\n"
	L"Please replace it with the correct file. "
	L"If you deleted the first line of the file, "
	L"that will also cause this error.",
	1,
	NULL,
	0,
	XMB_ERRORICON
};

ERRMSG signin_not_set = {
	L"noSignIn not set",
	L"The variable \"noSignIn\" was set to an invalid "
	L"value in the provided config. The default has been loaded.\n\n"
	L"Please set \"noSignIn\" to a valid option:\n\n"
	L"0 for FALSE\n"
	L"1 for TRUE\n\n"
	L"To suppress this warning, set \"noWarn\" to 1 in \"payloadercfg.ini\".",
	1,
	NULL,
	0,
	XMB_WARNINGICON
};

ERRMSG fallbackDefault_not_set = {
	L"fallbackDefault not set",
	L"The variable \"fallbackDefault\" was set to an invalid "
	L"value in the provided config. The default has been loaded.\n\n"
	L"Please set \"fallbackDefault\" to a valid option:\n\n"
	L"0 for FALSE\n"
	L"1 for TRUE\n\n"
	L"To suppress this warning, set \"noWarn\" to 1 in \"payloadercfg.ini\".",
	1,
	NULL,
	0,
	XMB_WARNINGICON
};

ERRMSG noWarn_not_set = {
	L"noWarn not set",
	L"The variable \"noWarn\" was set to an invalid "
	L"value in the provided config. The default has been loaded.\n\n"
	L"Please set \"noWarn\" to a valid option:\n\n"
	L"0 for FALSE\n"
	L"1 for TRUE\n\n"
	L"To suppress this warning, set \"noWarn\" to 1 in \"payloadercfg.ini\".",
	1,
	NULL,
	0,
	XMB_WARNINGICON
};

ERRMSG default_fallback_loaded = {
	L"Default payload loaded",
	L"The chosen payload path was not found. "
	L"Since \"fallbackDefault\" was set, the default path has been loaded.\n\n"
	L"You may load the default payload, or return to the dashboard.\n\n"
	L"To suppress this warning, set \"noWarn\" to 1 in \"payloadercfg.ini\".",
	2,
	NULL,
	0,
	XMB_WARNINGICON
};

ERRMSG payload_not_found = {
	L"Fatal: Payload not found",
	L"The chosen payload path was not found. "
	L"Since \"fallbackDefault\" was not set, the default path won't been loaded.\n\n"
	L"You will return to the dashboard.",
	1,
	NULL,
	0,
	XMB_ERRORICON
};

ERRMSG default_not_found = {
	L"Fatal: Payload not found",
	L"The default payload path was not found. "
	L"A fallback path cannot be loaded, since the default path is broken.\n\n"
	L"You will return to the dashboard.",
	1,
	NULL,
	0,
	XMB_ERRORICON
};

ERRMSG fallback_not_found = {
	L"Fatal: Payload not found",
	L"The chosen payload path was not found. "
	L"Since \"fallbackDefault\" was set, the default path was loaded, but was also incorrect.\n\n"
	L"A fallback path cannot be loaded, since the default path is broken.\n\n"
	L"You will return to the dashboard.\n\n",
	1,
	NULL,
	0,
	XMB_ERRORICON
};

ERRMSG emergency_fallback_loaded = {
	L"Emergency fallback loaded",
	L"You have chosen to load the emergency fallback. "
	L"The payload in \"USB:\\payloader\\fallback.xex\" will now launch.\n\n"
	L"You may load the fallback payload, or return to the dashboard.",
	2,
	NULL,
	0,
	XMB_WARNINGICON
};

ERRMSG emergency_fallback_failed = {
	L"Fatal: Emergency payload failed",
	L"The emergency fallback payload is missing. "
	L"Please place a valid payload in \"USB:\\payloader\\fallback.xex\".\n\n"
	L"You will return to the dashboard.",
	1,
	NULL,
	0,
	XMB_ERRORICON
};

ERRMSG create_directory_failed = {
	L"Fatal: Directory missing",
	L"Payloader failed to create the "
	L"directory required to launch payloads.\n\n"
	L"If you are running payloader from read only "
	L"storage, such as CD/DVD, payloader will not "
	L"function.",
	1,
	NULL,
	0,
	XMB_ERRORICON
};

ERRMSG invalid_error = {
	L"CONGRATULATIONS!",
	L"You found the secret error message!\n\n"
	L"I don't know how you got here, but you "
	L"did it! Click here to claim your prize!",
	1,
	NULL,
	0,
	XMB_ERRORICON
};


LPCWSTR* getBtnText(DWORD errNum) { // ...and this...
	LPCWSTR* btnText;

	switch (errNum) {
	case CLICK_HERE:
		btnText = (LPCWSTR*)malloc(sizeof(L"Click Here")); // 22
		*btnText = L"Click Here";
		break;
	case OK:
		btnText = (LPCWSTR*)malloc(sizeof(L"OK")); // 6
		*btnText = L"OK";
		break;
	case CONTINUE:
		btnText = (LPCWSTR*)malloc(sizeof(L"Continue"));
		*btnText = L"Continue";
		break;
	case DEFAULT_DASH2:
		btnText = (LPCWSTR*)malloc(sizeof(L"Load Default") + sizeof(L"Return to Dashboard"));
		*btnText = L"Load Default";
		*(btnText+1) = L"Return to Dashboard";
		break;
	case FALLBACK_DASH2:
		btnText = (LPCWSTR*)malloc(sizeof(L"Load Fallback") + sizeof(L"Return to Dashboard"));
		*btnText = L"Load Fallback";
		*(btnText+1) = L"Return to Dashboard";
		break;
	}
	return btnText;
}

DWORD showErrMsg(INT errCode) { // ...and this.
	ERRMSG err;

	switch (errCode) {
	case -1:
		err = config_not_found;
		err.btnText = getBtnText(OK);
		break;
	case -2:
		err = no_file_size;
		err.btnText = getBtnText(OK);
		break;
	case -3:
		err = file_too_big;
		err.btnText = getBtnText(OK);
		break;
	case -4:
		err = file_read_error;
		err.btnText = getBtnText(OK);
		break;
	case -5:
		err = filesize_not_equal;
		err.btnText = getBtnText(OK);
		break;
	case -6:
		err = config_file_wrong;
		err.btnText = getBtnText(OK);
		break;
	case 1:
		err = signin_not_set;
		err.btnText = getBtnText(CONTINUE);
		break;
	case 2:
		err = fallbackDefault_not_set;
		err.btnText = getBtnText(CONTINUE);
		break;
	case 3:
		err = noWarn_not_set;
		err.btnText = getBtnText(CONTINUE);
		break;
	case 4:
		err = default_fallback_loaded;
		err.btnText = getBtnText(DEFAULT_DASH2);
		break;
	case 5:
		err = payload_not_found;
		err.btnText = getBtnText(OK);
		break;
	case 6:
		err = default_not_found;
		err.btnText = getBtnText(OK);
		break;
	case 7:
		err = fallback_not_found;
		err.btnText = getBtnText(OK);
		break;
	case 8:
		err = emergency_fallback_loaded;
		err.btnText = getBtnText(FALLBACK_DASH2);
		break;
	case 9:
		err = emergency_fallback_failed;
		err.btnText = getBtnText(OK);
		break;
	case 10:
		err = create_directory_failed;
		err.btnText = getBtnText(OK);
		break;
	default:
		err = invalid_error;
		err.btnText = getBtnText(CLICK_HERE);
		break;
	} 

	MESSAGEBOX_RESULT option = {};
	XOVERLAPPED overlapped = {};

	if (XShowMessageBoxUI(XUSER_INDEX_ANY, err.msgTitle, err.msgText, err.btnNum, err.btnText, err.btnFocus, err.msgType, &option, &overlapped) == ERROR_IO_PENDING) {
		while (!XHasOverlappedIoCompleted(&overlapped)) Sleep(100);
	}

	free(err.btnText);

	Sleep(1000);

	return option.dwButtonPressed;
}