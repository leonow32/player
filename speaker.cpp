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

const uint16_t melody_test[] = {
	250,	262,	//	c1 
	250,	277,	//	#c1
	250,	294,	//	d1 
	250,	311,	//	#d1
	250,	330,	//	e1 
	250,	349,	//	f1 
	250,	370,	//	#f1
	250,	392,	//	g1 
	250,	415,	//	#g1
	250,	440,	//	a1 
	250,	466,	//	#a1
	250,	494,	//	b1 
	250,	523,	//	c2 
	250,	554,	//	#c2
	250,	587,	//	d2 
	250,	622,	//	#d2
	250,	659,	//	e2 
	250,	698,	//	f2 
	250,	740,	//	#f2
	250,	784,	//	g2 
	250,	831,	//	#g2
	250,	880,	//	a2 
	250,	932,	//	#a2
	250,	988,	//	b2 
	250,	1047,	//	c3 
	250,	1109,	//	#c3
	250,	1175,	//	d3 
	250,	1245,	//	#d3
	250,	1319,	//	e3 
	250,	1397,	//	f3 
	250,	1480,	//	#f3
	250,	1568,	//	g3 
	250,	1661,	//	#g3
	250,	1760,	//	a3 
	250,	1865,	//	#a3
	250,	1976,	//	b3 
	0,      0,      // end
};

const uint16_t axel_f[] = {
	500,    784,    // 4g2
	375,    932,    // 8.#a2
	125,    784,    // 16g2
	125,    0,      // 16-
	125,    784,    // 16g2
	250,    1047,   // 8c3
	250,    784,    // 8g2
	250,    698,    // 8f2
	500,    784,    // 4g2
	375,    1175,   // 8.d3
	125,    784,    // 16g2
	125,    0,      // 16-
	125,    784,    // 16g2
	250,    1245,   // 8#d3
	250,    1175,   // 8d3
	250,    932,    // 8#a2
	250,    784,    // 8g2
	250,    1175,   // 8d3
	250,    1568,   // 8g3
	125,    784,    // 16g2
	125,    698,    // 16f2
	125,    0,      // 16-
	125,    698,    // 16f2
	250,    587,    // 8d2
	250,    880,    // 8a2
	1000,   784,    // 2g2
	0,      0,      // end
};

const uint16_t imperial_match[] = {
	500,    440,    // 4a1
	500,    440,    // 4a1
	500,    440,    // 4a1
	500,    349,    // 4f1
	125,    523,    // 16c2
	500,    440,    // 4a1
	500,    349,    // 4f1
	125,    523,    // 16c2
	1000,   440,    // 2a1
	500,    659,    // 4e2
	500,    659,    // 4e2
	500,    659,    // 4e2
	500,    698,    // 4f2
	125,    523,    // 16c2
	500,    415,    // 4#g1
	500,    349,    // 4f1
	125,    523,    // 16c2
	1000,   440,    // 2a1
	500,    880,    // 4a2
	500,    440,    // 4a1
	125,    440,    // 16a1
	500,    880,    // 4a2
	500,    831,    // 4#g2
	125,    784,    // 16g2
	125,    740,    // 16#f2
	125,    698,    // 16f2
	500,    740,    // 4#f2
	250,    466,    // 8#a1
	500,    622,    // 4#d2
	500,    587,    // 4d2
	125,    554,    // 16#c2
	125,    523,    // 16c2
	125,    494,    // 16b1
	500,    523,    // 4c2
	250,    349,    // 8f1
	500,    415,    // 4#g1
	500,    349,    // 4f1
	125,    415,    // 16#g1
	500,    523,    // 4c2
	500,    440,    // 4a1
	125,    523,    // 16c2
	1000,   659,    // 2e2
	0,      0,      // end
};

const uint16_t star_wars[] = {
	250,    277,    // 8#c1
	250,    277,    // 8#c1
	125,    277,    // 16#c1
	1000,   370,    // 2#f1
	1000,   554,    // 2#c2
	250,    494,    // 8b1
	125,    466,    // 16#a1
	250,    415,    // 8#g1
	1000,   740,    // 2#f2
	500,    554,    // 4#c2
	250,    494,    // 8b1
	125,    466,    // 16#a1
	250,    415,    // 8#g1
	1000,   740,    // 2#f2
	500,    554,    // 4#c2
	250,    494,    // 8b1
	125,    466,    // 16#a1
	250,    494,    // 8b1
	1000,   415,    // 2#g1
	250,    277,    // 8#c1
	250,    277,    // 8#c1
	125,    277,    // 16#c1
	1000,   370,    // 2#f1
	1000,   554,    // 2#c2
	250,    494,    // 8b1
	125,    466,    // 16#a1
	250,    415,    // 8#g1
	1000,   740,    // 2#f2
	500,    554,    // 4#c2
	250,    494,    // 8b1
	125,    466,    // 16#a1
	250,    415,    // 8#g1
	1000,   740,    // 2#f2
	500,    554,    // 4#c2
	250,    494,    // 8b1
	125,    466,    // 16#a1
	250,    494,    // 8b1
	1000,   415,    // 2#g1
	500,    277,    // 4#c1
	125,    277,    // 16#c1
	1000,   311,    // 2#d1
	250,    554,    // 8#c2
	250,    494,    // 8b1
	250,    466,    // 8#a1
	250,    415,    // 8#g1
	250,    370,    // 8#f1
	125,    370,    // 16#f1
	250,    415,    // 8#g1
	125,    466,    // 16#a1
	500,    415,    // 4#g1
	0,      0,      // end
};

