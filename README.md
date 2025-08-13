# Eagle-Eye PTZ Camera

## HOW THIS WORKS

### Running the Eagle-Eye Controller
Run the main controller binary:
```bash
./build/eagle-eye
```

Control the camera stream via HTTP:
```
http://localhost:6969/ptz?tilt=200
```

---

### RTSP Server
The `/external` folder contains a `.deb` file of the RTSP server which must be installed.  

Once installed, you can run the RTSP server:
```bash
v4l2rtspserver -F 30 -W 1920 -H 1080 /dev/video2
```

The stream will be available at:
```
rtsp://localhost:8554/unicast
```

---

### Converting RTSP to HTTP (HLS) for Browser Viewing
You can convert the RTSP stream to HLS using `ffmpeg`:
```bash
ffmpeg -i rtsp://127.0.0.1:8554/unicast -c:v libx264 -f hls -hls_time 2 -hls_list_size 3 -hls_flags delete_segments /var/www/html/stream.m3u8
```

The HLS stream can then be accessed in a browser at:
```
http://localhost/stream.m3u8
```

---

### Summary
1. Run `./build/eagle-eye` for PTZ control.  
2. Install the RTSP server from `/external` and run `v4l2rtspserver`.  
3. Optionally convert the RTSP stream to HLS with `ffmpeg` for browser viewing.  
