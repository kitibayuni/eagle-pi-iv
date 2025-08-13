#ifndef PTZ_CONTROLLER_H
#define PTZ_CONTROLLER_H

#include <string>

class PTZController {
	public:
		PTZController(const std::string& device);
		
		// absolute controls
		void panAbsolute(int value);
		void tiltAbsolute(int value);
		void zoomAbsolute(int value);
		void focusAbsolute(int value);

		// continuous controls
		void zoomContinuous(int value);
		void setFocusAuto(bool enable);

		// speed controls
		void panSpeed(int value);
		void tiltSpeed(int value);

	private:
		std::string dev;
		void setControl(unsigned int control, int value);
};

#endif