const uint16_t harry_potter[] = {
	250,    494,    // 8b1
	375,    659,    // 8.e2
	125,    784,    // 16g2
	250,    740,    // 8#f2
	500,    659,    // 4e2
	250,    988,    // 8b2
	750,    880,    // 4.a2
	750,    740,    // 4.#f2
	375,    659,    // 8.e2
	125,    784,    // 16g2
	250,    740,    // 8#f2
	500,    587,    // 4d2
	250,    698,    // 8f2
	1000,   494,    // 2b1
	250,    0,      // 8-
	250,    494,    // 8b1
	375,    659,    // 8.e2
	125,    784,    // 16g2
	250,    740,    // 8#f2
	500,    659,    // 4e2
	250,    988,    // 8b2
	500,    1175,   // 4d3
	250,    1109,   // 8#c3
	500,    1047,   // 4c3
	250,    831,    // 8#g2
	375,    1047,   // 8.c3
	125,    988,    // 16b2
	250,    932,    // 8#a2
	500,    740,    // 4#f2
	250,    784,    // 8g2
	1000,   659,    // 2e2
	250,    0,      // 8-
	250,    784,    // 8g2
	500,    988,    // 4b2
	250,    784,    // 8g2
	500,    988,    // 4b2
	250,    784,    // 8g2
	500,    1047,   // 4c3
	250,    988,    // 8b2
	500,    932,    // 4#a2
	250,    740,    // 8#f2
	375,    784,    // 8.g2
	125,    988,    // 16b2
	250,    932,    // 8#a2
	500,    466,    // 4#a1
	0,      0,      // end
};

const uint16_t pink_panther[] = {
	250,    415,    // 8#g1
	1000,   440,    // 2a1
	250,    494,    // 8b1
	1000,   523,    // 2c2
	250,    415,    // 8#g1
	250,    440,    // 8a1
	250,    494,    // 8b1
	250,    523,    // 8c2
	250,    698,    // 8f2
	250,    659,    // 8e2
	250,    440,    // 8a1
	250,    523,    // 8c2
	250,    659,    // 8e2
	1000,   622,    // 2#d2
	125,    587,    // 16d2
	125,    523,    // 16c2
	125,    440,    // 16a1
	250,    392,    // 8g1
	2000,   440,    // 1a1
	250,    415,    // 8#g1
	1000,   440,    // 2a1
	250,    494,    // 8b1
	1000,   523,    // 2c2
	250,    415,    // 8#g1
	250,    440,    // 8a1
	250,    494,    // 8b1
	250,    523,    // 8c2
	250,    698,    // 8f2
	250,    659,    // 8e2
	250,    523,    // 8c2
	250,    659,    // 8e2
	250,    880,    // 8a2
	2000,   831,    // 1#g2
	250,    415,    // 8#g1
	1000,   440,    // 2a1
	250,    494,    // 8b1
	1000,   523,    // 2c2
	125,    415,    // 16#g1
	250,    440,    // 8a1
	250,    494,    // 8b1
	250,    523,    // 8c2
	250,    698,    // 8f2
	250,    659,    // 8e2
	250,    440,    // 8a1
	250,    523,    // 8c2
	250,    659,    // 8e2
	1000,   622,    // 2#d2
	250,    587,    // 8d2
	125,    523,    // 16c2
	125,    440,    // 16a1
	0,      0,      // end
};

const uint16_t final_countdown[] = {
	500,    0,      // 4-
	250,    0,      // 8-
	125,    988,    // 16b2
	125,    880,    // 16a2
	500,    988,    // 4b2
	500,    659,    // 4e2
	500,    0,      // 4-
	250,    0,      // 8-
	125,    1047,   // 16c3
	125,    988,    // 16b2
	250,    1047,   // 8c3
	250,    988,    // 8b2
	500,    880,    // 4a2
	500,    0,      // 4-
	250,    0,      // 8-
	125,    1047,   // 16c3
	125,    988,    // 16b2
	500,    1047,   // 4c3
	500,    659,    // 4e2
	500,    0,      // 4-
	250,    0,      // 8-
	125,    880,    // 16a2
	125,    784,    // 16g2
	250,    880,    // 8a2
	250,    784,    // 8g2
	250,    740,    // 8#f2
	250,    880,    // 8a2
	500,    784,    // 4g2
	250,    0,      // 8-
	125,    740,    // 16#f2
	125,    784,    // 16g2
	500,    880,    // 4a2
	250,    0,      // 8-
	125,    784,    // 16g2
	125,    880,    // 16a2
	250,    988,    // 8b2
	250,    880,    // 8a2
	250,    784,    // 8g2
	250,    740,    // 8#f2
	500,    659,    // 4e2
	500,    1047,   // 4c3
	1000,   988,    // 2b2
	500,    0,      // 4-
	125,    988,    // 16b2
	125,    1047,   // 16c3
	125,    988,    // 16b2
	125,    880,    // 16a2
	2000,   988,    // 1b2
	0,      0,      // end
};

