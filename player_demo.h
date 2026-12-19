#if COMPONENT_PLAYER
#ifndef PLAYER_DEMO_H_
#define PLAYER_DEMO_H_

#include "player.h"
#include "uCosmos/uCosmos.h"

namespace player {
	void note_play_cmd(int argc, char * argv[]);
	void melody_play_cmd(int argc, char * argv[]);
	void volume_set_cmd(int argc, char * argv[]);
}

#endif /* PLAYER_DEMO_H_ */
#endif
