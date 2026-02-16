#include <opencv2/opencv.hpp>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <chrono>
#include "FaceAnonymizer.hpp"
#include "VirtualCamera.hpp"
#include "ModernGUI.hpp"

// Global variables for mouse callback
ModernGUI* g_gui = nullptr;

// Mouse callback function
void onMouse(int event, int x, int y, int flags, void* userdata) {
    if (g_gui) {
        g_gui->handleMouse(event, x, y, flags);
    }
}

int main(int argc, char** argv) {
    FaceAnonymizer anonymizer;
    std::string modelPath = "assets/face_detection_yunet_2023mar.onnx";
    
    // Check if model exists before loading
    FILE* file = fopen(modelPath.c_str(), "r");
    if (!file) {
         // Fallback to check relative to build dir if run from build/
         modelPath = "../assets/face_detection_yunet_2023mar.onnx";
    } else {
        fclose(file);
    }
    
    if (!anonymizer.loadModel(modelPath)) {
        std::cerr << "Failed to load YuNet model." << std::endl;
        std::cerr << "Ensure face_detection_yunet_2023mar.onnx is in assets/" << std::endl;
        return -1;
    }

    // Parse command line arguments
    int cameraIndex = 0;
    std::string virtualCameraDevice = "";
    bool showPreview = true;
    
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--camera" && i + 1 < argc) {
            cameraIndex = std::stoi(argv[++i]);
        } else if (arg == "--device" && i + 1 < argc) {
            virtualCameraDevice = argv[++i];
        } else if (arg == "--no-preview") {
            showPreview = false;
        } else if (arg == "--help" || arg == "-h") {
            std::cout << "Usage: " << argv[0] << " [options]" << std::endl;
            std::cout << "Options:" << std::endl;
            std::cout << "  --camera <index>     Camera index (default: 0)" << std::endl;
            std::cout << "  --device <path>      Virtual camera device path (default: auto-detect)" << std::endl;
            std::cout << "  --no-preview         Disable preview window" << std::endl;
            std::cout << "  --help, -h           Show this help message" << std::endl;
            return 0;
        }
    }

    cv::VideoCapture cap(cameraIndex);
    if (!cap.isOpened()) {
        std::cerr << "Error: Could not open camera " << cameraIndex << "." << std::endl;
        return -1;
    }

    // Set a reasonable resolution
    int width = 640;
    int height = 480;
    cap.set(cv::CAP_PROP_FRAME_WIDTH, width);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, height);
    
    // Get actual resolution
    width = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_WIDTH));
    height = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_HEIGHT));

    // Initialize virtual camera
    VirtualCamera virtualCam;
    if (!virtualCam.initialize(virtualCameraDevice, width, height)) {
        std::cerr << "Warning: Virtual camera initialization failed." << std::endl;
        std::cerr << "The anonymized video will only be shown in the preview window." << std::endl;
        std::cerr << "To use with Zoom/video calls, set up v4l2loopback first." << std::endl;
    } else {
        std::cout << "Virtual camera ready! Select '" << virtualCam.getDevicePath() 
                  << "' as your camera in Zoom or other video call applications." << std::endl;
    }

    // Initialize modern GUI
    ModernGUI gui;
    if (showPreview) {
        if (!gui.initialize(1280, 720)) {
            std::cerr << "Failed to initialize GUI." << std::endl;
            return -1;
        }
        
        // Set up blur intensity callback
        gui.setBlurIntensityCallback([&anonymizer](float intensity) {
            anonymizer.setBlurIntensity(intensity);
        });
        
        // Set initial blur intensity
        gui.setBlurIntensity(0.5f);
        anonymizer.setBlurIntensity(0.5f);
        
        // Set virtual camera status
        gui.setVirtualCameraStatus(virtualCam.isReady(), virtualCam.getDevicePath());
        
        // Set up mouse callback
        g_gui = &gui;
        cv::setMouseCallback("Face Anonymizer - Modern GUI", onMouse, nullptr);
    }

    cv::Mat frame;
    std::cout << "\n=== Face Anonymizer - Modern GUI ===" << std::endl;
    std::cout << "Press 'q' or 'ESC' to exit." << std::endl;
    std::cout << "Camera resolution: " << width << "x" << height << std::endl;
    if (showPreview) {
        std::cout << "Click and drag the blur slider in the control panel to adjust intensity." << std::endl;
    }

    // FPS calculation
    auto lastTime = std::chrono::steady_clock::now();
    int frameCount = 0;
    float fps = 0.0f;

    while (true) {
        auto currentTime = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - lastTime).count();
        
        cap >> frame;
        if (frame.empty()) {
            std::cerr << "Error: Captured empty frame." << std::endl;
            break;
        }

        // Anonymize faces
        anonymizer.detectAndBlur(frame);

        // Write to virtual camera
        if (virtualCam.isReady()) {
            virtualCam.writeFrame(frame);
        }

        // Update GUI
        if (showPreview) {
            // Update GUI state (blur intensity is managed by GUI, don't sync back)
            gui.setFaceCount(anonymizer.getFaceCount());
            gui.setVirtualCameraStatus(virtualCam.isReady(), virtualCam.getDevicePath());
            
            // Calculate FPS
            frameCount++;
            if (elapsed >= 1000) { // Update FPS every second
                fps = frameCount * 1000.0f / elapsed;
                frameCount = 0;
                lastTime = currentTime;
            }
            gui.setFPS(fps);
            
            // Process frame and check for exit
            if (!gui.processFrame(frame)) {
                break;
            }
        } else {
            // No GUI mode - just check for exit key
            char c = (char)cv::waitKey(10);
            if (c == 27 || c == 'q' || c == 'Q') {
                break;
            }
        }
    }

    cap.release();
    virtualCam.release();
    std::cout << "\nExiting..." << std::endl;
    return 0;
}
