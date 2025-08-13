#include "PTZController.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/videodev2.h>
#include <iostream>

PTZController::PTZController(const std::string& device) : dev(device) {}

void PTZController::panAbsolute(int value) { setControl(V4L2_CID_PAN_ABSOLUTE, value); }
void PTZController::tiltAbsolute(int value) { setControl(V4L2_CID_TILT_ABSOLUTE, value); }
void PTZController::zoomAbsolute(int value) { setControl(V4L2_CID_ZOOM_ABSOLUTE, value); }
void PTZController::focusAbsolute(int value) { setControl(V4L2_CID_FOCUS_ABSOLUTE, value); }

void PTZController::zoomContinuous(int value) { setControl(V4L2_CID_ZOOM_CONTINUOUS, value); }
void PTZController::setFocusAuto(bool enable) { setControl(V4L2_CID_FOCUS_AUTO, enable ? 1 : 0); }

void PTZController::panSpeed(int value) { setControl(V4L2_CID_PAN_RELATIVE, value); }
void PTZController::tiltSpeed(int value) { setControl(V4L2_CID_TILT_RELATIVE, value); }


void PTZController::setControl(unsigned int control, int value) {
	int fd = open(dev.c_str(), O_RDWR);
	if(fd < 0) { std::cerr << "Failed to open device\n"; return; }
	struct v4l2_control ctrl;
	ctrl.id = control;
	ctrl.value = value;
	if(ioctl(fd, VIDIOC_S_CTRL, &ctrl) < 0) {
		std::cerr << "Failed to set control\n";
	}
	close(fd);
}

