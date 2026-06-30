// Patched for Meshtastic: adds bool canSleep member
#ifndef Thread_h
#define Thread_h

#if defined(ARDUINO) && ARDUINO >= 100
	#include <Arduino.h>
#else
	#include <WProgram.h>
#endif

#include <inttypes.h>

class Thread{
protected:
	unsigned long interval;
	unsigned long last_run;
	unsigned long _cached_next_run;

	void runned(unsigned long time);
	void runned() { runned(millis()); }

	void (*_onRun)(void);

public:
	bool enabled;
	int ThreadID;

	// Meshtastic extension: allows threads to signal they're OK with CPU sleep
	bool canSleep = true;

	#ifdef USE_THREAD_NAMES
		String ThreadName;
	#endif

	Thread(void (*callback)(void) = NULL, unsigned long _interval = 0);

	virtual void setInterval(unsigned long _interval);
	virtual bool shouldRun(unsigned long time);
	bool shouldRun() { return shouldRun(millis()); }
	void onRun(void (*callback)(void));
	virtual void run();

	// Meshtastic: access cached next run time for scheduling
	unsigned long getNextRunTime() const { return _cached_next_run; }
};

#endif
