#if COMPONENT_SPEAKER
#ifndef SPEAKER_DEMO_H_
#define SPEAKER_DEMO_H_

#include "speaker.h"
#include "uCosmos/uCosmos.h"

namespace speaker {
	void note_play_cmd(int argc, char * argv[]);
	void melody_play_cmd(int argc, char * argv[]);
	void volume_set_cmd(int argc, char * argv[]);
}

#endif /* SPEAKER_DEMO_H_ */
#endif
