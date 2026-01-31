Setting Parameter Meanings:
	margin: How much gap to leave after speech ends (0.2 seconds is ideal).
	threshold: Audio sensitivity (4-5% is good if you speak quietly, 10% in very noisy environments).
	silent_speed: By setting to 99999, we completely remove silent sections (jump cut). If you want to "speed up but not remove", you can set this to 2.



Downloading auto-editor binary for your platform...
URL: https://github.com/WyattBlue/auto-editor/releases/download/29.3.1/auto-editor-windows-amd64.exe

message;

1. Where is it downloading to?
Auto-Editor downloads this small piece (binary file) needed for its engine to work into Windows' temporary application data (AppData) folder.

It's usually here: C:\Users\{userName}\AppData\Local\auto-editor\embed\29.3.1\

2. Will it download every time?
No, this is a ONE-TIME operation. The program checks if this file exists on the computer. If it does, it runs directly; if not (like when you're running it for the first time), it downloads it.

So:

If you process the same video again, it won't download.

Even if you restart your computer, it won't download.

⚠️ A Very Important "Portable" Warning
We created a "Portable" tool with you, but this download situation creates a small "First Run Requirement".

If you take this USB and plug it into a computer without internet (at the top of a mountain) where Auto-Editor has never run before, it might error because it can't download this file.

Solution: On the new computer you go to, just make sure you're connected to the internet the first time you run it. After you download that file once, you can turn off the internet and it will work forever.