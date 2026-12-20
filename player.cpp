#include "_config/_config.h"
#if COMPONENT_PLAYER
#include "player.h"
#include "_config/player_config.h"

#if ESP_PLATFORM
	#include "esp_timer.h"
	#include "driver/ledc.h"
#elif PICO_RP2040 || PICO_RP2350
	// TODO
#elif WIN32 || WIN64
	#include <chrono>
	#include <thread>
	#include <windows.h>
	#include <mmsystem.h>
	#include <cmath>
	#include <vector>
	#include <algorithm>
#elif __linux__
	#include <chrono>
	#include <thread>
	#include <cmath>
	#include <cstdio>
	#include <vector>
	#include <algorithm>
#endif

namespace player {
	
static bool loop							= false;
static bool pause							= false;
static uint8_t volume						= PLAYER_DEFAULT_VOLUME;
static const uint16_t * note_ptr			= nullptr;
static const uint16_t * melody_ptr			= nullptr;

#if ESP_PLATFORM
	static esp_timer_handle_t 	timer_handle	= nullptr;

	static void timer_cb(void * arg) {
		if(note_ptr) {
			if(pause == false) {
				uint16_t duration  = *note_ptr++;
				uint16_t frequency = *note_ptr++;
				
				if(duration) {
					note_play(duration, frequency, loop);
					pause = true;
				}
				else {
					ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL, 0));
					ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL));
					note_ptr = nullptr;
					pause = false;

					if(loop) {
						ESP_ERROR_CHECK(esp_timer_start_once(timer_handle, 5*1000*1000));
						note_ptr = melody_ptr;
					}
				}
			}
			else {
				pause = false;
				note_play(10, 0, loop);
			}
		}

		else {
			ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL, 0));
			ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL));
		}
	}

	void init(void) {
		LOGI("init");
		
		// Prepare and then apply the LEDC PWM timer configuration
		ledc_timer_config_t ledc_timer = {
			.speed_mode				= LEDC_LOW_SPEED_MODE,
			.duty_resolution		= LEDC_TIMER_14_BIT,
			.timer_num				= SPEAKER_TIMER,
			.freq_hz				= 1000,
			.clk_cfg				= LEDC_AUTO_CLK,
			.deconfigure			= false,
		};
		ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

		// Prepare and then apply the LEDC PWM channel configuration
		ledc_channel_config_t ledc_channel = {
			.gpio_num				= SPEAKER_GPIO,
			.speed_mode				= LEDC_LOW_SPEED_MODE,
			.channel				= SPEAKER_CHANNEL,
			.intr_type				= LEDC_INTR_DISABLE,
			.timer_sel				= SPEAKER_TIMER,
			.duty					= 0,
			.hpoint					= 0,
			.sleep_mode				= LEDC_SLEEP_MODE_NO_ALIVE_NO_PD,
			.flags = {
				.output_invert		= false,
			},
			.deconfigure			= false,
		};

		ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));

		const esp_timer_create_args_t timer_config = {
			.callback 				= &timer_cb,
			.arg 					= nullptr,
			.dispatch_method 		= ESP_TIMER_TASK,
			.name 					= "melody_timer",
			.skip_unhandled_events	= false,
		};

		ESP_ERROR_CHECK(esp_timer_create(&timer_config, &timer_handle));
		
		if(esp_timer_is_active(timer_handle)) {
			esp_timer_stop(timer_handle);
		}
	}

	void note_play(uint16_t duration, uint16_t frequency, bool loop_request) {
		loop = loop_request;
		
		if(frequency) {
			ESP_ERROR_CHECK(ledc_set_freq(LEDC_LOW_SPEED_MODE, SPEAKER_TIMER, frequency));
			ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL, 8192L * volume / 256));
		}
		else {
			ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL, 0));
		}

		ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL));
		
		if(esp_timer_is_active(timer_handle)) {
			esp_timer_stop(timer_handle);
		}

		ESP_ERROR_CHECK(esp_timer_start_once(timer_handle, duration * 1000));
	}

	void melody_play(const uint16_t * ptr, bool loop_request) {
		if(ptr) {
			loop				= loop_request;
			melody_ptr			= ptr;
			uint16_t duration 	= *ptr++;
			uint16_t frequency	= *ptr++;
			note_ptr			= ptr;
			pause				= 0;
			note_play(duration, frequency, loop_request);
		}
		else {
			melody_stop();
		}
	}

	void melody_stop(void) {
		if(esp_timer_is_active(timer_handle)) {
			esp_timer_stop(timer_handle);
		}
		ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL, 0));
		ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL));
		loop		= false;
		pause		= false;
		note_ptr	= nullptr;
		melody_ptr	= nullptr;
	}

	void volume_set(uint8_t value) {
		volume = value;
	}

