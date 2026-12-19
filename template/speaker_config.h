#if COMPONENT_SPEAKER
#ifndef SPEAKER_CONFIG_H_
#define SPEAKER_CONFIG_H_

#if PRODUCT_DEMO
	#define SPEAKER_GPIO					38
	#define	SPEAKER_USE_DEMO_COMMANDS		1
	#define SPEAKER_DEFAULT_VOLUME			255					// Range 1..255
	#define SPEAKER_TIMER					LEDC_TIMER_1
	#define SPEAKER_CHANNEL					LEDC_CHANNEL_1
	#define SPEAKER_TASK_TICK_MS			TICK_PERIOD_MS
	#define SPEAKER_CONFIG_DONE
#endif

// ========================================
// Error handling
// ========================================

#ifndef SPEAKER_CONFIG_DONE
	#error "Missing config"
#endif

#endif /* SPEAKER_CONFIG_H_ */
#endif
