# payloader

A simple payload launcher for Xbox 360.

## NOTICE:

**This does not block live!** If you don't understand what this means or the risks associated, ***stop reading and DO NOT USE OR DISTRIBUTE!***

## What is it?

Payloader acts like Dashlaunch, in that it can load multiple executable files depending on the button being pressed when launched. It's intended use case is for Bad Update systems, where only a single payload can be launched at a time.

## How to use it?

Payloader must be configured manually via the "payloadercfg.ini" file. A template config file is included in the released .zip file. Copy the .ini into the same directory as payloader when using on your console. More detailed instructions on configuration are included in the template file.

## What is "runner"?

Runner is an optional payload intended to load payloader from a directory other than BadUpdatePayload when used with Bad Update. It's only needed with certain configurations.

## Known Bugs:

Selecting "Return to dashboard" during Bad Update crashes. This option works fine after patches have been applied. Dunno why.

## Other info

**This is not safe to use online!** Disconnect your console from the internet before using, unless you have already loaded another payload that enables liveblock / are using JTAG/RGH. Only connect back online once liveblock has been enabled.

**THIS IS BETA SOFTWARE!** This is my first 360 project. The underlying code for the project is messy, and probably contains many bugs. If you don't need to load multiple payloads at a time, you'll probably be fine using either FreeMyXe or XeUnshackle instead.

**No AI was used to make this project.**

**About symlinks:** Bad Update uses a symlink (PAYLOAD:) to locate the files needed to operate. It doesn't delete this symlink after running the payload however, which could potentially cause issues after use. Payloader deletes this symlink after running to (hopefully) mitigate any issues this could cause, but it also uses a symlink of it's own to function (XEX:). This symlink can only be deleted if a payload is located via the "CUR:" device in the config, and as such, it is the recommended device to specify when setting payload paths. Any other device will function normally, but will not delete this symlink, potentially causing issues.

**Thank you to the Xbox 360 Homebrew Community!** There are too many names to list off, so I just want to give an overarching thanks to all those who helped make this console what it is today. Sincerely, Thank You!