#elif PICO_RP2040 || PICO_RP2350
	static void note_finished_cb(void) {
		LOGI("%s", __func__);

		if(note_ptr) {
			if(pause == false) {
				uint16_t duration  = *note_ptr++;
				uint16_t frequency = *note_ptr++;

				if(duration) {
					note_play(duration, frequency, loop);
					pause = true;
				}
				else {
					note_ptr = nullptr;
					pause = false;

					if(loop && melody_ptr) {
						const uint16_t * melody = melody_ptr;
						// TODO
					}
				}
			}
			else {
				pause = false;
				note_play(10, 0, loop);
			}
		}
	}

	void init(void) {
		LOGI("%s", __func__);

		// TODO
	}

	void note_play(uint16_t duration, uint16_t frequency, bool loop_request) {
		LOGI("%s(duration=%" PRIu16 ", frequency=%" PRIu16 ")", __func__, duration, frequency);

		loop = loop_request;
		// TODO
	}

	void melody_play(const uint16_t * ptr, bool loop_request) {
		if(ptr) {
			loop				= loop_request;
			melody_ptr			= ptr;
			uint16_t duration 	= *ptr++;
			uint16_t frequency	= *ptr++;
			note_ptr			= ptr;
			pause				= 0;
			note_play(duration, frequency, loop_request);
		}
		else {
			melody_stop();
		}
	}

	void melody_stop(void) {
		loop		= false;
		pause		= false;
		note_ptr	= nullptr;
		melody_ptr	= nullptr;
	}

	void volume_set(uint8_t value) {
		volume = value;
	}
