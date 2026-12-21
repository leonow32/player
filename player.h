#if COMPONENT_PLAYER
#ifndef PLAYER_H_
#define PLAYER_H_

#include "_config/player_config.h"
#include "_config/player_melodies.h"
#include "uCosmos/uCosmos.h"

namespace player {
	void init(void);
	void note_play(uint16_t duration, uint16_t frequency, bool loop_request = false);
	void melody_play(const uint16_t * ptr, bool loop_request = false);
	void melody_stop(void);
	void volume_set(uint8_t value);
}

#endif /* PLAYER_H_ */
#endif
