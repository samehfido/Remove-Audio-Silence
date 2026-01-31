# AutoJumper C++ Conversion - Build Instructions

## Prerequisites

1. **Visual Studio 2022** (or newer) with C++ support installed
2. **CMake** (optional, for CMake-based builds)
3. **nlohmann/json library** (header-only)

## Setup nlohmann/json

The C++ version uses the `nlohmann/json` library for JSON parsing. Follow these steps:

### Option 1: Using vcpkg (Recommended)

```bash
# Install vcpkg if you haven't already
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\vcpkg integrate install

# Install nlohmann-json
.\vcpkg install nlohmann-json:x64-windows
```

Then, modify `AutoJumper.vcxproj` to include vcpkg settings.

### Option 2: Manual Setup

1. Download `json.hpp` from https://github.com/nlohmann/json/releases
2. Create an `include/nlohmann/` directory in your project
3. Place `json.hpp` in `include/nlohmann/json.hpp`

## Compilation Methods

### Method 1: Visual Studio (Easiest)

1. Open `AutoJumper.sln` in Visual Studio 2022
2. Build menu → Build Solution (or press Ctrl+Shift+B)
3. The executable will be in `bin/Release/AutoJumper.exe` or `bin/Debug/AutoJumper.exe`

### Method 2: CMake

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

### Method 3: Command Line (MSVC)

```bash
# Open Developer Command Prompt for Visual Studio
cl.exe /std:c++17 /EHsc /I"include" main.cpp /link /OUT:AutoJumper.exe
```

## Features

- ✅ Fully portable C++ console application
- ✅ Reads settings from `settings.json`
- ✅ Batch processes videos in the `input/` folder
- ✅ Automatically creates output folders
- ✅ Supports multiple formats: MP4, MOV, MKV, AVI, MP3, WAV
- ✅ Uses auto-editor CLI for processing

## Usage

1. Place the compiled `AutoJumper.exe` in your project directory
2. Ensure `Library/ffmpeg.exe` exists
3. Run `AutoJumper.exe`
4. Add video files to the `input/` folder
5. Processed files will appear in the `output/` folder with `_AutoJumped` suffix

## Key Differences from Python Version

| Feature | Python | C++ |
|---------|--------|-----|
| Dependencies | Python 3.x + pip packages | C++ compiler + nlohmann/json |
| Startup Time | Slower (Python interpreter) | Faster (compiled binary) |
| Performance | Moderate | Better |
| Cross-Platform | Yes | Windows (easily portable to Linux/Mac with code changes) |
| File Size | Smaller script | Larger executable (~2-5 MB) |

## Troubleshooting

### "Cannot find nlohmann/json"
- Ensure the header is in `include/nlohmann/json.hpp`
- Update the `AdditionalIncludeDirectories` in the `.vcxproj` file

### "auto-editor not found"
- Ensure auto-editor is installed and in your PATH
- Or update `PATH` environment variable to include auto-editor's directory

### "ffmpeg.exe not found"
- Place `ffmpeg.exe` in `Library/` folder in the project root
- The application will notify you if it's missing

## License

Same as the original AutoJumper project.