#elif WIN32 || WIN64
	static void note_finished_cb(void) {
		LOGI("%s", __func__);

		if(note_ptr) {
			if(pause == false) {
				uint16_t duration  = *note_ptr++;
				uint16_t frequency = *note_ptr++;

				if(duration) {
					note_play(duration, frequency, loop);
					pause = true;
				}
				else {
					note_ptr = nullptr;
					pause = false;

					if(loop && melody_ptr) {
						const uint16_t * melody = melody_ptr;
						std::thread([melody]() {
							std::this_thread::sleep_for(std::chrono::seconds(5));
							if(loop && melody_ptr == melody) {
								melody_play(melody, true);
							}
						}).detach();
					}
				}
			}
			else {
				pause = false;
				note_play(10, 0, loop);
			}
		}
	}

	void init(void) {
		LOGI("%s", __func__);
	}

	void note_play(uint16_t duration, uint16_t frequency, bool loop_request) {
		LOGI("%s(duration=%" PRIu16 ", frequency=%" PRIu16 ")", __func__, duration, frequency);

		loop = loop_request;
		const uint8_t note_volume = volume;

		std::thread([duration, frequency, note_volume]() {
			if(frequency < 37 || frequency > 32767 || note_volume == 0) {
				std::this_thread::sleep_for(std::chrono::milliseconds(duration));
			}
			else {
				constexpr DWORD sample_rate = 22050;
				const size_t sample_count = static_cast<size_t>(static_cast<uint64_t>(duration) * sample_rate / 1000);

				std::vector<int16_t> samples(sample_count);
				const double amplitude = 12000.0 * static_cast<double>(note_volume) / 255.0;
				constexpr double pi = 3.14159265358979323846;
				const size_t fade_samples = std::min(samples.size(), static_cast<size_t>(sample_rate * 5 / 1000));

				for(size_t i = 0; i < samples.size(); ++i) {
					const double t = static_cast<double>(i) / sample_rate;
					double envelope = 1.0;
					if(fade_samples > 0) {
						const size_t remaining = samples.size() - i;
						const double fade_in = std::min(1.0, static_cast<double>(i + 1) / fade_samples);
						const double fade_out = std::min(1.0, static_cast<double>(remaining) / fade_samples);
						envelope = std::min(fade_in, fade_out);
					}
					samples[i] = static_cast<int16_t>(std::sin(2.0 * pi * frequency * t) * amplitude * envelope);
				}

				WAVEFORMATEX format = {};
				format.wFormatTag = WAVE_FORMAT_PCM;
				format.nChannels = 1;
				format.nSamplesPerSec = sample_rate;
				format.nAvgBytesPerSec = sample_rate * sizeof(int16_t);
				format.nBlockAlign = sizeof(int16_t);
				format.wBitsPerSample = 16;
				format.cbSize = 0;

				HWAVEOUT wave_out = nullptr;
				if(waveOutOpen(&wave_out, WAVE_MAPPER, &format, 0, 0, CALLBACK_NULL) == MMSYSERR_NOERROR) {
					WAVEHDR header = {};
					header.lpData = reinterpret_cast<LPSTR>(samples.data());
					header.dwBufferLength = static_cast<DWORD>(samples.size() * sizeof(int16_t));

					if(waveOutPrepareHeader(wave_out, &header, sizeof(header)) == MMSYSERR_NOERROR) {
						if(waveOutWrite(wave_out, &header, sizeof(header)) == MMSYSERR_NOERROR) {
							const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(static_cast<int64_t>(duration) + 2000);
							while((header.dwFlags & WHDR_DONE) == 0 && std::chrono::steady_clock::now() < deadline) {
								std::this_thread::sleep_for(std::chrono::milliseconds(5));
							}
							if((header.dwFlags & WHDR_DONE) == 0) {
								waveOutReset(wave_out);
							}
						}
						waveOutUnprepareHeader(wave_out, &header, sizeof(header));
					}
					waveOutClose(wave_out);
				}
			}
			note_finished_cb();
		}).detach();
	}

	void melody_play(const uint16_t * ptr, bool loop_request) {
		if(ptr) {
			loop				= loop_request;
			melody_ptr			= ptr;
			uint16_t duration 	= *ptr++;
			uint16_t frequency	= *ptr++;
			note_ptr			= ptr;
			pause				= 0;
			note_play(duration, frequency, loop_request);
		}
		else {
			melody_stop();
		}
	}

	void melody_stop(void) {
		loop		= false;
		pause		= false;
		note_ptr	= nullptr;
		melody_ptr	= nullptr;
	}

	void volume_set(uint8_t value) {
		volume = value;
	}

