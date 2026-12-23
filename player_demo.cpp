#include "_config/_config.h"
#if COMPONENT_PLAYER
#include "player.h"
#include "player_demo.h"
#include "uCosmos/uCosmos.h"
#if PLAYER_USE_DEMO_COMMANDS

namespace player {
	
void note_play_cmd(int argc, char * argv[]) {
	CMD_HELP("duration_ms:dec frequency_hz:dec");

	uint16_t duration;
	if(parse_dec(argv[1], &duration)) return;

	uint16_t frequency;
	if(parse_dec(argv[2], &frequency)) return;

	note_play(duration, frequency);
	print_ok();
}

void melody_play_cmd(int argc, char * argv[]) {
	CMD_HELP("id:dec loop:dec(0/1)");

	uint8_t id;
	if(parse_dec(argv[1], &id)) return;

	uint8_t loop = 0;
	if(argc == 3) {
		if(parse_dec(argv[2], &loop)) return;
	}
	
	switch(id) {
		case 0:		melody_play(melody_test, loop);						break;
		case 1:		melody_play(melody_axel_f, loop);					break;
		case 2:		melody_play(melody_imperial_match, loop);			break;
		case 3:		melody_play(melody_star_wars, loop);				break;
		case 4:		melody_play(melody_harry_potter, loop);				break;
		case 5:		melody_play(melody_pink_panther, loop);				break;
		case 6:		melody_play(melody_final_countdown, loop);			break;
		case 7:		melody_play(melody_phantom_of_the_opera, loop);		break;
		default:	printf("Error\n"); 									return;
	}

	print_ok();
}

void volume_set_cmd(int argc, char * argv[]) {
	CMD_HELP("volume:dec");

	uint8_t volume;
	if(parse_dec(argv[1], &volume)) return;
	volume_set(volume);
	print_ok();
}

}
#endif
#endif
