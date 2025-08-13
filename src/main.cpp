#include "PTZController.h"
#include "httplib.h"

int main() {
	PTZController ptz("/dev/video2");
	httplib::Server svr;

	svr.Get("/ptz", [&](const httplib::Request& req, httplib::Response& res){
			if(req.has_param("pan")) ptz.panAbsolute(std::stoi(req.get_param_value("pan")));
			if(req.has_param("tilt")) ptz.tiltAbsolute(std::stoi(req.get_param_value("tilt")));
			if(req.has_param("zoom")) ptz.zoomAbsolute(std::stoi(req.get_param_value("zoom")));
			if(req.has_param("focus")) ptz.focusAbsolute(std::stoi(req.get_param_value("focus")));
			if(req.has_param("focus_auto")) ptz.setFocusAuto(req.get_param_value("focus_auto") == "1");
			if(req.has_param("zoom_cont")) ptz.zoomContinuous(std::stoi(req.get_param_value("zoom_continuous")));
			if(req.has_param("pan_speed")) ptz.panSpeed(std::stoi(req.get_param_value("pan_speed")));
			if(req.has_param("tilt_speed")) ptz.tiltSpeed(std::stoi(req.get_param_value("tilt_speed")));
			
			res.set_content("OK", "text/plain");
			});

	svr.listen("0.0.0.0", 6969);
}
