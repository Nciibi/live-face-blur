# 🎭 Face Anonymizer for Video Calls

<div align="center">

**Real-time face anonymization tool for privacy-conscious video conferencing**

[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![C++](https://img.shields.io/badge/C++-17-blue.svg)](https://isocpp.org/)
[![OpenCV](https://img.shields.io/badge/OpenCV-4.x-green.svg)](https://opencv.org/)
[![Platform](https://img.shields.io/badge/platform-Linux-lightgrey.svg)](https://www.linux.org/)

</div>

---

## 📖 Overview

Face Anonymizer is a real-time face detection and blurring application designed for video conferencing platforms like Zoom, Microsoft Teams, Discord, and more. It captures video from your webcam, detects faces using advanced AI models, applies customizable blur effects, and outputs the anonymized video stream to a virtual camera device that any video call application can use.

### ✨ Key Features

- 🎯 **Real-time Face Detection** - Powered by YuNet (OpenCV) for accurate face detection
- 🎨 **Modern GUI** - Beautiful, intuitive interface with live preview and controls
- 🎚️ **Adjustable Blur Intensity** - Control blur density from 0-100% with an interactive slider
- 📹 **Virtual Camera Output** - Seamless integration with Zoom, Teams, Discord, and other video apps
- ⚡ **Low Latency** - Optimized for real-time video processing
- 📊 **Live Statistics** - Real-time FPS counter and face detection count
- 🎭 **Elliptical Blur** - Natural-looking anonymization that preserves video quality
- 🖱️ **Interactive Controls** - Click-and-drag slider for instant blur adjustment

## 🖼️ Screenshots

> **Note:** Add screenshots of your GUI here to showcase the interface

```
[Preview Window]          [Control Panel]
┌─────────────────┐      ┌──────────────┐
│                 │      │ Blur: 75%    │
│  [Video Feed]   │      │ ━━━━━━━━━━  │
│                 │      │              │
│  Blur: 75%      │      │ Faces: 1     │
│  Faces: 1       │      │ FPS: 30.0   │
│  FPS: 30.0      │      │              │
└─────────────────┘      └──────────────┘
```

## 🚀 Quick Start

### Prerequisites

- **Linux** (Ubuntu/Debian, Arch, Fedora, or similar)
- **OpenCV 4.x** with face detection support
- **CMake 3.10+**
- **C++17** compatible compiler (GCC/Clang)
- **ffmpeg** (for virtual camera output)
- **v4l2loopback** kernel module

### Installation

#### 1. Install Dependencies

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install build-essential cmake libopencv-dev ffmpeg v4l2loopback-dkms
```

**Arch Linux:**
```bash
sudo pacman -S base-devel cmake opencv ffmpeg v4l2loopback-dkms
```

**Fedora:**
```bash
sudo dnf install gcc-c++ cmake opencv-devel ffmpeg v4l2loopback
```

#### 2. Download Face Detection Model

```bash
mkdir -p assets
cd assets
wget https://github.com/opencv/opencv_zoo/raw/master/models/face_detection_yunet/face_detection_yunet_2023mar.onnx
cd ..
```

#### 3. Build the Project

```bash
mkdir -p build
cd build
cmake ..
make
```

#### 4. Set Up Virtual Camera

```bash
# Run the setup script
sudo ./setup_virtual_camera.sh

# Or manually load the kernel module
sudo modprobe v4l2loopback devices=1 video_nr=2 card_label="FaceAnonymizer" exclusive_caps=1
```

**Make it persistent across reboots:**
```bash
echo "v4l2loopback" | sudo tee /etc/modules-load.d/v4l2loopback.conf
echo "options v4l2loopback devices=1 video_nr=2 card_label=\"FaceAnonymizer\" exclusive_caps=1" | sudo tee /etc/modprobe.d/v4l2loopback.conf
```

## 💻 Usage

### Basic Usage

```bash
./build/LiveFaceAnonymizer
```

### Command Line Options

```bash
./build/LiveFaceAnonymizer [options]

Options:
  --camera <index>     Camera index (default: 0)
  --device <path>      Virtual camera device path (default: auto-detect)
  --no-preview         Disable preview window
  --help, -h           Show help message
```

### Examples

**Use a different camera:**
```bash
./build/LiveFaceAnonymizer --camera 1
```

**Specify virtual camera device:**
```bash
./build/LiveFaceAnonymizer --device /dev/video3
```

**Run without GUI (headless mode):**
```bash
./build/LiveFaceAnonymizer --no-preview
```

## 🎥 Using with Video Conferencing Apps

### Zoom / Microsoft Teams / Discord

1. **Start Face Anonymizer:**
   ```bash
   ./build/LiveFaceAnonymizer
   ```

2. **Adjust Blur Intensity:**
   - Use the interactive slider in the control panel
   - Click and drag to adjust blur density (0-100%)
   - Changes apply instantly to the preview

3. **Select Virtual Camera:**
   - Open your video conferencing app
   - Go to **Settings → Video** (or Camera settings)
   - Select **"FaceAnonymizer"** or **"/dev/video2"** from the camera list

4. **Start Your Call:**
   - Your face will be automatically anonymized in real-time! 🎭

### GUI Overview

The application features a modern, unified interface:

- **Preview Area (70%)** - Large video feed showing anonymized output
  - Live statistics overlay (blur %, face count, FPS)
  - Real-time face detection visualization

- **Control Panel (30%)** - Interactive controls and information
  - Blur intensity slider with visual feedback
  - Face detection statistics
  - FPS counter
  - Virtual camera status indicator
  - Usage instructions

## 🏗️ Project Structure

```
deepfaker/
├── CMakeLists.txt          # Build configuration
├── README.md               # This file
├── QUICKSTART.md          # Quick start guide
├── setup_virtual_camera.sh # Virtual camera setup script
├── assets/                 # Model files directory
│   └── face_detection_yunet_2023mar.onnx
├── src/                    # Source code
│   ├── main.cpp           # Main application entry point
│   ├── FaceAnonymizer.hpp # Face detection and blurring class
│   ├── FaceAnonymizer.cpp
│   ├── VirtualCamera.hpp  # Virtual camera output handler
│   ├── VirtualCamera.cpp
│   ├── ModernGUI.hpp      # Modern GUI interface
│   └── ModernGUI.cpp
└── build/                 # Build directory (generated)
    └── LiveFaceAnonymizer # Compiled executable
```

## 🔧 How It Works

1. **Capture** - Reads video frames from your webcam using OpenCV
2. **Detect** - Uses YuNet face detection model to identify faces in real-time
3. **Anonymize** - Applies elliptical Gaussian blur to detected face regions
4. **Output** - Streams anonymized frames to virtual camera via ffmpeg
5. **Display** - Shows preview window with live statistics (optional)

The virtual camera device (`/dev/video2`) appears as a standard camera to video applications, enabling seamless integration without additional plugins or software.

## 🐛 Troubleshooting

### Virtual Camera Not Found

```bash
# Check if module is loaded
lsmod | grep v4l2loopback

# Check if device exists
ls -l /dev/video*

# Reload the module
sudo modprobe -r v4l2loopback
sudo modprobe v4l2loopback devices=1 video_nr=2
```

### Camera Not Opening

```bash
# List available cameras
v4l2-ctl --list-devices

# Try a different camera index
./build/LiveFaceAnonymizer --camera 1
```

### Permission Denied for `/dev/video*`

```bash
# Add user to video group
sudo usermod -a -G video $USER

# Log out and log back in for changes to take effect
```

### Low Frame Rate / Performance Issues

- Close other applications using the camera
- Reduce camera resolution (modify `width`/`height` in `main.cpp`)
- Check CPU usage - face detection can be CPU intensive
- Ensure you're using hardware-accelerated OpenCV if available

### ffmpeg Not Found

```bash
# Install ffmpeg
sudo apt-get install ffmpeg  # Ubuntu/Debian
sudo pacman -S ffmpeg         # Arch
sudo dnf install ffmpeg       # Fedora
```

## 🛠️ Development

### Building from Source

```bash
git clone <your-repo-url>
cd deepfaker
mkdir build && cd build
cmake ..
make
```

### Dependencies

- **OpenCV 4.x** - Computer vision library
- **CMake 3.10+** - Build system
- **C++17** - Programming language standard
- **ffmpeg** - Video streaming
- **v4l2loopback** - Virtual video device

### Code Structure

- **FaceAnonymizer** - Handles face detection and blurring
- **VirtualCamera** - Manages virtual camera output via ffmpeg
- **ModernGUI** - Provides modern user interface

## 📝 License

This project uses OpenCV and the YuNet face detection model. Please refer to their respective licenses:

- **OpenCV** - Apache 2.0 License
- **YuNet Model** - Apache 2.0 License (from OpenCV Zoo)

## 🤝 Contributing

Contributions are welcome! Please feel free to submit a Pull Request. For major changes, please open an issue first to discuss what you would like to change.

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 🙏 Acknowledgments

- [OpenCV](https://opencv.org/) - Computer vision library
- [YuNet](https://github.com/opencv/opencv_zoo/tree/master/models/face_detection_yunet) - Face detection model
- [v4l2loopback](https://github.com/umlaeute/v4l2loopback) - Virtual video loopback device

## 📧 Contact & Support

- **Issues** - [GitHub Issues](https://github.com/yourusername/deepfaker/issues)
- **Discussions** - [GitHub Discussions](https://github.com/yourusername/deepfaker/discussions)

---

<div align="center">

**Made with ❤️ for privacy-conscious video conferencing**

⭐ Star this repo if you find it useful!

</div>