#elif __linux__
	static void write_u16(FILE * file, uint16_t value) {
		const uint8_t bytes[] = {
			static_cast<uint8_t>(value & 0xff),
			static_cast<uint8_t>((value >> 8) & 0xff),
		};
		std::fwrite(bytes, 1, sizeof(bytes), file);
	}

	static void write_u32(FILE * file, uint32_t value) {
		const uint8_t bytes[] = {
			static_cast<uint8_t>(value & 0xff),
			static_cast<uint8_t>((value >> 8) & 0xff),
			static_cast<uint8_t>((value >> 16) & 0xff),
			static_cast<uint8_t>((value >> 24) & 0xff),
		};
		std::fwrite(bytes, 1, sizeof(bytes), file);
	}

	static void note_finished_cb(void) {
		LOGI("%s", __func__);

		if(note_ptr) {
			if(pause == false) {
				uint16_t duration  = *note_ptr++;
				uint16_t frequency = *note_ptr++;

				if(duration) {
					note_play(duration, frequency, loop);
					pause = true;
				}
				else {
					note_ptr = nullptr;
					pause = false;

					if(loop && melody_ptr) {
						const uint16_t * melody = melody_ptr;
						std::thread([melody]() {
							std::this_thread::sleep_for(std::chrono::seconds(5));
							if(loop && melody_ptr == melody) {
								melody_play(melody, true);
							}
						}).detach();
					}
				}
			}
			else {
				pause = false;
				note_play(10, 0, loop);
			}
		}
	}

	void init(void) {
		LOGI("%s", __func__);
		FILE * pipe = popen("command -v aplay >/dev/null 2>&1", "r");
		if(pipe == nullptr || pclose(pipe) != 0) {
			LOGE("aplay is not available in PATH");
		}
	}

	void note_play(uint16_t duration, uint16_t frequency, bool loop_request) {
		LOGI("%s(duration=%" PRIu16 ", frequency=%" PRIu16 ")", __func__, duration, frequency);
		loop = loop_request;

		const uint8_t note_volume = volume;

		std::thread([duration, frequency, note_volume]() {
			if(frequency < 37 || frequency > 32767 || note_volume == 0) {
				std::this_thread::sleep_for(std::chrono::milliseconds(duration));
			}
			else {
				constexpr uint32_t sample_rate = 22050;
				const size_t sample_count = static_cast<size_t>(static_cast<uint64_t>(duration) * sample_rate / 1000);
				const uint32_t data_size = static_cast<uint32_t>(sample_count * sizeof(int16_t));

				FILE * pipe = popen("aplay -q -t wav -", "w");
				if(pipe) {
					std::fwrite("RIFF", 1, 4, pipe);
					write_u32(pipe, 36 + data_size);
					std::fwrite("WAVE", 1, 4, pipe);
					std::fwrite("fmt ", 1, 4, pipe);
					write_u32(pipe, 16);
					write_u16(pipe, 1);
					write_u16(pipe, 1);
					write_u32(pipe, sample_rate);
					write_u32(pipe, sample_rate * sizeof(int16_t));
					write_u16(pipe, sizeof(int16_t));
					write_u16(pipe, 16);
					std::fwrite("data", 1, 4, pipe);
					write_u32(pipe, data_size);

				const double amplitude = 12000.0 * static_cast<double>(note_volume) / 255.0;
				constexpr double pi = 3.14159265358979323846;
				const size_t fade_samples = std::min(sample_count, static_cast<size_t>(sample_rate * 5 / 1000));

				for(size_t i = 0; i < sample_count; ++i) {
					const double t = static_cast<double>(i) / sample_rate;
					double envelope = 1.0;
					if(fade_samples > 0) {
						const size_t remaining = sample_count - i;
						const double fade_in = std::min(1.0, static_cast<double>(i + 1) / fade_samples);
						const double fade_out = std::min(1.0, static_cast<double>(remaining) / fade_samples);
						envelope = std::min(fade_in, fade_out);
					}

					const double value = std::sin(2.0 * pi * frequency * t) * amplitude * envelope;
					int32_t sample = static_cast<int32_t>(value);
					sample = std::max<int32_t>(-32768, std::min<int32_t>(32767, sample));
					write_u16(pipe, static_cast<uint16_t>(static_cast<int16_t>(sample)));
				}
				pclose(pipe);
				}
				else {
					std::this_thread::sleep_for(std::chrono::milliseconds(duration));
				}
			}
			note_finished_cb();
		}).detach();
	}

	void melody_play(const uint16_t * ptr, bool loop_request) {
		if(ptr) {
			loop				= loop_request;
			melody_ptr			= ptr;
			uint16_t duration 	= *ptr++;
			uint16_t frequency	= *ptr++;
			note_ptr			= ptr;
			pause				= 0;
			note_play(duration, frequency, loop_request);
		}
		else {
			melody_stop();
		}
	}

	void melody_stop(void) {
		loop		= false;
		pause		= false;
		note_ptr	= nullptr;
		melody_ptr	= nullptr;
	}

	void volume_set(uint8_t value) {
		volume = value;
	}
#else
	#error "Platform not supported"
#endif

}

#endif
