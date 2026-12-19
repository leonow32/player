#include "../_config/_config.h"
#if COMPONENT_SPEAKER
#include "speaker.h"
#include "speaker_demo.h"
#if SPEAKER_USE_DEMO_COMMANDS

namespace speaker {
	
void note_play_cmd(int argc, char * argv[]) {
	if(argc == 1) {
		printf("duration_ms frequency_hz\n");
		return;
	}

	uint16_t duration;
	if(parse_uint(argv[1], &duration)) return;
	uint16_t frequency;
	if(parse_uint(argv[2], &frequency)) return;
	note_play(duration, frequency);
}

void melody_play_cmd(int argc, char * argv[]) {
	// uint8_t id;
	// if(parse_uint(argv[1], &id)) return;

	// uint8_t loop = 0;
	// if(argc == 3) {
	// 	if(parse_uint(argv[2], &loop)) return;
	// }
	
	// switch(id) {
	// 	case 0:		melody_play(melody_test, loop);				break;
	// 	case 1:		melody_play(axel_f, loop);					break;
	// 	case 2:		melody_play(imperial_match, loop);			break;
	// 	case 3:		melody_play(star_wars, loop);				break;
	// 	case 4:		melody_play(harry_potter, loop);			break;
	// 	case 5:		melody_play(pink_panther, loop);			break;
	// 	case 6:		melody_play(final_countdown, loop);			break;
	// 	case 7:		melody_play(phantom_of_the_opera, loop);	break;
	// }
}

void volume_set_cmd(int argc, char * argv[]) {
	uint8_t volume;
	if(parse_uint(argv[1], &volume)) return;
	volume_set(volume);
}

}
#endif
#endif
