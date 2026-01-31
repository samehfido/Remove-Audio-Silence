#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include <cstdlib>
#include <sstream>
#include "nlohmann/json.hpp"
#include <Windows.h>


using json = nlohmann::json;
namespace fs = std::filesystem;

// --- 1. SETTINGS AND PATH SECTION ---
std::string BASE_DIR;
std::string FFMPEG_EXE;

struct Settings {
    std::string margin;
    std::string threshold;
    std::string video_codec;
    int silent_speed;
    int video_speed;
};

// Get the base directory
std::string getBaseDir() {
    char result[MAX_PATH];
    if (GetModuleFileNameA(NULL, result, MAX_PATH)) {
        std::string exePath(result);
        return exePath.substr(0, exePath.find_last_of("\\/"));
    }
    return ".";
}

// Load settings from settings.json
Settings loadSettings() {
    Settings defaultSettings = {
        "0.2s",      // margin
        "4%",        // threshold
        "h264",      // video_codec
        99999,       // silent_speed
        1            // video_speed
    };

    std::string settingsPath = BASE_DIR + "\\settings.json";
    
    if (fs::exists(settingsPath)) {
        try {
            std::ifstream file(settingsPath);
            json jsonData = json::parse(file);
            
            Settings loadedSettings;
            loadedSettings.margin = jsonData.value("margin", "0.2s");
            loadedSettings.threshold = jsonData.value("threshold", "4%");
            loadedSettings.video_codec = jsonData.value("video_codec", "h264");
            loadedSettings.silent_speed = jsonData.value("silent_speed", 99999);
            loadedSettings.video_speed = jsonData.value("video_speed", 1);
            
            return loadedSettings;
        }
        catch (const std::exception& e) {
            std::cerr << "Error reading settings: " << e.what() << std::endl;
            return defaultSettings;
        }
    }
    return defaultSettings;
}

// Get all files with specified extensions from a directory
std::vector<std::string> getFilesWithExtensions(const std::string& directory, 
                                                 const std::vector<std::string>& extensions) {
    std::vector<std::string> files;
    
    if (!fs::exists(directory)) {
        return files;
    }

    for (const auto& entry : fs::directory_iterator(directory)) {
        if (fs::is_regular_file(entry)) {
            std::string extension = entry.path().extension().string();
            
            // Convert to lowercase for comparison
            std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);
            
            for (const auto& ext : extensions) {
                if (extension == ext) {
                    files.push_back(entry.path().string());
                    break;
                }
            }
        }
    }
    
    return files;
}

// Extract filename from path
std::string getFileName(const std::string& path) {
    size_t lastSlash = path.find_last_of("\\/");
    return (lastSlash == std::string::npos) ? path : path.substr(lastSlash + 1);
}

// Split filename and extension
std::pair<std::string, std::string> splitFileName(const std::string& filename) {
    size_t lastDot = filename.find_last_of(".");
    if (lastDot == std::string::npos) {
        return { filename, "" };
    }
    return { filename.substr(0, lastDot), filename.substr(lastDot) };
}
std::string AutoEditor;

// Execute auto-editor with arguments
bool executeAutoEditor(const std::vector<std::string>& args) {
   std::string command = AutoEditor;//"auto-editor";
    for (const auto& arg : args) {
        command += " \"" + arg + "\"";
    }
    
    int result = system(command.c_str());
    return result == 0;
}

int main() {
    // --- Initialize paths ---
    BASE_DIR = getBaseDir();
    std::string ffmpeg_dir = BASE_DIR + "\\Library";
    FFMPEG_EXE = ffmpeg_dir + "\\ffmpeg.exe";
    AutoEditor = BASE_DIR + "\\auto_editor\\auto_editor\\bin\\auto-editor.exe";
    // Set FFmpeg path in environment
    //std::string pathEnv = "PATH=" + ffmpeg_dir + ";" + std::getenv("PATH");
    //_putenv(pathEnv.c_str());

    std::cout << "--- AUTOMATIC JUMP CUT TOOL (Location: " << BASE_DIR << ") ---" << std::endl;
    
    std::string input_dir = BASE_DIR + "\\input";
    std::string output_dir = BASE_DIR + "\\output";

    // --- Folder Checks ---
    if (!fs::exists(input_dir)) {
        fs::create_directories(input_dir);
        std::cout << "'input' folder created." << std::endl;
        std::cout << "Add videos and press Enter..." << std::endl;
        std::cin.get();
        return 0;
    }

    if (!fs::exists(output_dir)) {
        fs::create_directories(output_dir);
    }

    if (!fs::exists(FFMPEG_EXE)) {
        std::cout << "ERROR: ffmpeg.exe not found in Library folder!" << std::endl;
        std::cout << "Enter..." << std::endl;
        std::cin.get();
        return 1;
    }

    Settings settings = loadSettings();
    
    // --- Get supported file formats ---
    std::vector<std::string> extensions = { 
        ".mp4", ".mov", ".mkv", ".avi", ".mp3", ".wav" 
    };
    
    std::vector<std::string> files = getFilesWithExtensions(input_dir, extensions);

    if (files.empty()) {
        std::cout << "No video or audio files found." << std::endl;
        std::cout << "Enter..." << std::endl;
        std::cin.get();
        return 0;
    }

    std::cout << "Number of files found: " << files.size() << std::endl;
    std::cout << std::string(30, '-') << std::endl;

    // --- Process each file ---
    for (size_t idx = 0; idx < files.size(); ++idx) {
        const auto& video_path = files[idx];
        std::string filename = getFileName(video_path);
        
        // --- FILE NAME CHANGE SECTION ---
        auto [name_part, ext_part] = splitFileName(filename);
        std::string new_filename = name_part + "_AutoJumped" + ext_part;
        std::string output_path = output_dir + "\\" + new_filename;
        
        std::cout << "[" << (idx + 1) << "/" << files.size() << "] Processing: " 
                  << filename << " -> " << new_filename << std::endl;

        // --- Build auto-editor command arguments ---
        std::vector<std::string> args = {
            video_path,
            "--output", output_path,
            "--margin", settings.margin,
            "--edit", "audio:threshold=" + settings.threshold,
            "--video-codec", settings.video_codec,
            "--silent-speed", std::to_string(settings.silent_speed),
            "--video-speed", std::to_string(settings.video_speed),
            "--no-open"
        };

        try {
            bool success = executeAutoEditor(args);
            if (!success) {
                std::cerr << "Error processing file: " << filename << std::endl;
            }
        }
        catch (const std::exception& e) {
            std::cerr << "An error occurred: " << e.what() << std::endl;
        }
        
        std::cout << "Finished: " << new_filename << std::endl;
        std::cout << std::string(30, '-') << std::endl;
    }

    std::cout << "All operations completed! Check the 'output' folder." << std::endl;
    std::cout << "Press Enter to exit..." << std::endl;
    std::cin.get();

    return 0;
}
