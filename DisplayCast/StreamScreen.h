#ifndef STREAM_SCREEN_H
#define STREAM_SCREEN_H
 
#include "core/RtspServer.h"
#include "core/RtspPusher.h"
#include "core/RtmpPublisher.h"
#include "AACEncoder.h"
#include "H264Encoder.h"
#include "AudioCapture/AudioCapture.h"
#include "ScreenCapture/ScreenCapture.h"
#include <mutex>
#include <atomic>
#include <string>
#include <set>

#define SCREEN_LIVE_RTSP_SERVER 1
#define SCREEN_LIVE_RTSP_PUSHER 2
#define SCREEN_LIVE_RTMP_PUSHER 3

struct AVConfig
{
	uint32_t bitrate_bps = 8000000;
	uint32_t framerate = 25;
	//uint32_t gop = 25;

	std::string codec = "x264"; // [software codec: "x264"]  [hardware codec: "h264_nvenc, h264_qsv"]

	bool operator != (const AVConfig &src) const {
		if (src.bitrate_bps != bitrate_bps || src.framerate != framerate ||
			src.codec != codec) {
			return true;
		}
		return false;
	}
};

struct LiveConfig
{
	// pusher
	std::string rtsp_url;
	std::string rtmp_url;

	// server
	std::string suffix;
	std::string ip;
	uint16_t port;
};

class StreamScreen
{
public:
	StreamScreen & operator=(const StreamScreen &) = delete;
	StreamScreen(const StreamScreen &) = delete;
	static StreamScreen& Instance();
	~StreamScreen();

	bool Init(AVConfig& config);
	void Destroy();
	bool IsInitialized() { return is_initialized_; };

	int StartCapture();
	int StopCapture();

	int StartEncoder(AVConfig& config);
	int StopEncoder();
	bool IsEncoderInitialized() { return is_encoder_started_; };

	bool StartLive(int type, LiveConfig& config);
	void StopLive(int type);
	bool IsConnected(int type);

	bool GetScreenImage(std::vector<uint8_t>& bgra_image, uint32_t& width, uint32_t& height);

	std::string GetStatusInfo();

	/* display selection */
	void SetDisplayIndex(int index) { display_index_ = index; }
	bool IsRtspServerStarted() { return rtsp_server_ != nullptr; }
	bool IsRtspPusherStarted() { return rtsp_pusher_ != nullptr; }
	bool IsRtmpPusherStarted() { return rtmp_pusher_ != nullptr; }

private:
	StreamScreen();
	
	void EncodeVideo();
	void EncodeAudio();
	void PushVideo(const uint8_t* data, uint32_t size, uint32_t timestamp);
	void PushAudio(const uint8_t* data, uint32_t size, uint32_t timestamp);
	bool IsKeyFrame(const uint8_t* data, uint32_t size);

	bool is_initialized_ = false;
	bool is_capture_started_ = false;
	bool is_encoder_started_ = false;

	AVConfig av_config_;
	std::mutex mutex_;

	// capture
	ScreenCapture* screen_capture_ = nullptr;
	AudioCapture audio_capture_;

    // encoder
	H264Encoder h264_encoder_;
	AACEncoder aac_encoder_;
	std::shared_ptr<std::thread> encode_video_thread_ = nullptr;
	std::shared_ptr<std::thread> encode_audio_thread_ = nullptr;

	// streamer
    core::MediaSessionId media_session_id_ = 0;
    std::unique_ptr<core::EventLoop> event_loop_ = nullptr;
    std::shared_ptr<core::RtspServer> rtsp_server_ = nullptr;
    std::shared_ptr<core::RtspPusher> rtsp_pusher_ = nullptr;
    std::shared_ptr<core::RtmpPublisher> rtmp_pusher_ = nullptr;

	// status info
	std::atomic_int encoding_fps_;
	std::set<std::string> rtsp_clients_;

	/* capture monitor selection */
	int display_index_ = 0;
};

#endif


