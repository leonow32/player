#if COMPONENT_PLAYER
#ifndef PLAYER_CONFIG_H_
#define PLAYER_CONFIG_H_

#if PRODUCT_DEMO
	#define PLAYER_GPIO					38
	#define	PLAYER_USE_DEMO_COMMANDS		1
	#define PLAYER_DEFAULT_VOLUME			255					// Range 1..255
	#define PLAYER_TIMER					LEDC_TIMER_1
	#define PLAYER_CHANNEL					LEDC_CHANNEL_1
	#define PLAYER_TASK_TICK_MS			TICK_PERIOD_MS
	#define PLAYER_CONFIG_DONE
#endif

// ========================================
// Error handling
// ========================================

#ifndef PLAYER_CONFIG_DONE
	#error "Missing config"
#endif

#endif /* PLAYER_CONFIG_H_ */
#endif