const uint16_t phantom_of_the_opera[] = {
	500,    330,    // 4e1
	500,    440,    // 4a1
	500,    330,    // 4e1
	500,    392,    // 4g1
	250,    349,    // 8f1
	1000,   349,    // 2f1
	500,    294,    // 4d1
	500,    392,    // 4g1
	250,    294,    // 8d1
	2000,   330,    // 1e1
	500,    330,    // 4e1
	500,    440,    // 4a1
	500,    330,    // 4e1
	500,    392,    // 4g1
	250,    349,    // 8f1
	1000,   349,    // 2f1
	500,    294,    // 4d1
	500,    392,    // 4g1
	250,    294,    // 8d1
	2000,   330,    // 1e1
	500,    330,    // 4e1
	500,    440,    // 4a1
	500,    523,    // 4c2
	500,    659,    // 4e2
	250,    587,    // 8d2
	1000,   587,    // 2d2
	500,    587,    // 4d2
	500,    784,    // 4g2
	250,    587,    // 8d2
	2000,   659,    // 1e2
	500,    659,    // 4e2
	2000,   880,    // 1a2
	250,    784,    // 8g2
	250,    698,    // 8f2
	250,    659,    // 8e2
	250,    587,    // 8d2
	250,    523,    // 8c2
	250,    494,    // 8b1
	250,    440,    // 8a1
	2000,   415,    // 1#g1
	500,    349,    // 4f1
	500,    349,    // 4f1
	250,    330,    // 8e1
	2000,   330,    // 1e1
	0,      0,      // end
};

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
	
	// // Prepare and then apply the LEDC PWM timer configuration
	// ledc_timer_config_t ledc_timer = {
	// 	.speed_mode				= LEDC_LOW_SPEED_MODE,
	// 	.duty_resolution		= LEDC_TIMER_14_BIT,
	// 	.timer_num				= SPEAKER_TIMER,
	// 	.freq_hz				= 1000,
	// 	.clk_cfg				= LEDC_AUTO_CLK,
	// 	.deconfigure			= false,
	// };
	// ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

	// // Prepare and then apply the LEDC PWM channel configuration
	// ledc_channel_config_t ledc_channel = {
	// 	.gpio_num				= SPEAKER_GPIO,
	// 	.speed_mode				= LEDC_LOW_SPEED_MODE,
	// 	.channel				= SPEAKER_CHANNEL,
	// 	.intr_type				= LEDC_INTR_DISABLE,
	// 	.timer_sel				= SPEAKER_TIMER,
	// 	.duty					= 0,
	// 	.hpoint					= 0,
	// 	.sleep_mode				= LEDC_SLEEP_MODE_NO_ALIVE_NO_PD,
	// 	.flags = {
	// 		.output_invert		= false,
	// 	},
	// 	.deconfigure			= false,
	// };

	// ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));

	// const esp_timer_create_args_t timer_config = {
	// 	.callback 				= &timer_cb,
	// 	.arg 					= nullptr,
	// 	.dispatch_method 		= ESP_TIMER_TASK,
	// 	.name 					= "melody_timer",
	// 	.skip_unhandled_events	= false,
	// };

	// ESP_ERROR_CHECK(esp_timer_create(&timer_config, &timer_handle));
	
	// if(esp_timer_is_active(timer_handle)) {
	// 	esp_timer_stop(timer_handle);
	// }
}

void note_play(uint16_t duration, uint16_t frequency, bool loop_request) {
	// LOGI("note_play(duration=%u, frequency=%u)", duration, frequency);

	loop = loop_request;

#if defined(WIN32) || defined(WIN64)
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
#else
	
	// if(frequency) {
	// 	ESP_ERROR_CHECK(ledc_set_freq(LEDC_LOW_SPEED_MODE, SPEAKER_TIMER, frequency));
	// 	ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL, 8192L * volume / 256));
	// }
	// else {
	// 	ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL, 0));
	// }

	// ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL));
	
	// if(esp_timer_is_active(timer_handle)) {
	// 	esp_timer_stop(timer_handle);
	// }

	// ESP_ERROR_CHECK(esp_timer_start_once(timer_handle, duration * 1000));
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
	// if(esp_timer_is_active(timer_handle)) {
	// 	esp_timer_stop(timer_handle);
	// }
	// ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL, 0));
	// ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, SPEAKER_CHANNEL));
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
