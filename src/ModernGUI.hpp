#ifndef MODERN_GUI_HPP
#define MODERN_GUI_HPP

#include <opencv2/opencv.hpp>
#include <string>
#include <functional>

class ModernGUI {
public:
    ModernGUI();
    ~ModernGUI();
    
    // Initialize GUI with window dimensions
    bool initialize(int width = 1280, int height = 720);
    
    // Process events and render GUI
    bool processFrame(const cv::Mat& frame);
    
    // Getters for GUI state
    float getBlurIntensity() const { return blurIntensity; }
    bool shouldExit() const { return exitRequested; }
    bool isVirtualCameraEnabled() const { return virtualCameraEnabled; }
    
    // Setters
    void setBlurIntensity(float intensity) { 
        blurIntensity = std::max(0.0f, std::min(1.0f, intensity));
        if (blurIntensityCallback) {
            blurIntensityCallback(blurIntensity);
        }
    }
    void setFaceCount(int count) { faceCount = count; }
    void setVirtualCameraStatus(bool enabled, const std::string& device = "") {
        virtualCameraEnabled = enabled;
        virtualCameraDevice = device;
    }
    void setFPS(float fps) { currentFPS = fps; }
    
    // Callbacks
    void setBlurIntensityCallback(std::function<void(float)> callback) {
        blurIntensityCallback = callback;
    }
    
    // Mouse callback handler
    void handleMouse(int event, int x, int y, int flags);

private:
    void renderGUI(const cv::Mat& frame);
    void renderControlPanel(cv::Mat& panel);
    void renderStatsPanel(cv::Mat& canvas, int previewWidth);
    cv::Mat frameTexture;
    
    // GUI state
    float blurIntensity;
    int faceCount;
    bool virtualCameraEnabled;
    std::string virtualCameraDevice;
    float currentFPS;
    bool exitRequested;
    
    // Callbacks
    std::function<void(float)> blurIntensityCallback;
    
    // Window dimensions
    int windowWidth;
    int windowHeight;
    
    // OpenCV window for display (we'll enhance it)
    std::string windowName;
    bool initialized;
    
    // Slider bounds (calculated during rendering)
    int sliderX, sliderY, sliderWidth, sliderHeight;
    int previewWidth;
    bool draggingSlider;
};

#endif // MODERN_GUI_HPP
