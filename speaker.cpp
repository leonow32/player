#include "_config/_config.h"
#if COMPONENT_SPEAKER
#include "speaker.h"

#if ESP_PLATFORM
	#include "esp_timer.h"
	#include "driver/ledc.h"
	#include "speaker_config.h"
#elif PICO_RP2040 || PICO_RP2350
	
#elif WIN32 || WIN64
	#include <chrono>
	#include <thread>
	#include <windows.h>
#elif __linux__
	
#else
	#error "Platform not supported"
#endif

namespace speaker {

// ========================================
// Globals
// ========================================
	
static bool loop							= false;
static bool pause							= false;
static uint8_t volume						= SPEAKER_DEFAULT_VOLUME;
static const uint16_t * note_ptr			= nullptr;
static const uint16_t * melody_ptr			= nullptr;

#if ESP_PLATFORM
	static esp_timer_handle_t 	timer_handle	= nullptr;
#elif PICO_RP2040 || PICO_RP2350
	
#elif WIN32 || WIN64
	
#elif __linux__
	
#else
	#error "Platform not supported"
#endif

// ========================================
// Melodies
// ========================================
// First number - note duration in ms
// Second number - note frequency in Hz



// ========================================
// Functions
// ========================================

static void timer_cb(void * arg) {
	// if(note_ptr) {
	// 	if(pause == false) {
	// 		uint16_t duration  = *note_ptr++;
	// 		uint16_t frequency = *note_ptr++;
			
	// 		if(duration) {
	// 			note_play(duration, frequency, loop);
	// 			pause = true;
	// 		}
	// 		else {
	// 			// LOGI("Melody end");
	// 			ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL, 0));
	// 			ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL));
	// 			note_ptr = nullptr;
	// 			pause = false;

	// 			if(loop) {
	// 				ESP_ERROR_CHECK(esp_timer_start_once(timer_handle, 5*1000*1000));
	// 				note_ptr = melody_ptr;
	// 			}
	// 		}
	// 	}
	// 	else {
	// 		// LOGI("Pause");
	// 		pause = false;
	// 		note_play(10, 0, loop);
	// 	}
	// }

	// else {
	// 	// LOGI("Stop");
	// 	ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL, 0));
	// 	ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL));
	// }
}

void init(void) {
	LOGI("init");

	#if ESP_PLATFORM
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
	#elif PICO_RP2040 || PICO_RP2350
		
	#elif WIN32 || WIN64

	#elif __linux__
		
	#else
		#error "Platform not supported"
	#endif
}

void note_play(uint16_t duration, uint16_t frequency, bool loop_request) {
	LOGI("%s(duration=%" PRIu16 ", frequency=%" PRIu16 ")", __func__, duration, frequency);

	loop = loop_request;

	#if ESP_PLATFORM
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
	#elif PICO_RP2040 || PICO_RP2350
		
	#elif WIN32 || WIN64
		if(duration == 0) {
			return;
		}

		std::thread([duration, frequency]() {
			if(frequency == 0) {
				std::this_thread::sleep_for(std::chrono::milliseconds(duration));
			}
			else if(frequency >= 37 && frequency <= 32767) {
				Beep(frequency, duration);
			}
		}).detach();
	#elif __linux__
		
	#else
		#error "Platform not supported"
	#endif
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
	#if ESP_PLATFORM
		if(esp_timer_is_active(timer_handle)) {
			esp_timer_stop(timer_handle);
		}
		ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL, 0));
		ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL));
	#elif PICO_RP2040 || PICO_RP2350
		
	#elif WIN32 || WIN64

	#elif __linux__
		
	#else
		#error "Platform not supported"
	#endif
	
	loop		= false;
	pause		= false;
	note_ptr	= nullptr;
	melody_ptr	= nullptr;
}

void volume_set(uint8_t value) {
	volume = value;
}

}

#endif
