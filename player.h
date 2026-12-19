#if COMPONENT_PLAYER
#ifndef PLAYER_H_
#define PLAYER_H_

#include "_config/player_config.h"
#include "uCosmos/uCosmos.h"

#if ESP_PLATFORM
	
#elif PICO_RP2040 || PICO_RP2350
	
#elif WIN32 || WIN64
	
#elif __linux__
	
#else
	#error "Platform not supported"
#endif

namespace player {
	
	// Melodies
	// extern const uint16_t melody_test[];
	// extern const uint16_t axel_f[];
	// extern const uint16_t imperial_match[];
	// extern const uint16_t star_wars[];
	// extern const uint16_t harry_potter[];
	// extern const uint16_t pink_panther[];
	// extern const uint16_t final_countdown[];
	// extern const uint16_t phantom_of_the_opera[];
	
	// Functions
	void init(void);
	void note_play(uint16_t duration, uint16_t frequency, bool loop_request = false);
	void melody_play(const uint16_t * ptr, bool loop_request = false);
	void melody_stop(void);
	void volume_set(uint8_t value);
}

#endif /* PLAYER_H_ */
#endif
