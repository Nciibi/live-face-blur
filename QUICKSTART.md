# Quick Start Guide

## Step 1: Install Dependencies

```bash
sudo apt-get install build-essential cmake libopencv-dev ffmpeg v4l2loopback-dkms
```

## Step 2: Download Face Detection Model

```bash
mkdir -p assets
cd assets
wget https://github.com/opencv/opencv_zoo/raw/master/models/face_detection_yunet/face_detection_yunet_2023mar.onnx
cd ..
```

## Step 3: Build the Project

```bash
mkdir -p build
cd build
cmake ..
make
```

## Step 4: Set Up Virtual Camera

```bash
sudo ./setup_virtual_camera.sh
```

Or manually:
```bash
sudo modprobe v4l2loopback devices=1 video_nr=2 card_label="FaceAnonymizer" exclusive_caps=1
```

## Step 5: Run the Face Anonymizer

```bash
./build/LiveFaceAnonymizer
```

## Step 6: Use in Zoom

1. Open Zoom
2. Go to Settings → Video
3. Select "FaceAnonymizer" or "/dev/video2" as your camera
4. Start your video call!

Your face will be automatically anonymized in real-time! 🎭

## Troubleshooting

- **Virtual camera not found?** Run: `sudo modprobe v4l2loopback devices=1 video_nr=2`
- **Camera not opening?** Try: `./build/LiveFaceAnonymizer --camera 1`
- **Need help?** Check the full README.md for detailed instructions
